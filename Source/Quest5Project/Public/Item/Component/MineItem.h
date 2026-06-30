#pragma once

#include "CoreMinimal.h"
#include "Item/Base/BaseItem.h"
#include "MineItem.generated.h"

UCLASS()
class QUEST5PROJECT_API AMineItem : public ABaseItem
{
	GENERATED_BODY()

public:
	AMineItem();

protected:
	
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void ActivateItem(AActor* Activator) override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	float ExplosionDelay = 3.0f;	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	float ExplosionRadius = 300.0f;	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	float ExplosionDamage = 30.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	TObjectPtr<class USphereComponent> ExplosionCollision;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Effects")
	TObjectPtr<class UParticleSystem> ExplosionParticle;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Effects")
	TObjectPtr<class USoundBase> ExplosionSound;
	
	void Explode();
	
	FTimerHandle ExplodeTimerHandle;
	
	bool bHasExploded = false;
};
