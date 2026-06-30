#include "Item/Component/CoinItem.h"

#include "ScreenPass.h"
#include "Character/Player/Quest5Character.h"
#include "Core/Quest5GameState.h"

ACoinItem::ACoinItem()
{
	PrimaryActorTick.bCanEverTick = true;
	
	ItemType = "DefaultCoin";
}

void ACoinItem::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!FMath::IsNearlyZero(RotationSpeed))
	{
		AddActorLocalRotation(FRotator(0.0f, RotationSpeed * DeltaSeconds, 0.0f));
	}
}

void ACoinItem::ActivateItem(AActor* Activator)
{
	Super::ActivateItem(Activator); //BaseItem의 효과 호출
	
	auto* Player = Cast<AQuest5Character>(Activator);
	if (Player == nullptr) return;
	
	UWorld* World = Player->GetWorld();
	if (World == nullptr) return;
	
	auto* GameState = World->GetGameState<AQuest5GameState>();
	if (GameState == nullptr) return;
	
	GameState->AddToTalScore(PointValue);
	GameState->OnCoinCollected();
	DestroyItem();
}

