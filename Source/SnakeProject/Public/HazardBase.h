

#pragma once

#include "CoreMinimal.h"
#include "FoodCollectable.h"
#include "GameFramework/Actor.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "HazardBase.generated.h"

class USphereComponent;
class UProjectileMovementComponent;
class UStaticMeshComponent;
UCLASS()
class SNAKEPROJECT_API AHazardBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AHazardBase();


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Actors To Spawn")
	TSubclassOf<class AFoodCollectable> FoodActor;
	// Sphere collision component 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hazard | Components")
	USphereComponent* CollisionSphere;

	// Projectile movement component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hazard | Components")
	UProjectileMovementComponent* HazardMovement;

	// Mesh of the projectile in the world 
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Hazard | Mesh")
	UStaticMeshComponent* HazardMesh;


protected:

	// idicates overlap with hazard
	UFUNCTION()
	void OnCollisionEnter(class UPrimitiveComponent* OverlappedComp, class AActor* OtherActor, class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);


	

};
