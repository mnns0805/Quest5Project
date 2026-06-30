#include "Core/Quest5GameInstance.h"

UQuest5GameInstance::UQuest5GameInstance()
{
	
}

void UQuest5GameInstance::AddToScore(int32 Amount)
{
	TotalScore += Amount;
	
}

void UQuest5GameInstance::SpawnCointConter(int32 CoinAmount)
{
	SpawnedCoinCount += CoinAmount;
	
}

