#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "HumanCharacter.generated.h" // always include this last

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
  UFUNCTION(BlueprintCallable, Category = "Character")
  void UseStamina(float StaminaAmount, float DeltaTime);
  UFUNCTION(BlueprintCallable, Category = "Character")
  void HealthRegeneration();
  UFUNCTION(BlueprintCallable, Category = "Character")
  void StaminaRegeneration(float DeltaTime);
  UFUNCTION(BlueprintCallable, Category = "Character")
  void StartSprinting();
  UFUNCTION(BlueprintCallable, Category = "Character")
  void StopSprinting();


  FTimerHandle HealthRegenTimerHandle;

  // Base Character stats
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
  float MaxHealth = 100.0f;
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
  float Health = 100.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
  float MaxStamina = 100.0f;
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
  float Stamina = 100.0f;
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")

  float JumpStaminaCost = 15.0f;
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
  float SprintingStaminaCost = 1.0f;
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")

  float NewSpeed;
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
  bool bIsAlive = true;
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
  bool bIsSprinting = false;
};
