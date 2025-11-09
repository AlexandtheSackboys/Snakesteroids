

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "ProjectileBase.generated.h"

class UProjectileMovementComponent;
class USphereComponent;

UCLASS(BlueprintType, Blueprintable)
class SNAKEPROJECT_API AProjectileBase : public AActor
{
	GENERATED_BODY()


public:	
	// Sets default values for this actor's properties
	AProjectileBase();




protected:


	UFUNCTION()
	// handles collision for when the projectile has collided with any actor
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

public:	



	// Sphere collision component 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile | Components")
	TObjectPtr<USphereComponent> CollisionSphere;

	// Projectile movement component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile | Components")
	TObjectPtr < UProjectileMovementComponent> ProjectileMovement;

	// Mesh of the projectile in the world 
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Projectile | Mesh")
	TObjectPtr <UStaticMeshComponent> ProjectileMesh;


	// The amount of force this projectile imparts on objects it collides with
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Projectile | Physics")
	float PhysicsForce = 100.0f;

	UPROPERTY(EditAnywhere)
	float ProjectileLifespan = 5;

	


	
};


