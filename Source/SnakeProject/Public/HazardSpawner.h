

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HazardBase.h"
#include "HazardSpawner.generated.h"

UCLASS()
class SNAKEPROJECT_API AHazardSpawner : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AHazardSpawner();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	


	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<class AHazardBase> HazardActor;

	UFUNCTION(BlueprintCallable)
	void HazardSpawn();


	FTimerHandle SpawnTimeHandle;

	// time values
	UPROPERTY(EditAnywhere, Category = "Timer stats")
	float FirstDelay = 5;

	UPROPERTY(EditAnywhere, Category = "Timer stats")
	float SpawnInterval = 10;

};
