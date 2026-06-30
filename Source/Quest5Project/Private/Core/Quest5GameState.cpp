#include "Core/Quest5GameState.h"

#include "Character/Player/Quest5Character.h"
#include "Character/Player/Quest5PlayerController.h"
#include "Components/TextBlock.h"
#include "Core/Quest5GameInstance.h"
#include "Item/Component/CoinItem.h"
#include "Item/Manager/SpawnVolume.h"
#include "Kismet/GameplayStatics.h"
#include "UI/Quest5HUD.h"

AQuest5GameState::AQuest5GameState()
{
}

void AQuest5GameState::BeginPlay()
{
	Super::BeginPlay();
	
	StartLevel();

	GetWorldTimerManager().SetTimer(
		HUDUpdateTimerHandle,
		this,
		&AQuest5GameState::UpdateHUD,
		0.1f,
		true);
}

void AQuest5GameState::AddToTalScore(int32 Amount)
{
	UQuest5GameInstance* Quest5GameInstance =
		Cast<UQuest5GameInstance>(GetGameInstance());
	if (Quest5GameInstance == nullptr) return;

	Quest5GameInstance->AddToScore(Amount);
}

void AQuest5GameState::Wave()
{
	GetWorldTimerManager().ClearTimer(LevelTimerHandle);
	GetWorldTimerManager().ClearTimer(WaveTimerHandle);
	GetWorldTimerManager().ClearTimer(WaveSpawnTimerHandle);

	//다음 레벨 입장 조건 달성 시 해당 레발 종료
	if (CurrentWaveIndex > 2) return EndLevel();

	//WaveSpawnDuration = CurrentLevelDuration /*+ (ReduceWaveTime * MaxWaveSpawnIndex)*/;
	//CurrentWaveDuration = WaveSpawnDuration; //최초 출고설정 웨이브시간 값으로 초기화 -> 이후 변경 된 웨이브시간으로 설정
	
	
	
	//1차 웨이브
	if (CurrentWaveIndex == 0)
	{
		CurrentWaveDuration = MaxLevelDuration;
	}
	
	//2차 웨이브 이상
	if (CurrentWaveIndex >= 1)
	{
		CurrentWaveDuration = MaxLevelDuration;
		CurrentWaveDuration -= (ReduceWaveTime * CurrentWaveIndex);
		
		WaveSpawnDuration = CurrentWaveDuration;
		CurrentLevelDuration += CurrentWaveDuration;
	}	
	
	
	//웨이브 아이템 스폰 타이머
	GetWorldTimerManager().SetTimer(
		WaveSpawnTimerHandle, this, &AQuest5GameState::SpawnItem,
		CurrentWaveDuration, false);
	
	GetWorldTimerManager().SetTimer(
	WaveTimerHandle, this, &AQuest5GameState::OnWaveTimeUp,
	CurrentWaveDuration, false);
	
	GetWorldTimerManager().SetTimer(
		LevelTimerHandle, this, &AQuest5GameState::OnLevelTimeUp,
		CurrentLevelDuration, false);



	UpdateHUD();

	CurrentWaveDuration = WaveSpawnDuration;

}

void AQuest5GameState::SpawnItem()
{

	TArray<AActor*> FoundVolumes;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ASpawnVolume::StaticClass(), FoundVolumes);

	const int32 ItemToSpawn = 40;
	
	int32 CoinCount = 0;
	
	if (FoundVolumes.Num() <= 0) return;
	
	for (int32 i = 0; i < ItemToSpawn; i++)
	{
		int32 VolumeIndex = i % FoundVolumes.Num(); //0,1,2 0,1,2 0,1,2 골고루 순환배치 하는 용도
		ASpawnVolume* SpawnVolume = Cast<ASpawnVolume>(FoundVolumes[VolumeIndex]);
		if (SpawnVolume == nullptr) continue;

		AActor* SpawnedActor = SpawnVolume->SpawnRandomItem();
		if (SpawnedActor == nullptr) continue;
		
		auto* CoinItem = Cast<ACoinItem>(SpawnedActor);
		if (IsValid(CoinItem) == false) continue;
		CoinCount++;
	}
	
	auto* Quest5GameInstance = GetWorld()->GetGameInstance<UQuest5GameInstance>();
	if (Quest5GameInstance == nullptr) return;
	Quest5GameInstance->SpawnedCoinCount = CoinCount;
	
	++CurrentWaveIndex;

	if (CurrentWaveIndex > 2 )
	{
		GetWorldTimerManager().ClearTimer(LevelTimerHandle);
		GetWorldTimerManager().ClearTimer(WaveTimerHandle);
		GetWorldTimerManager().ClearTimer(WaveSpawnTimerHandle);
		OnGameOver();
		return;
	}

	Wave();
}

void AQuest5GameState::EndLevel()
{
	auto* Quest5GameInstance = GetWorld()->GetGameInstance<UQuest5GameInstance>();
	if (Quest5GameInstance == nullptr) return;
	Quest5GameInstance->SpawnedCoinCount = 0;
	
	CurrentWaveIndex = 0;
	CollectedCoinsCount = 0;

	GetWorldTimerManager().ClearTimer(LevelTimerHandle);
	GetWorldTimerManager().ClearTimer(WaveTimerHandle);
	GetWorldTimerManager().ClearTimer(WaveSpawnTimerHandle);

	int32 TotalRegisteredLevels = LevelMapNames.Num(); //에디터에서 지정 된 레벨의 배열 갯수 대입
	AddToTalScore(Score);
	++CurrentLevelIndex;

	Quest5GameInstance->SavedLevelIndex = CurrentLevelIndex; //TODO 이게 어떻게 가능한거지?

	if (CurrentLevelIndex >= TotalRegisteredLevels) return OnGameOver(); //총 레벨 수 보다 현재 레벨이 높으면 게임종료
	if (LevelMapNames.IsValidIndex(CurrentLevelIndex) == false) return;

	UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(),LevelMapNames[CurrentLevelIndex]);
}

void AQuest5GameState::StartLevel()
{
	//최초 입장 시 메뉴레벨->현재 레벨이 메뉴레벨이라면 HUD는 보여줄 필요 없으므로 return
	if (MenuLevelMapName.IsNull() == false)
	{
		FString TargetMenuMapName = MenuLevelMapName.GetAssetName();
		FString CurrentActualMapNames = UGameplayStatics::GetCurrentLevelName(GetWorld());

		if (CurrentActualMapNames.Contains(TargetMenuMapName, ESearchCase::IgnoreCase) == true) return;
	}

	//레벨 오픈마다 HUD 보여줌
	auto* Quest5PlayerController = GetWorld()->GetFirstPlayerController<AQuest5PlayerController>();
	if (IsValid(Quest5PlayerController) == false) return;
	Quest5PlayerController->ShowGameHUD();

	UQuest5GameInstance* Quest5GameInstance = Cast<UQuest5GameInstance>(GetGameInstance());
	if (Quest5GameInstance == nullptr) return;
	CurrentLevelIndex = Quest5GameInstance->SavedLevelIndex; //현재 레벨 정보 게임 인스턴스에 저장

	Wave();

}

void AQuest5GameState::OnLevelTimeUp()
{
	OnGameOver();
}

void AQuest5GameState::OnWaveTimeUp()
{
	OnGameOver();
}

void AQuest5GameState::OnCoinCollected()
{
	auto* Quest5GameInstance = GetWorld()->GetGameInstance<UQuest5GameInstance>();
	if (Quest5GameInstance == nullptr) return;
	int32 CurrentCoinCount = Quest5GameInstance->SpawnedCoinCount;
	
	CollectedCoinsCount++;

	if (CurrentCoinCount <= 0) return;
	if (CollectedCoinsCount < CurrentCoinCount) return;
	
	GetWorldTimerManager().ClearTimer(LevelTimerHandle);
	GetWorldTimerManager().ClearTimer(WaveTimerHandle);
	GetWorldTimerManager().ClearTimer(WaveSpawnTimerHandle);
	CollectedCoinsCount = 0;
	Quest5GameInstance->SpawnedCoinCount = 0;
	
	if (CurrentWaveIndex >= 2) return EndLevel();
	
	SpawnItem();
}

int32 AQuest5GameState::GetScore()
{
	return Score;
}

void AQuest5GameState::OnGameOver()
{
	auto* PlayerController = Cast<AQuest5PlayerController>(GetWorld()->GetFirstPlayerController());
	if (IsValid(PlayerController) == false) return;
	PlayerController->SetPause(true);

	auto* Quest5GameInstance = Cast<UQuest5GameInstance>(GetGameInstance());
	if (IsValid(Quest5GameInstance) == true)
	{
		Quest5GameInstance->bIsGameRestart = true;
		PlayerController->ShowMainMenu(Quest5GameInstance->bIsGameRestart);
	}

	auto* PlayerCharacter = Cast<AQuest5Character>(PlayerController->GetPawn());
	if (IsValid(PlayerCharacter) == true)
	{
		if (PlayerCharacter->GetHealth() > 0) return;

		UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(), MenuLevelMapName);
	}
}

void AQuest5GameState::UpdateHUD()
{
	//플레이어 컨트롤러 검사
	APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
	if (IsValid(PlayerController) == false) return;

	//내 커스텀 컨트롤러로 형변환
	auto* Quest5PlayerController = Cast<AQuest5PlayerController>(PlayerController);
	if (IsValid(Quest5PlayerController) == false) return;

	//게임 인스턴스 검사를 위해 정보 가져옴
	UGameInstance* GameInstance = GetGameInstance();
	if (IsValid(GameInstance) == false) return;

	//내 커스텀 게임 인스턴스로 형변환
	auto* Quest5GameInstance = Cast<UQuest5GameInstance>(GameInstance);
	if (IsValid(Quest5GameInstance) == false) return;

	//내 커스텀 HUDWidget(UQuest5HUD)으로 형변환
	auto* HUDWidget = Cast<UQuest5HUD>(Quest5PlayerController->GetHUDWidget());
	if (IsValid(HUDWidget) == false) return;

	//검문소를 거치고 합격한 실제 HUD 출력용으로 쓸 데이터 중 하나
	float RemainingWaveTime = GetWorldTimerManager().GetTimerRemaining(WaveSpawnTimerHandle);
	float RemainingLevelTime = GetWorldTimerManager().GetTimerRemaining(LevelTimerHandle);
	int32 RemainingLevelTimeMinutes = RemainingLevelTime / 60.0f;
	auto RemainingLevelTimeSeconds = static_cast<int32>(RemainingLevelTime) % 60;

	if (IsValid(HUDWidget->LevelTime) == false)	return;
	if (IsValid(HUDWidget->NextWaveTime) == false)	return;
	if (IsValid(HUDWidget->Level) == false)	return;
	if (IsValid(HUDWidget->Score) == false)	return;
	if (IsValid(HUDWidget->Wave) == false)	return;
	if (IsValid(HUDWidget->CollectedCoinText) == false)	return;
	
	if (RemainingWaveTime <= 0.0f)
	{
		HUDWidget->LevelTime->SetText(FText::FromString(FString::Printf(TEXT("LevelTime: 00 : 00"))));
		HUDWidget->NextWaveTime->SetText(FText::FromString(FString::Printf(TEXT("NextSpawnTime: 0.0"))));
	}

	if (RemainingWaveTime > 0.0f)
	{
		// %.1f -> 소수점 첫째자리까지만 표시
		HUDWidget->LevelTime->SetText(FText::FromString(
			FString::Printf(TEXT("LevelTime: %d : %02d"), RemainingLevelTimeMinutes, RemainingLevelTimeSeconds)));
		HUDWidget->NextWaveTime->SetText(
			FText::FromString(FString::Printf(TEXT("NextSpawnTime: %.1f"), RemainingWaveTime)));
	}

	HUDWidget->Level->SetText(
		FText::FromString(FString::Printf(TEXT("Level: %d"), Quest5GameInstance->SavedLevelIndex + 1)));
	HUDWidget->Score->SetText(FText::FromString(FString::Printf(TEXT("Score: %d"), Quest5GameInstance->TotalScore)));
	HUDWidget->Wave->SetText(FText::FromString(FString::Printf(TEXT("Wave: %d"), CurrentWaveIndex + 1)));
	HUDWidget->CollectedCoinText->SetText(
		FText::FromString(FString::Printf(TEXT("CollectedCoin: %d / %d"), CollectedCoinsCount, Quest5GameInstance->SpawnedCoinCount)));
}
