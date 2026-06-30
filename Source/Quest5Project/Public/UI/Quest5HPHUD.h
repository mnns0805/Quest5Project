#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Quest5HPHUD.generated.h"

UCLASS()
class QUEST5PROJECT_API UQuest5HPHUD : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(meta = (BindWidget), Transient)
	const	TObjectPtr<class UTextBlock> OverHeadHP;
	
	void UpdateOverHeadHP();
	
	
	
};
