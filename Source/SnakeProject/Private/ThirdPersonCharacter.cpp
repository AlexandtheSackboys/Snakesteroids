

#include "ThirdPersonCharacter.h"
#include "ProjectileBase.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
AThirdPersonCharacter::AThirdPersonCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;


	//SpawnerActor = CreateDefaultSubobject<AProjectileSpawner>("BulletSpawner");

	SpringArm = CreateDefaultSubobject<USpringArmComponent>("Spring Arm");
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->bUsePawnControlRotation = true;

	Camera = CreateDefaultSubobject<UCameraComponent>("Third Person Camera");
	Camera -> SetupAttachment(SpringArm);


	 // have the rotation of the players movement
	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;

	GetCapsuleComponent()->OnComponentBeginOverlap.AddDynamic(this, &AThirdPersonCharacter::OnBeginOverlap);



}

void AThirdPersonCharacter::Look(const FInputActionValue& Value)
{
	const FVector2D LookAxisValue = Value.Get<FVector2D>();
	const FVector TurnMovement = GetActorForwardVector();

	if (IsValid(Controller))
	{
		AddControllerYawInput(LookAxisValue.X);

		//unnecessary due to no affect on aiming
		//AddControllerPitchInput(LookAxisValue.Y);

	}
}


void AThirdPersonCharacter::Move()
{
	if(IsValid(Controller))
	{
		const FRotator Rotation = Controller -> GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		// Add forward movement to the Player automatically (due to being calle in "Tick" function)
		const FVector Forward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		AddMovementInput(Forward, MovementValue.Y);
	}
	
}

// Called when the game starts or when spawned
void AThirdPersonCharacter::BeginPlay()
{
	Super::BeginPlay();

	ScoreLifeIncrement = AddLifeScore;

	RespawnLocation = GetActorLocation();

	// Add input mapping context
	if (APlayerController* playerController = Cast<APlayerController>(Controller))
	{
		// get local player subsystem
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(playerController->GetLocalPlayer()))
		{

			Subsystem->AddMappingContext(InputMapping, 0);
		}
	}
	
}

// Called every frame
void AThirdPersonCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	Move();


}

// determines when the player gets another life 
void AThirdPersonCharacter::LifeHandler() 
{
	// mechanic can be turned on and off if needed
	if (canGainLives == true)
	{

		if (Score == AddLifeScore)
		{
			AddLifeScore += ScoreLifeIncrement;
			CharacterLives++;
			return;
		}
		return;
	}

	//Score++;
}

void AThirdPersonCharacter::PlayerDies() 
{
	// Ensures that the player dies when the Characters lives run out
	if (CharacterLives <= 0)
	{
		Destroy();
		// for testing: GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("DEAD"));
		return;
	}
}
void AThirdPersonCharacter::OnBeginOverlap(class UPrimitiveComponent* OverlappedComp, class AActor* OtherActor, class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) 
{
	if (OtherActor->ActorHasTag(FName("Collect")) && (OtherActor != this) && OtherComp)
	{
		LifeHandler();
	}

	if (OtherActor->ActorHasTag(FName("Hazard")) && (OtherActor != this) && OtherComp)
	{

		PlayerDies();

		// this selection determines if the player is invincible
		if (IsPlayerInvincible) 
		{
			return;
		}
		this->SetActorLocation(RespawnLocation);
		CharacterLives--;

		EnableInvincibility();
		//SetActorEnableCollision(false);

		//FTimerHandle InvincibilityTimeHandle;

		//GetWorldTimerManager().SetTimer(InvincibilityTimeHandle, this, &AThirdPersonCharacter::EnableCollision, 7.5f, false, 0);

	}

}

void AThirdPersonCharacter::EnableInvincibility()
{
	if (!IsPlayerInvincible)
	{
		IsPlayerInvincible = true;


		//GEngine->AddOnScreenDebugMessage(-1, 7.5f, FColor::Blue, TEXT("Cannot Hurt"));
		//SetActorEnableCollision(IsPlayerInvincible);

		// begin the timer to disable invincibility
		GetWorldTimerManager().SetTimer(InvincibilityTimeHandle, this,&AThirdPersonCharacter::DisableInvincibility, InvincibilityDuration, false);
	}



}

void  AThirdPersonCharacter::DisableInvincibility()
{
	IsPlayerInvincible = false;
	//SetActorEnableCollision(!IsPlayerInvincible);
}

FVector AThirdPersonCharacter::GetCameraTargetLocation()
{
	// The target position to return
	FVector TargetPosition;

	UWorld* const World = GetWorld();

	if (World != nullptr)
	{
		// The result of the line trace
		FHitResult Hit;
		// Simulate a line trace from the character along the vector they're looking down
		const FVector TraceStart = Camera->GetComponentLocation();
		// Set the line trace to be far enough to collide with any object in the world the character may be looking at
		const FVector TraceEnd = TraceStart + Camera->GetForwardVector() * 10000.0;
		World->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd, ECollisionChannel::ECC_Visibility);

		// Set the target position to the impact point of the hit or the end of the trace depending on whether it hit an object
		TargetPosition = Hit.bBlockingHit ? Hit.ImpactPoint : Hit.TraceEnd;

	}
	return TargetPosition;
}

void AThirdPersonCharacter::BulletSpawn()
{

	if (IsValid(Controller))
	{
		GetWorld()->SpawnActor<AProjectileBase>(ProjectileActor, GetActorLocation(), GetActorRotation());

	}
}





// Called to bind functionality to input
void AThirdPersonCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// Check the UInputComponent passed to this function and cast it to an UEnhancedInputComponent
	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent)) 
	{
		//// Bind Movement Actions
		//EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AAdventureCharacter::Move);

		// Bind Look Actions
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AThirdPersonCharacter::Look);

		EnhancedInputComponent->BindAction(ShootAction, ETriggerEvent::Started, this, &AThirdPersonCharacter::BulletSpawn);


		
	}
	



}




