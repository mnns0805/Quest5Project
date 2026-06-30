#include "Item/Component/HealingItem.h"

#include "Character/Player/Quest5Character.h"


AHealingItem::AHealingItem()
{
	PrimaryActorTick.bCanEverTick = true;
	ItemType = "Healing";
}

void AHealingItem::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!FMath::IsNearlyZero(RotationSpeed))
	{
		AddActorLocalRotation(FRotator(0.0f, RotationSpeed * DeltaSeconds, 0.0f));
	}
}

void AHealingItem::ActivateItem(AActor* Activator)
{
	Super::ActivateItem(Activator); //BaseItem의 효과 호출
	
	AQuest5Character* Player = Cast<AQuest5Character>(Activator);
	if (Player == nullptr) return;
	
	Player->AddHealth(HealAmount);
	
	DestroyItem();
}


