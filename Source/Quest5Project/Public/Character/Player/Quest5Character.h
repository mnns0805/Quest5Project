#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Quest5Character.generated.h"

struct FInputActionValue;
class UCameraComponent;
class USpringArmComponent;

UCLASS()
class QUEST5PROJECT_API AQuest5Character : public ACharacter
{
	GENERATED_BODY()

public:
	AQuest5Character();
	
	UPROPERTY(EditAnywhere, Category= "Camera")
		TObjectPtr<USpringArmComponent> SpringArmComp;
	UPROPERTY(EditAnywhere, Category= "Camera")
		TObjectPtr<UCameraComponent> CameraComp;
	
	UPROPERTY(EditAnywhere, Category= "UI")
		TObjectPtr<class UWidgetComponent> OverHeadUIComp;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite ,Category= "Health")
		float MaxHealth = 100.0f;
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite ,Category= "Health")
		float Health = MaxHealth;
	
	UFUNCTION(BlueprintPure, Category= "Health")
		float GetHealth() const;
	UFUNCTION(BlueprintCallable, Category = "Health")
		void AddHealth(float Amount);
	


protected:
	
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual float TakeDamage(
		float DamegeAmount,
		struct FDamageEvent const& DamageEvent,
		AController* EventInstigator,
		AActor* DamageCauser) override;
	
	
	UFUNCTION()
		void Move(const FInputActionValue& Value);
	UFUNCTION()
		void StartJump(const FInputActionValue& Value);
	UFUNCTION()
		void StopJump(const FInputActionValue& Value);
	UFUNCTION()
		void Look(const FInputActionValue& Value);
	UFUNCTION()
		void StartSprint(const FInputActionValue& Value);
	UFUNCTION()
		void StopSprint(const FInputActionValue& Value);
	
	void OnDeath();
	
private:
	//스프린트 전용
	float NormalSpeed;
	float SprintSpeedMultiplier;
	float SprintSpeed;
};
