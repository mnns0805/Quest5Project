#pragma once

#include "CoreMinimal.h"
#include "Item/Base/BaseItem.h"
#include "HealingItem.generated.h"

UCLASS()
class QUEST5PROJECT_API AHealingItem : public ABaseItem
{
	GENERATED_BODY()

public:
	AHealingItem();

protected:
	virtual void Tick(float DeltaSeconds) override;
	virtual void ActivateItem(AActor* Activator) override;
	
	UPROPERTY(EditAnywhere, Category = "Item")
	float RotationSpeed = 100.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	int32 HealAmount = 20.0f;
};
