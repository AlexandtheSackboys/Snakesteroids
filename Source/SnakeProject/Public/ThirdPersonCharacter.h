

#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Character.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h" 
#include "InputActionValue.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/PlayerStart.h"
#include "ProjectileBase.h"
#include "ThirdPersonCharacter.generated.h"



class UAnimBlueprint;
class UInputMappingContext;
class UInputAction;
class UInputComponent;
class UCameraComponent;
class USpringArmComponent;


UCLASS()
class SNAKEPROJECT_API AThirdPersonCharacter : public ACharacter
{
	GENERATED_BODY()




public:
	// Sets default values for this character's properties
	AThirdPersonCharacter();

	UPROPERTY(VisibleAnywhere, meta = (AllowPrivateAccess = true))

	USpringArmComponent* SpringArm; 

	UPROPERTY(VisibleAnywhere, meta = (AllowPrivateAccess = true))
	UCameraComponent* Camera;

	// Input Map
	UPROPERTY(EditAnywhere, Category = Input)
	UInputMappingContext* InputMapping;
	// Look Input Actions
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input)
	UInputAction* MouseLookAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input)
	UInputAction* ShootAction;

	UFUNCTION()
	void OnBeginOverlap(class UPrimitiveComponent* OverlappedComp, class AActor* OtherActor, class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	UFUNCTION()
	void PlayerDies();



public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;



	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<class AProjectileBase> ProjectileActor;

	UFUNCTION(BlueprintCallable)
	void BulletSpawn();

	UFUNCTION()
	void LifeHandler();


	// Handles Look Input
	UFUNCTION()
	void Look(const FInputActionValue& Value);


	// Returns the location in the world the character is looking at
	UFUNCTION()
	FVector GetCameraTargetLocation();

	UFUNCTION()
	void Move();


	UFUNCTION()
	void EnableInvincibility();

	UFUNCTION()
	void DisableInvincibility();


	// values that can be edited in editor

	UPROPERTY(EditAnywhere, Category = "Character stats")
	FVector2D MovementValue;

	// life related varibles
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Life related")

	int Score;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Life related")

	int CharacterLives = 7;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Life related")

	bool canGainLives = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Life related")
	int AddLifeScore = 5;

	int ScoreLifeIncrement;

	FVector RespawnLocation;
	
	// invincibility variables after losing a life


	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Invincibility stats")
	bool IsPlayerInvincible;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Invincibility stats")
	float InvincibilityDuration = 5.0;


	FTimerHandle InvincibilityTimeHandle;
};
