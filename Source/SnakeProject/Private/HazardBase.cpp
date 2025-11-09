

#include "Components/SphereComponent.h"
#include "GameplayTagContainer.h"
#include "HazardBase.h"

// Sets default values
AHazardBase::AHazardBase()
{

	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	HazardMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Asteroid Mesh"));	
	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("Asteroid Collider"));
	HazardMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("HazardMovement"));
		
	RootComponent = HazardMesh;
	CollisionSphere->SetupAttachment(RootComponent);


	HazardMovement->ProjectileGravityScale = 0.0f;


	HazardMovement->InitialSpeed = 1000;
	HazardMovement->MaxSpeed = 1000;
	HazardMovement->bRotationFollowsVelocity = true;
	HazardMovement->bShouldBounce = true;

	// Set up a notification for when this component hits something blocking
	CollisionSphere->OnComponentBeginOverlap.AddDynamic(this, &AHazardBase::OnCollisionEnter);
}



void AHazardBase::OnCollisionEnter(class UPrimitiveComponent* OverlappedComp, class AActor* OtherActor, class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// Only destroys Asteroid when collided with object that has the "Bullet" tag
	if (((OtherActor && OtherActor->ActorHasTag(FName("Bullet")))&& (OtherActor != this) && OtherComp))
	{
		Destroy();
		GetWorld()->SpawnActor<AFoodCollectable>(FoodActor, GetActorLocation(), GetActorRotation());
	}

}

