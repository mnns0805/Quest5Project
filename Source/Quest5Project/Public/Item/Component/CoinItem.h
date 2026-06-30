#pragma once

#include "CoreMinimal.h"
#include "Item/Base/BaseItem.h"
#include "CoinItem.generated.h"

UCLASS()
class QUEST5PROJECT_API ACoinItem : public ABaseItem
{
	GENERATED_BODY()
	
public:
	ACoinItem();
	UClass* Monster;
	
protected:
	virtual void Tick(float DeltaSeconds) override;
	virtual void ActivateItem(AActor* Activator) override;
	
	UPROPERTY(EditAnywhere, Category = "Item")
		float RotationSpeed = 120.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
		int32 PointValue = 0;
	
};
