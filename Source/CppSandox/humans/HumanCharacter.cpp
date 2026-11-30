#include "HumanCharacter.h"
#include "TimerManager.h"

AHumanCharacter::AHumanCharacter() {

  PrimaryActorTick.bCanEverTick = true;
}


void AHumanCharacter::BeginPlay() {
  Super::BeginPlay();

  // Start the health regeneration timer to call HealthRegeneration every 60 seconds 
  GetWorldTimerManager().SetTimer(HealthRegenTimerHandle, this, &AHumanCharacter::HealthRegeneration, 60.0f, true);
}

// Called every frame
void AHumanCharacter::Tick(float DeltaTime) {
  Super::Tick(DeltaTime);
  StaminaRegeneration(DeltaTime);
}

// Called to bind functionality to input
void AHumanCharacter::SetupPlayerInputComponent(UInputComponent *PlayerInputComponent) {
  Super::SetupPlayerInputComponent(PlayerInputComponent);
}

// Take damage function
void AHumanCharacter::ApplyDamage(float DamageAmount) {
  if (!bIsAlive) {
    return;
  }
  Health -= DamageAmount;
  Health = FMath::Clamp(Health, 0.0f, MaxHealth);
  if (Health <= 0.0f) {
    bIsAlive = false;
  }
}

void AHumanCharacter::UseStamina(float StaminaAmount, float DeltaTime) {
  if (!bIsAlive) {
    return;
  }
  if (bIsSprinting == true) {
    Stamina -= StaminaAmount * DeltaTime;
  }
  Stamina = FMath::Clamp(Stamina, 0.0f, MaxStamina);
}

//Health regeneration function
void AHumanCharacter::HealthRegeneration() {
  if (!bIsAlive) {
    return;
  }
  Health += 1.0f;
  Health = FMath::Clamp(Health, 0.0f, MaxHealth);
}

// Stamina regeneration function
void AHumanCharacter::StaminaRegeneration(float DeltaTime) {
  if (!bIsAlive) {
    return;
  }
  if (bIsSprinting == false) {
    Stamina += 1.0f * DeltaTime;
  }
  Stamina = FMath::Clamp(Stamina, 0.0f, MaxStamina);
}