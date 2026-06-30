#include "Item/Component/MineItem.h"

#include "Character/Player/Quest5Character.h"
#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystem.h"
#include "Particles/ParticleSystemComponent.h"

AMineItem::AMineItem()
{
	ExplosionCollision = CreateDefaultSubobject<USphereComponent>("ExplosionCollision");
	ExplosionCollision->SetSphereRadius(ExplosionRadius);
	ExplosionCollision->SetCollisionProfileName(Overlap);
	ExplosionCollision->SetupAttachment(SceneComp);
	
	BaseCollision->SetSphereRadius(200.0f);
	BaseCollision->SetRelativeLocation(FVector(0.0f, 0.0f, 30.0f));
	
	//ItemType = "Mine";
}

void AMineItem::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (IsValid(GetWorld()) == false) return;
	GetWorld()->GetTimerManager().ClearTimer(ExplodeTimerHandle);
	
	Super::EndPlay(EndPlayReason);
}

void AMineItem::Explode()
{
	
	if (IsValid(ExplosionParticle) == true)
	{
		UGameplayStatics::SpawnEmitterAtLocation(
		   GetWorld(), 
	   ExplosionParticle,
		   GetActorLocation(),
		   GetActorRotation(),
		   true);
	}

	
	if (IsValid(ExplosionSound) == true)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), ExplosionSound, GetActorLocation(), 0.3f);
		
	}
	
	
	TArray<AActor*> OverlappingActors;
	ExplosionCollision->GetOverlappingActors(OverlappingActors);

	for (AActor* Actor : OverlappingActors)
	{
		auto* TargetPlayer = Cast<AQuest5Character>(Actor);
		if (IsValid(TargetPlayer) == false) continue;
		
		
		UGameplayStatics::ApplyDamage(TargetPlayer,ExplosionDamage,
			nullptr,this,UDamageType::StaticClass());
	}
	
	if (IsValid(PickupParticleComp) == true)
	{
		PickupParticleComp->DestroyComponent();
	}
	
	DestroyItem();
	
}

void AMineItem::ActivateItem(AActor* Activator)
{
	if (bHasExploded == true) return;
	
	Super::ActivateItem(Activator); //BaseItem의 효과 호출
	
	auto* Player = Cast<AQuest5Character>(Activator);
	if (IsValid(Player) == false) return;
	
	GetWorld()->GetTimerManager().SetTimer(ExplodeTimerHandle,this, 
	&AMineItem::Explode,ExplosionDelay,false);
	
	
	bHasExploded = true;
}
