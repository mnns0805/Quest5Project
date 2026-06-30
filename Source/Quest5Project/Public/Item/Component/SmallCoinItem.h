#pragma once

#include "CoreMinimal.h"
#include "Item/Component/CoinItem.h"
#include "SmallCoinItem.generated.h"

UCLASS()
class QUEST5PROJECT_API ASmallCoinItem : public ACoinItem
{
	GENERATED_BODY()

public:
	ASmallCoinItem();
	
protected:
	virtual void ActivateItem(AActor* Activator) override;
	
};
