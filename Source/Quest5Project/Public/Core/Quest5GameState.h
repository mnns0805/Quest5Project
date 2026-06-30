#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameState.h"

#include "Quest5GameState.generated.h"

UCLASS()
class QUEST5PROJECT_API AQuest5GameState : public AGameState
{
	GENERATED_BODY()
	
public:
	AQuest5GameState();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Score")
		int32 Score = 0;
	/*UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Coin")
		int32 SpawnedCoin = 0;*/
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Coin")
		int32 CollectedCoinsCount = 0;	
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Wave")
		float WaveSpawnDuration = 0.0f;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Wave")
		float CurrentWaveDuration = 0.0f;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Wave")
		int32 CurrentWaveIndex = 0;	
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Level")
		float MaxLevelDuration = 60.0f;	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Level")
		float CurrentLevelDuration = MaxLevelDuration;	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Level")
		int32 CurrentLevelIndex = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Level")
		TArray<TSoftObjectPtr<UWorld>> LevelMapNames;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "MenuLevel")
		TSoftObjectPtr<UWorld> MenuLevelMapName;
	
	UFUNCTION(BlueprintPure, Category = "Score")
		int32 GetScore();
	UFUNCTION(BlueprintCallable, Category = "Score")
		void AddToTalScore(int32 Amount);
	
	UFUNCTION(BlueprintCallable, Category = "Level")
		void OnGameOver();	
	
	void OnCoinCollected();
	void UpdateHUD();
	
protected:
	virtual void BeginPlay() override;
	
	void StartLevel(); 
	void OnLevelTimeUp();
	void OnWaveTimeUp();
	void EndLevel();
	void SpawnItem();
	void Wave();
	
	FTimerHandle LevelTimerHandle;
	FTimerHandle WaveTimerHandle;
	FTimerHandle WaveSpawnTimerHandle;
	FTimerHandle HUDUpdateTimerHandle;
	
	const int32 MaxWaveSpawnIndex = 2;
	const float ReduceWaveTime = 15.0f;
};
