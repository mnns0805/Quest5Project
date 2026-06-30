#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Quest5MainMenu.generated.h"

UENUM()
enum EMainMenuDisplay : uint8
{
	TotalScore,
	GameOver,
	Start,
};

UCLASS()
class QUEST5PROJECT_API UQuest5MainMenu : public UUserWidget
{
	GENERATED_BODY()
	
public:
	virtual void NativeConstruct();
	
	UPROPERTY(meta = (BindWidget),Transient)
		const TObjectPtr<class UTextBlock> StartButtonText; 
	UPROPERTY(meta = (BindWidget),Transient)
		const TObjectPtr<class UTextBlock> TotalScoreTextBlock;	
	UPROPERTY(meta = (BindWidget),Transient)
		const TObjectPtr<class UTextBlock> GameOverTextBlock;
	UPROPERTY(meta = (BindWidget),Transient)
		const TObjectPtr<class UTextBlock> MainMenuText;	
	UPROPERTY(meta = (BindWidget),Transient)
		const TObjectPtr<class UTextBlock> Title;
	UPROPERTY(meta = (BindWidget),Transient)
	const TObjectPtr<class UImage> Image01;
	
	
	

	
	UPROPERTY(meta = (BindWidget),Transient)
		const TObjectPtr<class UButton> StartButton;	
	UPROPERTY(meta = (BindWidget),Transient)
		TObjectPtr<class UButton> MainMenuButton;
	UPROPERTY(meta = (BindWidget),Transient)
	TObjectPtr<class UButton> QuitButton;
	
	
	UPROPERTY(meta = (BindWidgetAnim), Transient)
		const TObjectPtr<UWidgetAnimation> GameOverOpacityAnim;
	
	UFUNCTION()
	void OnStartButtonClicked();
	UFUNCTION()
	void OnMainMenuButtonClicked();
	UFUNCTION()
	void OnQuitButtonClicked();
	
	void UpdateMainMenuDisplay(bool bIsReStart = false);
};
