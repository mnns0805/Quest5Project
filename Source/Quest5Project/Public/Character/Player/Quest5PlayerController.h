#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Quest5PlayerController.generated.h"

class UInputAction;
class UInputMappingContext;

UCLASS()
class QUEST5PROJECT_API AQuest5PlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	AQuest5PlayerController();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
		TObjectPtr<UInputMappingContext> InputMappingContext = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
		TObjectPtr<UInputAction> MoveAction = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
		TObjectPtr<UInputAction> JumpAction = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
		TObjectPtr<UInputAction> LookAction = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
		TObjectPtr<UInputAction> SprintAction = nullptr;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD")
		TSubclassOf<class UUserWidget> HUDWidgetClass = nullptr;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HUD")
		TObjectPtr<UUserWidget> HUDWidgetInstance = nullptr;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Menu")
		TSubclassOf<class UUserWidget> MainMenuWidgetClass = nullptr;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Menu")
		TObjectPtr<UUserWidget> MainMenuWidgetInstance = nullptr;

	
	UFUNCTION(BlueprintPure, Category = "HUD")
		UUserWidget* GetHUDWidget() const;
	UFUNCTION(BlueprintCallable, Category = "HUD")
		void ShowGameHUD();
	
	UFUNCTION(BlueprintCallable, Category = "Menu")
		void ShowMainMenu(bool bIsReStart);
	UFUNCTION(BlueprintCallable, Category = "Menu")
		void StartGame();
	
	
protected:
	virtual void BeginPlay() override;
};
