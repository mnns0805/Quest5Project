#include "Item/Manager/SpawnVolume.h"

#include "Components/BoxComponent.h"
#include "Core/Quest5GameInstance.h"
#include "Item/Component/CoinItem.h"
#include "Item/Manager/ItemSpawnRow.h"

ASpawnVolume::ASpawnVolume()
{
	SceneComp = CreateDefaultSubobject<USceneComponent>("SceneComp");
	SetRootComponent(SceneComp);
	
	SpawningBox = CreateDefaultSubobject<UBoxComponent>("SpawningBox");
	SpawningBox->SetupAttachment(SceneComp);
	
	ItemDataTable = nullptr;
}

void ASpawnVolume::BeginPlay()
{
	Super::BeginPlay();
	
	int32 CoinCount = 0;
	
	for (int32 i = 0; i < SpawnItemIndex; i++)
	{
		AActor* SpawnedActor = SpawnRandomItem();
       
		if (SpawnedActor == nullptr) continue;
       
		auto* CoinItem = Cast<ACoinItem>(SpawnedActor);
		if (IsValid(CoinItem) == false) continue;
		CoinCount++;
	}
	
	auto* Quest5GameInstance = GetWorld()->GetGameInstance<UQuest5GameInstance>();
	if (IsValid(Quest5GameInstance) == false) return;
	Quest5GameInstance->SpawnCointConter(CoinCount);
	
}


AActor* ASpawnVolume::SpawnRandomItem()
{
	FItemSpawnRow* SelectedRow = GetRandomItem();
	if (SelectedRow == nullptr) return nullptr;
	
	UClass* ActualItemClass = SelectedRow->ItemClass.Get();
	if (ActualItemClass == nullptr) return nullptr;
	
	return  SpawnItem(ActualItemClass);
}

FItemSpawnRow* ASpawnVolume::GetRandomItem() const
{
	if (ItemDataTable == nullptr) return nullptr;
	
	TArray<FItemSpawnRow*> AllRows;
	//static const를 써서 처음이자 마지막으로 한번만 이 코드가 실행되도록 최적화
	static const FString ContextString((TEXT("ItemSpawnContext")));
	ItemDataTable->GetAllRows(ContextString,AllRows);
	
	if (AllRows.IsEmpty()) return nullptr;
	
	float TotalChance = 0.0f;
	
	for (const FItemSpawnRow* Row : AllRows)
	{
		if (Row == nullptr) continue;
		TotalChance += Row->SpawnChance;
	}
	
	const float RandValue = FMath::RandRange(0.0f,TotalChance);
	float AccumulateChance = 0.0f;
	
	for (FItemSpawnRow* Row : AllRows)
	{
		if (Row == nullptr) continue;
		AccumulateChance += Row->SpawnChance;
		if (RandValue <= AccumulateChance) return Row;
	}
	return nullptr;
}

FVector ASpawnVolume::GetRandomPointInVolume() const
{
	//랜덤좌표
	FVector BoxExtent = SpawningBox->GetScaledBoxExtent();
	//랜덤컨포넌트
	FVector BoxOrigin = SpawningBox->GetComponentLocation();
	
	return BoxOrigin + FVector(
		FMath::FRandRange(-BoxExtent.X,BoxExtent.X),
		FMath::FRandRange(-BoxExtent.Y,BoxExtent.Y),
		FMath::FRandRange(-BoxExtent.Z,BoxExtent.Z)
		);
}

AActor* ASpawnVolume::SpawnItem(const TSubclassOf<AActor> ItemClass)
{
	if (ItemClass == nullptr) return nullptr;
	
	return  GetWorld()->SpawnActor<AActor>(
		ItemClass,GetRandomPointInVolume(),FRotator::ZeroRotator);
}



