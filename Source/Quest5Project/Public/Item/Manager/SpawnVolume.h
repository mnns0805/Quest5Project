#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SpawnVolume.generated.h"

struct FItemSpawnRow;

UCLASS()
class QUEST5PROJECT_API ASpawnVolume : public AActor
{
	GENERATED_BODY()
	
public:	
	ASpawnVolume();
	
protected:
	virtual void BeginPlay() override;
	
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Spawning")
		TObjectPtr<USceneComponent> SceneComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Spawning")
		TObjectPtr<class UBoxComponent> SpawningBox;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Spawning")
		TObjectPtr<UDataTable> ItemDataTable;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Spawning")
	int32 SpawnItemIndex = 40;
	
	UFUNCTION(BlueprintCallable, Category="Spawning")
		FVector GetRandomPointInVolume() const;
	UFUNCTION(BlueprintCallable, Category="Spawning")
		AActor* SpawnRandomItem();
	
	AActor* SpawnItem(TSubclassOf<AActor> ItemClass);
	

	
	FItemSpawnRow*  GetRandomItem() const;
	

	
};
