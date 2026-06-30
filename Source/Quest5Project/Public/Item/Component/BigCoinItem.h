#pragma once

#include "CoreMinimal.h"
#include "Item/Component/CoinItem.h"
#include "BigCoinItem.generated.h"

UCLASS()
class QUEST5PROJECT_API ABigCoinItem : public ACoinItem
{
	GENERATED_BODY()

public:
	ABigCoinItem();

protected:
	virtual void ActivateItem(AActor* Activator) override;
	
};
