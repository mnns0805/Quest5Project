#include "Character/Player/Quest5Character.h"

#include "EnhancedInputComponent.h"
#include "Camera/CameraComponent.h"
#include "Character/Player/Quest5PlayerController.h"
#include "Components/WidgetComponent.h"
#include "Core/Quest5GameInstance.h"
#include "Core/Quest5GameState.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "UI/Quest5HPHUD.h"

class AQuest5PlayerController;

AQuest5Character::AQuest5Character()
{
	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArmComp->SetupAttachment(RootComponent);
	SpringArmComp->TargetArmLength = 300.0f;
	SpringArmComp->bUsePawnControlRotation = true;
	
	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
	CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName);
	CameraComp->bUsePawnControlRotation = false;
	
	OverHeadUIComp = CreateDefaultSubobject<UWidgetComponent>(TEXT("OverHeadHPComp"));
	OverHeadUIComp->SetupAttachment(RootComponent);
	OverHeadUIComp->SetWidgetSpace(EWidgetSpace::Screen);
	
	//스프린트 초기화
	NormalSpeed = 600.0f;
	SprintSpeedMultiplier = 1.7f;
	SprintSpeed = NormalSpeed * SprintSpeedMultiplier;
	GetCharacterMovement()->MaxWalkSpeed = NormalSpeed;
}

void AQuest5Character::BeginPlay()
{
	Super::BeginPlay();
	
	if (IsValid(OverHeadUIComp) == false) return;
	OverHeadUIComp->InitWidget();
	
	auto* OverHeadUI = Cast<UQuest5HPHUD>(OverHeadUIComp->GetUserWidgetObject());
	if (IsValid(OverHeadUI) == false) return;
	
	auto* Quest5Instance = Cast<UQuest5GameInstance>(GetGameInstance());
	if (IsValid(Quest5Instance) == true)
	{
		OverHeadUI->UpdateOverHeadHP();
	}
	
}

float AQuest5Character::GetHealth() const
{
	return Health;
}

//플레이어의 입력신호를 받을 수 있도록 귀를 열어주는 기능의 기본함수
void AQuest5Character::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	TObjectPtr<UEnhancedInputComponent> EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!IsValid(EnhancedInput)) return;
	
	TObjectPtr<AQuest5PlayerController> PlayerController = Cast<AQuest5PlayerController>(GetController());
	if (!IsValid(PlayerController)) return;
	
	//액션인풋
	if (PlayerController->MoveAction)
	{
		EnhancedInput->BindAction(PlayerController->MoveAction,
		ETriggerEvent::Triggered,this,&AQuest5Character::Move);
	}
	
	if (PlayerController->SprintAction)
	{
		EnhancedInput->BindAction(PlayerController->SprintAction,
		ETriggerEvent::Triggered,this,&AQuest5Character::StartSprint);
	
		EnhancedInput->BindAction(PlayerController->SprintAction,
		ETriggerEvent::Completed,this,&AQuest5Character::StopSprint);
	}	
	
	if (PlayerController->JumpAction)
	{
		EnhancedInput->BindAction(PlayerController->JumpAction,
		ETriggerEvent::Triggered,this,&AQuest5Character::StartJump);
	
		EnhancedInput->BindAction(PlayerController->JumpAction,
		ETriggerEvent::Completed,this,&AQuest5Character::StopJump);
	}
		
	if (PlayerController->LookAction)
	{
		EnhancedInput->BindAction(PlayerController->LookAction,
		ETriggerEvent::Triggered,this,&AQuest5Character::Look);
	}
}

void AQuest5Character::Move(const FInputActionValue& Value)
{
	if (Controller == nullptr) return;
	const FVector2D MoveInput = Value.Get<FVector2D>();
	FRotator TagetRotation = FRotator(0,GetControlRotation().Yaw,GetControlRotation().Roll);
	
	if (!FMath::IsNearlyZero(MoveInput.X))
	{
		FVector ForwardDirection = TagetRotation.RotateVector(FVector::ForwardVector);
		AddMovementInput(ForwardDirection, MoveInput.X);
	}	
	
	if (!FMath::IsNearlyZero(MoveInput.Y))
	{
		FVector RightDirection = TagetRotation.RotateVector(FVector::RightVector);;
		AddMovementInput(RightDirection, MoveInput.Y);
	}
}

void AQuest5Character::StartJump(const FInputActionValue& Value)
{
	if (Value.Get<bool>())
	{
		Jump();
	}
}

void AQuest5Character::StopJump(const FInputActionValue& Value)
{
	if (!Value.Get<bool>())
	{
		StopJumping();
	}
}

void AQuest5Character::Look(const FInputActionValue& Value)
{
	FVector2D LookInput = Value.Get<FVector2D>();
	AddControllerYawInput(LookInput.X);
	AddControllerPitchInput(LookInput.Y);
}

void AQuest5Character::StartSprint(const FInputActionValue& Value)
{
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
	}
}

void AQuest5Character::StopSprint(const FInputActionValue& Value)
{
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->MaxWalkSpeed = NormalSpeed;
	}
}

void AQuest5Character::OnDeath()
{
	if (IsValid(GetWorld()) == false) return;
	auto* Quest5GameState = GetWorld()->GetGameState<AQuest5GameState>();
	if(IsValid(Quest5GameState) == true)
	{
		FTimerHandle GameOverDelayHandle;
		GetWorldTimerManager().SetTimer(
			GameOverDelayHandle, 
			Quest5GameState, 
			&AQuest5GameState::OnGameOver,
			0.2f, 
			false
		);
	}
}

float AQuest5Character::TakeDamage(float DamegeAmount, struct FDamageEvent const& DamageEvent,
                                   AController* EventInstigator, AActor* DamageCauser)
{
	float ActualDamage = Super::TakeDamage(DamegeAmount, DamageEvent, 
		EventInstigator, DamageCauser);
	
	Health = FMath::Clamp(Health-DamegeAmount,0.0f,MaxHealth); //min,max 고정
	
	
	auto* OverHeadUI = Cast<UQuest5HPHUD>(OverHeadUIComp->GetUserWidgetObject());
	if (IsValid(OverHeadUI) == true)
	{
		OverHeadUI->UpdateOverHeadHP();
	}
	
	if (Health <= 0.0f) OnDeath();
	
	return ActualDamage; //데미지 계산 후 실질적으로 입힌 데미지
}

void AQuest5Character::AddHealth(float Amount)
{
	Health = FMath::Clamp(Health+Amount,0.0f,MaxHealth);
	
	auto* OverHeadUI = Cast<UQuest5HPHUD>(OverHeadUIComp->GetUserWidgetObject());
	if (IsValid(OverHeadUI) == true)
	{
		OverHeadUI->UpdateOverHeadHP();
	}
	

}
