#include "HumanCharacter.h"
#include "TimerManager.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "CharacterComponent/StaminaComponent.h"

AHumanCharacter::AHumanCharacter() {
  // include the StaminaComponent in the constructor
  StaminaComp = CreateDefaultSubobject<UStaminaComponent>(TEXT("StaminaComponent"));


  PrimaryActorTick.bCanEverTick = true;
}


void AHumanCharacter::BeginPlay() {
  Super::BeginPlay();
  
  MovementComp = GetCharacterMovement();

  // Start the health regeneration timer to call HealthRegeneration every 60 seconds
  GetWorldTimerManager().SetTimer(HealthRegenTimerHandle, this, &AHumanCharacter::HealthRegeneration, 60.0f, true);
}

// Called every frame
void AHumanCharacter::Tick(float DeltaTime) {
  Super::Tick(DeltaTime);
  if (StaminaComp) {
    StaminaComp->GetStamina();
  StaminaComp->RegenerateStamina(DeltaTime);

  }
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

// Health regeneration function
void AHumanCharacter::HealthRegeneration() {
  if (bIsAlive) {
    Health += 1.0f;
    Health = FMath::Clamp(Health, 0.0f, MaxHealth);
  }
}

// Sprinting
void AHumanCharacter::StartSpinting(float DeltaTime) {
  if (StaminaComp && StaminaComp->TryConsumeStamina(StaminaComp->SprintCost) == true) {
    MovementComp->MaxWalkSpeed = 450;
    StaminaComp->CurrentStamina = FMath::Clamp(StaminaComp->CurrentStamina, 0.0f, StaminaComp->MaxStamina);
  }
}

// Stop sprinting
void AHumanCharacter::StopSprinting() {
  if (bIsSprinting == true)
    bIsSprinting = false;
}
