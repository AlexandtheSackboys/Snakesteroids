

#include "FoodCollectable.h"
#include "Math/UnrealMathUtility.h"
#include "TimerManager.h"
#include "Components/SphereComponent.h"



// Sets default values
AFoodCollectable::AFoodCollectable()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	CollectableMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	
	CollectableMesh->SetupAttachment(RootComponent);
	CollectableSphere = CreateDefaultSubobject<USphereComponent>(TEXT("Collider"));
	CollectableSphere->SetupAttachment(CollectableMesh);
	CollectableSphere->OnComponentBeginOverlap.AddDynamic(this, &AFoodCollectable::OnCollisionEnter);// set up a notification for when this component overlaps something


}

// to be done so that destroy function can be called in SetTimer
void AFoodCollectable::DestroyFood() 
{
	Destroy();

}

void AFoodCollectable::OnCollisionEnter(class UPrimitiveComponent* OverlappedComp, class AActor* OtherActor, class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor->ActorHasTag(FName("Bullet")) && (OtherActor != this) && OtherComp)
	{ 

			// will destroy after 0.2 seconds to alow the score to increment
			SetActorEnableCollision(false);
			CollectableMesh->SetVisibility(false);

			FTimerHandle DestroyObjectHandler;

			GetWorldTimerManager().SetTimer(DestroyObjectHandler, this, &AFoodCollectable::DestroyFood, 0.2f, true, 0);
			
		


		/*location change version*/
		// selects a random position in the level the food will transport based on what values are selected as ranges
		//float RandLocationX = FMath::RandRange(MinLocationX, MaxLocationX);
		//float RandLocationY = FMath::RandRange(MinLocationY, MaxLocationY);
		//FVector FoodLocation(RandLocationX, RandLocationY, 80.0f);
		//CollectableMesh->SetWorldLocation(FoodLocation);
	
	}

}


