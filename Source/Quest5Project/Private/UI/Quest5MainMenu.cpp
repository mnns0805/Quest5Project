#include "UI/Quest5MainMenu.h"
#include "Character/Player/Quest5PlayerController.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Core/Quest5GameInstance.h"
#include "Components/TextBlock.h"
#include "Core/Quest5GameState.h"
#include "Kismet/KismetSystemLibrary.h"

void UQuest5MainMenu::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (StartButton == nullptr) return;
	StartButton->OnClicked.AddDynamic(this, &UQuest5MainMenu::OnStartButtonClicked);
	
	if (MainMenuButton == nullptr) return;
	MainMenuButton->OnClicked.AddDynamic(this, &UQuest5MainMenu::OnMainMenuButtonClicked);
	
	if (MainMenuButton == nullptr) return;
	QuitButton->OnClicked.AddDynamic(this, &UQuest5MainMenu::OnQuitButtonClicked);
	
}

void UQuest5MainMenu::OnStartButtonClicked()
{
	auto* Quest5PlayerController = GetWorld()->GetFirstPlayerController<AQuest5PlayerController>();
	if (IsValid(Quest5PlayerController) == false) return;
	
	Quest5PlayerController->StartGame();
	
	auto* Quest5GameState = Cast<AQuest5GameState>(GetWorld()->GetGameState());
	Quest5GameState->UpdateHUD();	
}

void UQuest5MainMenu::OnMainMenuButtonClicked()
{
	auto* Quest5PlayerController = GetWorld()->GetFirstPlayerController<AQuest5PlayerController>();
	if (IsValid(Quest5PlayerController) == false) return;
	Quest5PlayerController->ShowMainMenu(false);
}

void UQuest5MainMenu::OnQuitButtonClicked()
{
	UKismetSystemLibrary::QuitGame(
		GetWorld(), 
		GetWorld()->GetFirstPlayerController(),
		EQuitPreference::Quit,
		false);
}

void UQuest5MainMenu::UpdateMainMenuDisplay(bool bIsReStart)
{
	auto* SpartaGameInstance = Cast<UQuest5GameInstance>(GetGameInstance());
	if (IsValid(SpartaGameInstance) == false) return;
	
	int32 CurrentTotalScore = SpartaGameInstance->TotalScore;
	FString CombineTotalScoreString = TEXT("TOTAL: ") + FString::FromInt(CurrentTotalScore);
	
	if (bIsReStart == true)
	{
		PlayAnimation(GameOverOpacityAnim,0.0f,0);
		
		if (IsValid(StartButtonText) == true)
		StartButtonText->SetText(FText::FromString(TEXT("RESTART")));
		
		if (IsValid(TotalScoreTextBlock) == true)
		TotalScoreTextBlock->SetText(FText::FromString(CombineTotalScoreString));
		
		if (IsValid(GameOverTextBlock) == true)
		GameOverTextBlock->SetText(FText::FromString(TEXT("GAME OVER")));
		
		if (IsValid(MainMenuText) == true)
		MainMenuText->SetText(FText::FromString(TEXT("MAIN MENU")));
		
		MainMenuButton->SetVisibility(ESlateVisibility::Visible);
		
		Title->SetVisibility(ESlateVisibility::Hidden);
		Image01->SetVisibility(ESlateVisibility::Hidden);
		QuitButton->SetVisibility(ESlateVisibility::Hidden);
		

		
		return;
	}
	
	if (bIsReStart == false)
	{
		if (IsValid(StartButtonText) == true)
		StartButtonText->SetText(FText::FromString(TEXT("START")));
		
		if (IsValid(TotalScoreTextBlock) == true)
		TotalScoreTextBlock->SetText(FText::FromString(TEXT("")));
		
		if (IsValid(GameOverTextBlock) == true)
		GameOverTextBlock->SetText(FText::FromString(TEXT("")));
		
		MainMenuButton->SetVisibility(ESlateVisibility::Hidden);	
		
		Title->SetVisibility(ESlateVisibility::Visible);
		Image01->SetVisibility(ESlateVisibility::Visible);
		QuitButton->SetVisibility(ESlateVisibility::Visible);
		
		return;
	}
}
