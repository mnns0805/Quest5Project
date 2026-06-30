#include "Item/Component/SmallCoinItem.h"


ASmallCoinItem::ASmallCoinItem()
{
	PointValue = 10;
	ItemType = "SmallCoin";
}


void ASmallCoinItem::ActivateItem(AActor* Activator)
{
	ACoinItem::ActivateItem(Activator);
}
