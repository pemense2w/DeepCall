// EnemyBase.cpp
// 敌人基类实现

#include "Enemies/Base/EnemyBase.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/Controller.h"
#include "Kismet/GameplayStatics.h"

AEnemyBase::AEnemyBase()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;

    // AIController
    AIControllerClass = AAIController::StaticClass();

    // 感知系统
    AIPerception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerception"));
    AIPerception->OnPerceptionUpdated.AddDynamic(this, &AEnemyBase::OnPerceptionUpdated);

    // 配置视觉感知
    UAISenseConfig_Sight* SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
    SightConfig->DetectionByAffiliation.bDetectEnemies = true;
    SightConfig->DetectionByAffiliation.bDetectNeutrals = false;
    SightConfig->DetectionByAffiliation.bDetectFriendlies = false;
    AIPerception->ConfigureSense(*SightConfig);

    // 移动配置
    GetCharacterMovement()->bUseControllerDesiredRotation = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 180.0f, 0.0f);
}

void AEnemyBase::BeginPlay()
{
    Super::BeginPlay();

    CurrentHealth = MaxHealth;
    ConfigurePerceptionSystem();
}

void AEnemyBase::PossessedBy(AController* NewController)
{
    Super::PossessedBy(NewController);

    if (BehaviorTree && NewController)
    {
        NewController->RunBehaviorTree(BehaviorTree);
    }
}

void AEnemyBase::ConfigurePerceptionSystem()
{
    if (!AIPerception) return;

    UAISenseConfig_Sight* SightConfig = Cast<UAISenseConfig_Sight>(AIPerception->GetSenseConfig(UAISense_Sight::StaticClass()));
    if (SightConfig)
    {
        SightConfig->SightRadius = SightDistance;
        SightConfig->PeripheralVisionAngleDegrees = SightAngle * 0.5f;
        AIPerception->RequestUpdateListeners();
    }
}

void AEnemyBase::OnPerceptionUpdated(const TArray<AActor*>& UpdatedActors)
{
    for (AActor* Actor : UpdatedActors)
    {
        if (!Actor) continue;

        FActorPerceptionInfo* Info = AIPerception->GetActorPerceptionInfo(Actor);
        if (Info && Info->LastConfirmedSense != nullptr)
        {
            // 检测到玩家
            if (Info->LastConfirmedSense->GetSenseID() == UAISense_Sight::StaticClass()->GetDefaultObject()->GetSenseID())
            {
                CurrentTarget = Actor;
                if (CurrentState != EEnemyState::Dead && CurrentState != EEnemyState::Stagger)
                {
                    SetState(EEnemyState::Chase);
                }
            }
        }
    }
}

float AEnemyBase::GetHealthPercent() const
{
    return MaxHealth > 0.0f ? CurrentHealth / MaxHealth : 0.0f;
}

void AEnemyBase::TakeDamage(float Damage, AActor* DamageCauser)
{
    if (bIsDead) return;

    float OldHealth = CurrentHealth;
    CurrentHealth = FMath::Max(0.0f, CurrentHealth - Damage);

    PlayHitEffect(Damage);
    OnHealthChanged.Broadcast(this, OldHealth, CurrentHealth);

    if (CurrentHealth <= 0.0f)
    {
        HandleDeath();
    }
    else
    {
        // 受伤时进入硬直
        ApplyStagger(0.3f);
    }
}

void AEnemyBase::ApplyStagger(float Duration)
{
    if (bIsDead) return;

    GetWorld()->GetTimerManager().ClearTimer(StaggerTimerHandle);
    StaggerTimeRemaining = Duration;
    SetState(EEnemyState::Stagger);

    // 停止移动
    GetCharacterMovement()->DisableMovement();

    GetWorld()->GetTimerManager().SetTimer(
        StaggerTimerHandle,
        this,
        &AEnemyBase::OnStaggerEnd,
        Duration,
        false
    );
}

void AEnemyBase::OnStaggerEnd()
{
    if (!bIsDead)
    {
        GetCharacterMovement()->SetMovementMode(MOVE_Walking);
        SetState(EEnemyState::Idle);
    }
}

void AEnemyBase::Attack(AActor* Target)
{
    if (!IsAlive() || !Target) return;

    PlayAttackEffect();
    OnAttack.Broadcast(this, Target);

    UGameplayStatics::ApplyDamage(
        Target,
        Damage,
        GetController(),
        this,
        nullptr
    );

    // 攻击间隔
    GetWorld()->GetTimerManager().SetTimer(
        AttackTimerHandle,
        [this]() { SetState(EEnemyState::Chase); },
        AttackInterval,
        false
    );
}

void AEnemyBase::SetState(EEnemyState NewState)
{
    if (CurrentState == NewState) return;

    EEnemyState OldState = CurrentState;
    CurrentState = NewState;
    OnStateChanged.Broadcast(this, NewState);

    // 状态特定行为
    switch (NewState)
    {
    case EEnemyState::Chase:
        GetCharacterMovement()->MaxWalkSpeed = ChaseSpeed;
        break;
    case EEnemyState::Patrol:
    case EEnemyState::Idle:
        GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
        break;
    case EEnemyState::Dead:
        HandleDeath();
        break;
    }
}

void AEnemyBase::HandleDeath()
{
    if (bIsDead) return;

    bIsDead = true;
    SetState(EEnemyState::Dead);

    PlayDeathEffect();
    OnDeath.Broadcast(this);

    // 停止AI
    if (AAIController* AIC = Cast<AAIController>(GetController()))
    {
        AIC->StopMovement();
        AIC->UnPossess();
    }

    // 禁用碰撞
    GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    GetMesh()->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);

    // 尸体保留时间
    SetLifeSpan(5.0f);
}
