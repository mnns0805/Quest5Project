#include "Item/Base/BaseItem.h"

#include "ActiveSound.h"
#include "Item/Component/CoinItem.h"
#include "IDetailTreeNode.h"
#include "Character/Player/Quest5Character.h"
#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystem.h"
#include "Particles/ParticleSystemComponent.h"

ABaseItem::ABaseItem()
{
	SceneComp = CreateDefaultSubobject<USceneComponent>("Scene");
	SetRootComponent(SceneComp);
	
	BaseCollision = CreateDefaultSubobject<USphereComponent>("Collision");
	BaseCollision->SetupAttachment(SceneComp);
	BaseCollision->SetRelativeLocation(FVector(0,0,30));
	BaseCollision->SetCollisionProfileName(Overlap);
	
	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>("StaticMesh");
	StaticMeshComp->SetupAttachment(BaseCollision);
	
	BaseCollision->OnComponentBeginOverlap.AddDynamic(this, &ABaseItem::OnItemOverlap);
	//&ABaseItem --> 지금 당장 실행이 아닌 주소값 참조만 하는 상태로 있다가
	//특정 조건이 갖춰지면 그제서야 실행하라 라는 의미의 구문 이게 가장 중요한 점이다!!
	BaseCollision->OnComponentEndOverlap.AddDynamic(this, &ABaseItem::OnItemEndOverlap);
}

void ABaseItem::OnItemOverlap(UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult)
{
	AQuest5Character* Player = Cast<AQuest5Character>(OtherActor);
	if (Player == nullptr) return;
	
	ActivateItem(Player);
	
}

void ABaseItem::OnItemEndOverlap(UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex)
{
	
}

void ABaseItem::ActivateItem(AActor* Activator)
{
	if (IsValid(PickupParticle) == true)
	{
		PickupParticleComp = UGameplayStatics::SpawnEmitterAtLocation(
			GetWorld(), 
			PickupParticle,
			GetActorLocation(),
			GetActorRotation(),
			true);
	}

	if (IsValid(PickupSound) == true)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), PickupSound, GetActorLocation(),0.5f);
	}
	
	if (IsValid(PickupParticleComp) == true)
	{
		GetWorld()->GetTimerManager().SetTimer(
			DestroyParticleTimerHandle,
			[this]()
			{
				if (IsValid(this) && IsValid(PickupParticleComp))
				{
					PickupParticleComp->DestroyComponent();
				}
			},
			5.0f,
			false);
	}
}

FName ABaseItem::GetItemType() const
{
	return ItemType;
}

void ABaseItem::DestroyItem()
{
	Destroy();
}
