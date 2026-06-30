#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Quest5HUD.generated.h"


UCLASS()
class QUEST5PROJECT_API UQuest5HUD : public UUserWidget
{
	GENERATED_BODY()
	
public:
	// 블루프린트에 있는 텍스트 상자 이름과 1:1로 매칭시킵니다.

	UPROPERTY(meta = (BindWidget), Transient)
		const TObjectPtr<class UTextBlock> Score;
	UPROPERTY(meta = (BindWidget), Transient)
		const TObjectPtr<class UTextBlock> Wave;	
	UPROPERTY(meta = (BindWidget), Transient)
		const TObjectPtr<class UTextBlock> Level;
	UPROPERTY(meta = (BindWidget), Transient)
		const TObjectPtr<class UTextBlock> NextWaveTime;	
	UPROPERTY(meta = (BindWidget), Transient)
		const TObjectPtr<class UTextBlock> LevelTime;
	
	UPROPERTY(meta = (BindWidget),Transient)
		const TObjectPtr<class UTextBlock> CollectedCoinText;

};
