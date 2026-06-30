#include "Character/Player/Quest5PlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "Core/Quest5GameInstance.h"
#include "Core/Quest5GameState.h"
#include "Kismet/GameplayStatics.h"
#include "UI/Quest5MainMenu.h"

AQuest5PlayerController::AQuest5PlayerController()
{
	
}
void AQuest5PlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	//블루프린트에서 인풋 잘 됐는지 유효성 검사
	if (InputMappingContext == nullptr) return; 
	
	// 현재 이 컨트롤러를 소유하고 있는 실제 플레이어(나)의 데이터 포인터를 가져옵니다.
	ULocalPlayer* LocalPlayer = GetLocalPlayer();
	if (IsValid(LocalPlayer) == false) return;
	
	//향상된 subsystem이라는 이름으로 player의 향상 된 입력 매니저를 등록
	auto* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	if (IsValid(Subsystem) == true)
	{
		//player가 등록 된 subsystem에 인풋맵핑 등록 및 우선 조종권 0번으로 등록
		Subsystem->AddMappingContext(InputMappingContext, 0);
	}
	//메인메뉴 호출 
	auto* Quest5GameState = GetWorld()->GetGameState<AQuest5GameState>();
	if (IsValid(Quest5GameState) == true)
	{
		if (Quest5GameState->MenuLevelMapName == nullptr) return;
		
		FString TargetMenuMapName = Quest5GameState->MenuLevelMapName.GetAssetName();
		FString CurrentActualMapNames = UGameplayStatics::GetCurrentLevelName(GetWorld()); 
		
		if (CurrentActualMapNames.Contains(TargetMenuMapName,ESearchCase::IgnoreCase) == false) return;
		
		auto* Quest5Instance = Cast<UQuest5GameInstance>(GetGameInstance());
		if (IsValid(Quest5Instance) == false) return;
		
		bool bIsRestart = Quest5Instance->bIsGameRestart;
		Quest5Instance->bIsGameRestart = false; // 다음 번을 위해 false로 리셋!
		
		ShowMainMenu(bIsRestart);
	}
	
	SetPause(false);
} 

UUserWidget* AQuest5PlayerController::GetHUDWidget() const
{
	return HUDWidgetInstance;
}


void AQuest5PlayerController::ShowMainMenu(bool bIsReStart)
{
	//-> 안전문검사 및 기존 메인메뉴,HUD 정보 삭제
	if (IsValid(HUDWidgetInstance) == true)
	{
		HUDWidgetInstance->RemoveFromParent();
		HUDWidgetInstance = nullptr;	
	}
	
	if (IsValid(MainMenuWidgetInstance) == true)
	{
		MainMenuWidgetInstance->RemoveFromParent();
		MainMenuWidgetInstance = nullptr;
	}
	
	//MainMenuWidgetClass 이름의 메인메뉴 생성
	if (IsValid(MainMenuWidgetClass) == false) return;
	MainMenuWidgetInstance = CreateWidget<UUserWidget>(this, MainMenuWidgetClass);
	
	//생성 된 메인메뉴 적용
	if (IsValid(MainMenuWidgetInstance) == false) return;
	MainMenuWidgetInstance->AddToViewport();
	
	//마우스 커서 움직임 가능하게 적용
	bShowMouseCursor = true;
	SetInputMode(FInputModeUIOnly()); //입력 키가 UI에서만 입력 받게
	
	//인스턴스 된 메인메뉴기반으로 내 커스텀 MainMenu로 형변환
	auto* MainMenu = Cast<UQuest5MainMenu>(MainMenuWidgetInstance);
	if (IsValid(MainMenu) == true)
	{
		MainMenu->UpdateMainMenuDisplay(bIsReStart);
	}
}

void AQuest5PlayerController::ShowGameHUD() //메인메뉴 끄고 HUD 띄우고 현재 정보 UpdateHUD 해!
{
	//-> 안전문검사 및 기존 메인메뉴,HUD 정보 삭제
	if (IsValid(HUDWidgetInstance) == true)
	{
		HUDWidgetInstance->RemoveFromParent();
		HUDWidgetInstance = nullptr;	
	}
	
	if (IsValid(MainMenuWidgetInstance) == true)
	{
		MainMenuWidgetInstance->RemoveFromParent();
		MainMenuWidgetInstance = nullptr;
	}
	
	//HUDWidgetClass 이름의 메인메뉴 생성
	if (IsValid(HUDWidgetClass) == false) return;
	HUDWidgetInstance = CreateWidget<UUserWidget>(this, HUDWidgetClass);
	
	//생성 된 메인메뉴 적용
	if (IsValid(HUDWidgetInstance) == false) return;
	HUDWidgetInstance->AddToViewport();
	
	//마우스 커서 움직임 불가능하게 적용
	bShowMouseCursor = false;
	SetInputMode(FInputModeGameOnly()); //입력 키가 게임에서만 입력 받게
	
	if (IsValid(GetWorld()) == true) //TODO 이건 굳이 쓸 필요가 없지만 혹시 몰라 쓰는 습관..
	{
		auto* Quest5GameState = GetWorld()->GetGameState<AQuest5GameState>();
		if (IsValid(Quest5GameState) == false) return;
		Quest5GameState->UpdateHUD();
	}

}

void AQuest5PlayerController::StartGame()
{
	auto* Quest5GameInstance = 
		Cast<UQuest5GameInstance>(UGameplayStatics::GetGameInstance(this));
	if (IsValid(Quest5GameInstance) == true)
	{
		Quest5GameInstance->CurrentInstanceLevelIndex = 0;
		Quest5GameInstance->TotalScore = 0;
	}
	
	//현재 지정 된 레벨 이름을 알기 위한 노력..(하드코딩 안하려는..)
	auto* Quest5GameState = GetWorld()->GetGameState<AQuest5GameState>();
	if (IsValid(Quest5GameState) == true)
	{
		/*if (Quest5GameState->LevelMapNames.Num() == 0) return;
		
		int32 Index = Quest5Instance->CurrentInstanceLevelIndex;*/
		
		Quest5GameInstance->SavedLevelIndex = 0;
		Quest5GameInstance->SpawnedCoinCount = 0;
		if (Quest5GameState->LevelMapNames.IsValidIndex(0) == false) return;
		
		FString CurrentLevelMapNames = Quest5GameState->LevelMapNames[0].GetAssetName();
		UGameplayStatics::OpenLevel(GetWorld(), FName(CurrentLevelMapNames));
	}
	
	
}


