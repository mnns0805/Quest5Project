#include "UI/Quest5HPHUD.h"

#include "Character/Player/Quest5Character.h"
#include "Core/Quest5GameInstance.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"

void UQuest5HPHUD::UpdateOverHeadHP()
{
	if (IsValid(OverHeadHP) == false) return;

	auto* Quest5Character = Cast<AQuest5Character>(UGameplayStatics::GetPlayerCharacter(GetWorld(),0));
	if (IsValid(Quest5Character) == false) return;
	
	float CurrentHealth = Quest5Character->GetHealth();
	FString HpToString = FString::FromInt(CurrentHealth);
	
	auto* Quest5Instance = Cast<UQuest5GameInstance>(GetGameInstance());
	if (IsValid(Quest5Instance) == false) return;
	
	OverHeadHP->SetText(FText::FromString(FString::Printf(TEXT("%.0f / %.0f"), CurrentHealth, Quest5Character->MaxHealth)));
	OverHeadHP->SetColorAndOpacity(FColor::Green);
	
	if (CurrentHealth <= 0)
	{
		OverHeadHP->SetColorAndOpacity(FColor::Red);
	}
	
	

		

	
}
