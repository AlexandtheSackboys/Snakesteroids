
#include "HazardSpawner.h"
#include "TimerManager.h"

// Sets default values
AHazardSpawner::AHazardSpawner()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AHazardSpawner::BeginPlay()
{
	Super::BeginPlay();

	GetWorldTimerManager().SetTimer(SpawnTimeHandle, this, &AHazardSpawner::HazardSpawn, SpawnInterval, true, FirstDelay);
}


void AHazardSpawner::HazardSpawn()
{
	GetWorld()->SpawnActor<AHazardBase>(HazardActor, GetActorLocation(), GetActorRotation());

}