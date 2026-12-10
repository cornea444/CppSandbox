#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "HumanCharacter.generated.h" // always include this last

class UStaminaComponent;
class UCharacterMovementComponent;

UCLASS() class CPPSANDOX_API AHumanCharacter : public ACharacter {
  GENERATED_BODY()

public:
  AHumanCharacter();

public:
  virtual void Tick(float DeltaTime) override;

  virtual void SetupPlayerInputComponent(class UInputComponent *PlayerInputComponent) override;

protected:
  virtual void BeginPlay() override;


  // Base Character functions
  UFUNCTION(BlueprintCallable, Category = "Character")
  void ApplyDamage(float DamageAmount);
  UFUNCTION(BlueprintCallable, Category = "Health")
  void HealthRegeneration();
  UFUNCTION(BlueprintCallable, Category = "Sprinting")
  void StartSprinting();
  UFUNCTION(BlueprintCallable, Category = "Sprinting")
  void ContinueSprinting(float DeltaTime);
  UFUNCTION(BlueprintCallable, Category = "Sprinting")
  void StopSprinting();


  FTimerHandle HealthRegenTimerHandle;

  // Get Stamina Component
  UPROPERTY()
  UStaminaComponent *StaminaComp;
  UPROPERTY()
  UCharacterMovementComponent *MovementComp;

  // Base Character stats
  UPROPERTY(EditAnywhere, Category = "Health")
  float MaxHealth = 100.0f;
  UPROPERTY(EditAnywhere, Category = "Health")
  float Health = 100.0f;
  UPROPERTY(EditAnywhere, Category = "Health")
  float HealthRegenRate = 1.0f;
  UPROPERTY(EditAnywhere, Category = "Health")
  float HealthRegenInterval = 60.0f; // seconds


  UPROPERTY(EditAnywhere, Category = "Character")
  float WalkSpeed = 300.0f;
  UPROPERTY(EditAnywhere, Category = "Character")
  float SprintSpeed = 500.0f;

  UPROPERTY(EditAnywhere, Category = "Character")
  float NewWalkSpeed;

  UPROPERTY(EditAnywhere, Category = "Character")
  bool bIsAlive = true;
  UPROPERTY(EditAnywhere, Category = "Character")
  bool bIsSprinting = false;
};
