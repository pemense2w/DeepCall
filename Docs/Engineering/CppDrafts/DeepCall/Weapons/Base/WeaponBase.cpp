// WeaponBase.cpp
// 武器基类实现

#include "Weapons/Base/WeaponBase.h"
#include "Character/DeepCallCharacter.h"
#include "Abilities/DeepCallGameplayAbility.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffectTypes.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "Sound/SoundBase.h"
#include "Particles/ParticleSystem.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Controller.h"
#include "DrawDebugHelpers.h"

UWeaponBase::UWeaponBase()
{
    PrimaryComponentTick.bCanEverTick = true;
    bWantsInitializeComponent = true;
    SetIsReplicatedByDefault(true);
}

void UWeaponBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(UWeaponBase, CurrentState);
    DOREPLIFETIME(UWeaponBase, CurrentAmmo);
}

void UWeaponBase::InitializeComponent()
{
    Super::InitializeComponent();
    OwnerCharacter = Cast<ADeepCallCharacter>(GetOwner());
    if (OwnerCharacter.IsValid())
    {
        OwnerASC = OwnerCharacter->GetAbilitySystemComponent();
    }
    CurrentAmmo = WeaponData ? WeaponData->MagazineSize : 0;
}

void UWeaponBase::UninitializeComponent()
{
    GetWorld()->GetTimerManager().ClearTimer(ReloadTimerHandle);
    GetWorld()->GetTimerManager().ClearTimer(FireRateTimerHandle);
    Super::UninitializeComponent();
}

void UWeaponBase::Equip()
{
    if (CurrentState != EWeaponState::Idle) return;
    SetWeaponState(EWeaponState::Equipping);
    CurrentAmmo = WeaponData ? WeaponData->MagazineSize : 0;
    SetWeaponState(EWeaponState::Idle);
}

void UWeaponBase::Unequip()
{
    if (CurrentState == EWeaponState::Reloading) AbortReload();
    SetWeaponState(EWeaponState::Unequipping);
    SetWeaponState(EWeaponState::Idle);
}

void UWeaponBase::Fire()
{
    if (!CanFire()) return;
    if (!IsFireRateReady()) return;

    FVector HitLocation, HitNormal;
    if (PerformTrace(HitLocation, HitNormal))
    {
        FHitResult Hit(HitLocation);
        ApplyDamage(Hit, WeaponData ? WeaponData->BaseDamage : 25.0f,
                     WeaponData ? WeaponData->HeadshotMultiplier : 2.0f);
        PlayHitEffects(Hit);
    }

    ConsumeAmmo(1);
    ApplyRecoil();
    UpdateRecoilAccumulation();
    LastFireTime = GetWorld()->GetTimeSeconds();
    OnWeaponFire.Broadcast();

    if (WeaponData)
    {
        if (WeaponData->FireSound)
        {
            UGameplayStatics::PlaySoundAtLocation(this, WeaponData->FireSound, GetMuzzleLocation());
        }
        if (WeaponData->MuzzleFlash)
        {
            UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, WeaponData->MuzzleFlash, GetMuzzleLocation());
        }
    }
}

void UWeaponBase::StopFire()
{
    bIsFiring = false;
}

void UWeaponBase::Reload()
{
    if (CurrentState != EWeaponState::Idle) return;
    if (!WeaponData) return;
    if (CurrentAmmo >= WeaponData->MagazineSize) return;

    SetWeaponState(EWeaponState::Reloading);
    PlayReloadEffects();
    GetWorld()->GetTimerManager().SetTimer(ReloadTimerHandle, this, &UWeaponBase::CompleteReload, WeaponData->ReloadTime, false);
}

void UWeaponBase::CancelReload()
{
    AbortReload();
}

void UWeaponBase::CompleteReload()
{
    if (CurrentState != EWeaponState::Reloading) return;
    if (WeaponData)
    {
        CurrentAmmo = WeaponData->MagazineSize;
    }
    SetWeaponState(EWeaponState::Idle);
    OnReloadComplete.Broadcast();
}

void UWeaponBase::AbortReload()
{
    GetWorld()->GetTimerManager().ClearTimer(ReloadTimerHandle);
    SetWeaponState(EWeaponState::Idle);
}

int32 UWeaponBase::GetMaxAmmo() const
{
    return WeaponData ? WeaponData->MagazineSize : 6;
}

bool UWeaponBase::CanFire() const
{
    if (CurrentState != EWeaponState::Idle) return false;
    if (!WeaponData) return false;
    if (CurrentAmmo <= 0)
    {
        if (WeaponData->EmptySound)
        {
            UGameplayStatics::PlaySoundAtLocation(this, WeaponData->EmptySound, GetOwner()->GetActorLocation());
        }
        return false;
    }
    return true;
}

EWeaponType UWeaponBase::GetWeaponType() const
{
    return WeaponData ? WeaponData->WeaponType : EWeaponType::None;
}

bool UWeaponBase::PerformTrace(FVector& OutHitLocation, FVector& OutHitNormal)
{
    if (!OwnerCharacter.IsValid()) return false;

    FVector StartLocation = GetMuzzleLocation();
    FRotator MuzzleRotation = GetMuzzleRotation();

    FVector SpreadOffset = GetCurrentSpreadOffset();
    FVector EndLocation = StartLocation + (MuzzleRotation.Vector() + SpreadOffset) * (WeaponData ? WeaponData->EffectiveRange : 5000.0f);

    FHitResult HitResult;
    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(GetOwner());
    QueryParams.bTraceComplex = false;

    bool bHit = GetWorld()->LineTraceSingleByChannel(HitResult, StartLocation, EndLocation, TraceChannel, QueryParams);

    if (bHit)
    {
        OutHitLocation = HitResult.ImpactPoint;
        OutHitNormal = HitResult.ImpactNormal;
    }
    else
    {
        OutHitLocation = EndLocation;
        OutHitNormal = FVector::ZeroVector;
    }

    #if WITH_EDITOR
    if (bDrawDebugTraces)
    {
        DrawDebugLine(GetWorld(), StartLocation, OutHitLocation, bHit ? FColor::Red : FColor::Green, false, 1.0f, 0, 1.0f);
    }
    #endif

    return bHit;
}

void UWeaponBase::ApplyDamage(const FHitResult& Hit, float Damage, float HeadshotMultiplier)
{
    AActor* HitActor = Hit.GetActor();
    if (!HitActor) return;

    // 检查是否是头部命中 (通过物理材质或碰撞组件名称判断)
    float FinalDamage = Damage;
    if (Hit.BoneName == FName("head") || Hit.BoneName == FName("Head") || Hit.BoneName == FName(" Skull"))
    {
        FinalDamage *= HeadshotMultiplier;
    }

    // 应用伤害
    UGameplayStatics::ApplyPointDamage(HitActor, FinalDamage, GetOwner()->GetActorForwardVector(), Hit,
                                       GetOwnerController(), GetOwner(), nullptr);
    OnWeaponHit.Broadcast(Hit);
}

void UWeaponBase::ConsumeAmmo(int32 Amount)
{
    CurrentAmmo = FMath::Max(0, CurrentAmmo - Amount);
    if (CurrentAmmo <= 0)
    {
        OnAmmoEmpty.Broadcast();
    }
}

bool UWeaponBase::IsFireRateReady() const
{
    if (!WeaponData) return false;
    float FireInterval = 60.0f / WeaponData->FireRate;
    return GetWorld()->GetTimeSeconds() - LastFireTime >= FireInterval;
}

FVector UWeaponBase::GetCurrentSpreadOffset() const
{
    if (!WeaponData) return FVector::ZeroVector;

    float Spread = WeaponData->BaseSpread + CurrentSpreadAccumulation;
    float SpreadRadians = FMath::DegreesToRadians(Spread);

    return FVector(
        FMath::RandRange(-SpreadRadians, SpreadRadians),
        FMath::RandRange(-SpreadRadians, SpreadRadians),
        0.0f
    );
}

void UWeaponBase::UpdateRecoilAccumulation()
{
    if (!WeaponData) return;
    CurrentRecoilAccumulation = FMath::Min(CurrentRecoilAccumulation + WeaponData->RecoilVertical, WeaponData->RecoilVertical * 2.0f);
}

void UWeaponBase::RecoverRecoil(float DeltaTime)
{
    if (!WeaponData) return;
    CurrentRecoilAccumulation = FMath::Max(0.0f, CurrentRecoilAccumulation - WeaponData->RecoilRecoverySpeed * DeltaTime);
}

void UWeaponBase::SetWeaponState(EWeaponState NewState)
{
    if (CurrentState == NewState) return;
    CurrentState = NewState;
}

void UWeaponBase::TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
    RecoverRecoil(DeltaTime);
}

FVector UWeaponBase::GetMuzzleLocation() const
{
    if (!OwnerCharacter.IsValid()) return GetOwner()->GetActorLocation();

    USkeletalMeshComponent* Mesh = OwnerCharacter->GetMesh();
    if (Mesh)
    {
        FName SocketName = FName("MuzzleFlash");
        if (Mesh->DoesSocketExist(SocketName))
        {
            return Mesh->GetSocketTransform(SocketName).GetLocation();
        }
    }
    return OwnerCharacter->GetActorLocation() + OwnerCharacter->GetActorForwardVector() * 100.0f;
}

FRotator UWeaponBase::GetMuzzleRotation() const
{
    if (!OwnerCharacter.IsValid()) return GetOwner()->GetActorRotation();
    APlayerController* PC = Cast<APlayerController>(OwnerCharacter->GetController());
    if (PC)
    {
        FRotator ViewRotation = PC->GetControlRotation();
        return ViewRotation;
    }
    return OwnerCharacter->GetActorRotation();
}

AController* UWeaponBase::GetOwnerController() const
{
    if (!OwnerCharacter.IsValid()) return nullptr;
    return OwnerCharacter->GetController();
}
