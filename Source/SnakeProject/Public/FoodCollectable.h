

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/SphereComponent.h"
#include "FoodCollectable.generated.h"

class USphereComponent;
class UStaticMeshComponent;
UCLASS()
class SNAKEPROJECT_API AFoodCollectable : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AFoodCollectable();

	UPROPERTY(EditAnywhere, Category = "Collectable")

	UStaticMeshComponent* CollectableMesh;

	UPROPERTY(EditAnywhere, Category = "Collectable")
	USphereComponent* CollectableSphere;

	UFUNCTION()
	void DestroyFood();

	UFUNCTION()
	void OnCollisionEnter(class UPrimitiveComponent* OverlappedComp, class AActor* OtherActor, class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	// Set the ranges for the next food to be spawned

	
	//UPROPERTY(EditAnywhere, Category = "Location Ranges")
	//float MinLocationX = -1650;

	//UPROPERTY(EditAnywhere, Category = "Location Ranges")
	//float MaxLocationX = 1650;

	//UPROPERTY(EditAnywhere, Category = "Location Ranges")
	//float MinLocationY = -1620;

	//UPROPERTY(EditAnywhere, Category = "Location Ranges")
	//float MaxLocationY = 1800;


};
