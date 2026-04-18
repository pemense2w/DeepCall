// DeepCallCharacter.cpp
// 第一人称角色实现

#include "Character/DeepCallCharacter.h"
#include "GAS/Attributes/DeepCallAttributeSet.h"
#include "Weapons/Base/WeaponBase.h"
#include "GameplayAbilities/GameplayAbility.h"
#include "GameplayAbilityTypes.h"
#include "Components/CapsuleComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

ADeepCallCharacter::ADeepCallCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;

    // 创建摄像机
    FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
    FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));
    FirstPersonCamera->bUsePawnControlRotation = true;
    FirstPersonCamera->FieldOfView = 90.0f;

    // 配置角色移动
    GetCharacterMovement()->bOrientRotationToMovement = false;
    GetCharacterMovement()->NavAgentProps.bCanCrouch = true;

    // 创建ASC
    AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
    AbilitySystemComponent->SetIsReplicated(true);
    AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Full);

    // 属性集
    AttributeSet = CreateDefaultSubobject<UDeepCallAttributeSet>(TEXT("AttributeSet"));
}

UAbilitySystemComponent* ADeepCallCharacter::GetAbilitySystemComponent() const
{
    return AbilitySystemComponent;
}

void ADeepCallCharacter::BeginPlay()
{
    Super::BeginPlay();

    // 本地客户端初始化
    if (IsLocallyControlled())
    {
        if (UPlayerInput* PlayerInput = Cast<UPlayerInput>(InputComponent))
        {
            if (APlayerController* PC = Cast<APlayerController>(GetController()))
            {
                if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
                    ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
                {
                    // InputMapping会在蓝图或数据资产中配置
                }
            }
        }
    }
}

void ADeepCallCharacter::PossessedBy(AController* NewController)
{
    Super::PossessedBy(NewController);

    // 服务器初始化ASC
    if (AbilitySystemComponent)
    {
        AbilitySystemComponent->InitAbilityActorInfo(this, this);
        InitializeAttributes();
        InitializeAbilities();
    }
}

void ADeepCallCharacter::OnRep_PlayerState()
{
    Super::OnRep_PlayerState();

    // 客户端初始化ASC
    if (AbilitySystemComponent)
    {
        AbilitySystemComponent->InitAbilityActorInfo(this, this);
        InitializeAttributes();
    }
}

void ADeepCallCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        // 移动
        EnhancedInput->BindAction(
            FInputConfiguration::MoveAction,
            ETriggerEvent::Triggered,
            this,
            &ADeepCallCharacter::Input_Move
        );

        // 视角
        EnhancedInput->BindAction(
            FInputConfiguration::LookAction,
            ETriggerEvent::Triggered,
            this,
            &ADeepCallCharacter::Input_Look
        );

        // 跳跃
        EnhancedInput->BindAction(
            FInputConfiguration::JumpAction,
            ETriggerEvent::Triggered,
            this,
            &ADeepCallCharacter::Input_Jump
        );

        // 冲刺
        EnhancedInput->BindAction(
            FInputConfiguration::SprintAction,
            ETriggerEvent::Started,
            this,
            &ADeepCallCharacter::Input_Sprint
        );
        EnhancedInput->BindAction(
            FInputConfiguration::SprintAction,
            ETriggerEvent::Completed,
            this,
            &ADeepCallCharacter::Input_Sprint
        );

        // 开火
        EnhancedInput->BindAction(
            FInputConfiguration::FireAction,
            ETriggerEvent::Triggered,
            this,
            &ADeepCallCharacter::Input_Fire
        );
        EnhancedInput->BindAction(
            FInputConfiguration::FireAction,
            ETriggerEvent::Completed,
            this,
            &ADeepCallCharacter::Input_Fire
        );

        // 装填
        EnhancedInput->BindAction(
            FInputConfiguration::ReloadAction,
            ETriggerEvent::Triggered,
            this,
            &ADeepCallCharacter::Input_Reload
        );
    }
}

void ADeepCallCharacter::Input_Move(const FInputActionValue& Value)
{
    const FVector2D MoveVector = Value.Get<FVector2D>();

    if (Controller)
    {
        const FRotator Rotation = Controller->GetControlRotation();
        const FRotator YawRotation(0, Rotation.Yaw, 0);
        const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
        const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

        AddMovementInput(ForwardDirection, MoveVector.Y);
        AddMovementInput(RightDirection, MoveVector.X);
    }
}

void ADeepCallCharacter::Input_Look(const FInputActionValue& Value)
{
    const FVector2D LookVector = Value.Get<FVector2D>();

    if (Controller)
    {
        AddControllerYawInput(LookVector.X);
        AddControllerPitchInput(LookVector.Y);
    }
}

void ADeepCallCharacter::Input_Jump(const FInputActionValue& Value)
{
    if (Value.Get<bool>())
    {
        Jump();
    }
    else
    {
        StopJumping();
    }
}

void ADeepCallCharacter::Input_Sprint(const FInputActionValue& Value)
{
    if (Value.Get<bool>())
    {
        StartSprint();
    }
    else
    {
        StopSprint();
    }
}

void ADeepCallCharacter::Input_Fire(const FInputActionValue& Value)
{
    if (Value.Get<bool>())
    {
        FireWeapon();
    }
    else
    {
        StopFireWeapon();
    }
}

void ADeepCallCharacter::Input_Reload(const FInputActionValue& Value)
{
    ReloadWeapon();
}

void ADeepCallCharacter::InitializeAttributes()
{
    if (!AbilitySystemComponent) return;

    // 应用默认属性GE
    FGameplayEffectContextHandle EffectContext = AbilitySystemComponent->MakeEffectContext();
    EffectContext.AddSourceObject(this);

    FGameplayEffectSpecHandle SpecHandle = AbilitySystemComponent->MakeOutgoingSpec(
        FDataTableRowHandle(),
        1,
        EffectContext
    );

    if (SpecHandle.IsValid())
    {
        AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
    }
}

void ADeepCallCharacter::InitializeAbilities()
{
    if (!AbilitySystemComponent) return;

    // 基础能力会在蓝图或数据表中配置
}

void ADeepCallCharacter::UpdateMovementState()
{
    if (bIsSprinting && !GetVelocity().IsZero())
    {
        MovementState = EPlayerMovementState::Sprinting;
    }
    else if (bIsCrouched)
    {
        MovementState = EPlayerMovementState::Crouching;
    }
    else
    {
        MovementState = EPlayerMovementState::Normal;
    }
}

void ADeepCallCharacter::UpdateCameraFOV(float TargetFOV)
{
    if (FirstPersonCamera)
    {
        FirstPersonCamera->FieldOfView = FMath::FInterpTo(
            FirstPersonCamera->FieldOfView,
            TargetFOV,
            GetWorld()->GetDeltaSeconds(),
            10.0f
        );
    }
}

// 属性访问
float ADeepCallCharacter::GetHealth() const
{
    return AttributeSet ? AttributeSet->Health.GetCurrentValue() : 0.0f;
}

float ADeepCallCharacter::GetMaxHealth() const
{
    return AttributeSet ? AttributeSet->MaxHealth.GetCurrentValue() : 100.0f;
}

float ADeepCallCharacter::GetSanity() const
{
    return AttributeSet ? AttributeSet->Sanity.GetCurrentValue() : 100.0f;
}

float ADeepCallCharacter::GetMaxSanity() const
{
    return AttributeSet ? AttributeSet->MaxSanity.GetCurrentValue() : 100.0f;
}

void ADeepCallCharacter::AddSanity(float Amount)
{
    if (AttributeSet)
    {
        AttributeSet->Sanity.SetCurrentValue(
            FMath::Min(AttributeSet->MaxSanity.GetCurrentValue(),
                      AttributeSet->Sanity.GetCurrentValue() + Amount)
        );
    }
}

void ADeepCallCharacter::RemoveSanity(float Amount)
{
    if (AttributeSet)
    {
        AttributeSet->Sanity.SetCurrentValue(
            FMath::Max(0.0f, AttributeSet->Sanity.GetCurrentValue() - Amount)
        );
    }
}

// 武器系统
void ADeepCallCharacter::EquipWeapon(TSubclassOf<UWeaponBase> WeaponClass)
{
    if (!WeaponClass) return;

    // 卸下当前武器
    if (CurrentWeapon)
    {
        CurrentWeapon->DestroyComponent();
        CurrentWeapon = nullptr;
    }

    // 生成新武器
    CurrentWeapon = NewObject<UWeaponBase>(this, WeaponClass);
    if (CurrentWeapon)
    {
        CurrentWeapon->RegisterComponent();
        CurrentWeapon->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, "WeaponSocket");
        CurrentWeapon->Equip();
    }
}

void ADeepCallCharacter::FireWeapon()
{
    if (CurrentWeapon)
    {
        CurrentWeapon->Fire();
    }
}

void ADeepCallCharacter::StopFireWeapon()
{
    if (CurrentWeapon)
    {
        CurrentWeapon->StopFire();
    }
}

void ADeepCallCharacter::ReloadWeapon()
{
    if (CurrentWeapon)
    {
        CurrentWeapon->Reload();
    }
}

// 移动系统
void ADeepCallCharacter::StartSprint()
{
    bIsSprinting = true;
    GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}

void ADeepCallCharacter::StopSprint()
{
    bIsSprinting = false;
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void ADeepCallCharacter::StartADS()
{
    bIsADS = true;
    UpdateCameraFOV(ADSFOV);
}

void ADeepCallCharacter::StopADS()
{
    bIsADS = false;
    UpdateCameraFOV(NormalFOV);
}

// GAS能力
void ADeepCallCharacter::GrantAbility(TSubclassOf<UGameplayAbility> AbilityClass)
{
    if (!AbilitySystemComponent || !AbilityClass) return;

    FGameplayAbilitySpec Spec(AbilityClass, 1, INDEX_NONE, this);
    AbilitySystemComponent->GiveAbility(Spec);
}

bool ADeepCallCharacter::HasAbility(TSubclassOf<UGameplayAbility> AbilityClass) const
{
    if (!AbilitySystemComponent || !AbilityClass) return false;

    return AbilitySystemComponent->HasAbility(
        AbilitySystemComponent->FindAbilitySpecFromClass(AbilityClass)
    );
}
