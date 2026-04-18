// Watcher.cpp
#include "Enemies/Types/Watcher.h"
#include "Character/DeepCallCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

AWatcher::AWatcher()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCharacterMovement()->MaxWalkSpeed = 0.0f;
    AutoPossessAI = EAutoPossessAI::Disabled;
    EnemyType = EEnemyType::Watcher;
    Damage = 0.0f;
    CurrentWatcherState = EWatcherState::Dormant;
}

void AWatcher::BeginPlay()
{
    Super::BeginPlay();
    InitialRotation = GetActorRotation();
    TArray<AActor*> Actors;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), ADeepCallCharacter::StaticClass(), Actors);
    if (Actors.Num() > 0) CachedPlayer = Cast<ADeepCallCharacter>(Actors[0]);
}

void AWatcher::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    CheckPlayerRange();
    
    switch (CurrentWatcherState)
    {
    case EWatcherState::Dormant: break;
    case EWatcherState::Active:
        UpdateRotation(DeltaTime);
        if (CalculatePlayerGaze()) TransitionToState(EWatcherState::Watching);
        break;
    case EWatcherState::Watching:
        DrainSanity(DeltaTime);
        if (!CalculatePlayerGaze()) TransitionToState(EWatcherState::Active);
        break;
    }
}

void AWatcher::TransitionToState(EWatcherState NewState)
{
    if (CurrentWatcherState == NewState) return;
    CurrentWatcherState = NewState;
    OnWatcherStateChanged.Broadcast(this, NewState);
    OnStateEnter(NewState);
}

void AWatcher::OnStateEnter_Implementation(EWatcherState State)
{
    if (State == EWatcherState::Watching) OnSanityDrainStart();
}

bool AWatcher::CalculatePlayerGaze()
{
    if (!CachedPlayer.IsValid()) return false;
    APlayerController* PC = Cast<APlayerController>(CachedPlayer->GetController());
    if (!PC) return false;
    
    FVector ViewForward = PC->GetControlRotation().Vector();
    FVector ToWatcher = (GetActorLocation() - CachedPlayer->GetActorLocation()).GetSafeNormal();
    float DotProduct = FMath::Clamp(FVector::DotProduct(ViewForward, ToWatcher), -1.0f, 1.0f);
    CurrentGazeAngle = FMath::RadiansToDegrees(FMath::Acos(DotProduct));
    bIsPlayerLookingAtMe = CurrentGazeAngle <= GazeAngleThreshold;
    OnPlayerGaze.Broadcast(this, bIsPlayerLookingAtMe);
    return bIsPlayerLookingAtMe;
}

void AWatcher::UpdateRotation(float DeltaTime)
{
    if (!CachedPlayer.IsValid()) return;
    FVector ToPlayer = CachedPlayer->GetActorLocation() - GetActorLocation();
    FRotator TargetRotation = ToPlayer.Rotation();
    FRotator NewRotation = FMath::RInterpTo(GetActorRotation(), TargetRotation, DeltaTime, RotationSpeed * 0.1f);
    SetActorRotation(NewRotation);
}

void AWatcher::CheckPlayerRange()
{
    if (!CachedPlayer.IsValid()) return;
    bool bInRange = GetDistanceTo(CachedPlayer.Get()) <= ActivationRange;
    if (CurrentWatcherState == EWatcherState::Dormant && bInRange) TransitionToState(EWatcherState::Active);
    else if (CurrentWatcherState != EWatcherState::Dormant && !bInRange) TransitionToState(EWatcherState::Dormant);
}

void AWatcher::DrainSanity(float DeltaTime)
{
    if (!CachedPlayer.IsValid()) return;
    CachedPlayer->RemoveSanity(SanityDrainPerSecond * DeltaTime);
}

void AWatcher::OnSanityDrainStart_Implementation() {}

bool AWatcher::IsPlayerInRange() const
{
    return CachedPlayer.IsValid() && GetDistanceTo(CachedPlayer.Get()) <= ActivationRange;
}

float AWatcher::GetSanityDrainRate() const
{
    return CurrentWatcherState == EWatcherState::Watching ? SanityDrainPerSecond : 0.0f;
}
