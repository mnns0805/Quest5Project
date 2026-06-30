#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Quest5GameInstance.generated.h"


UCLASS()
class QUEST5PROJECT_API UQuest5GameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
	UQuest5GameInstance();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "GameData")
		int32 TotalScore = 0;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "GameData")
		int32 CurrentInstanceLevelIndex = 0;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "GameData")
		int32 SavedLevelIndex = 0;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Coin")
		int32 SpawnedCoinCount = 0;
	
	UFUNCTION(BlueprintCallable, Category = "GameData")
		void AddToScore(int32 Amount);
	
	bool bIsGameRestart = false;
	
	void SpawnCointConter(int32 CoinAmount);
};
