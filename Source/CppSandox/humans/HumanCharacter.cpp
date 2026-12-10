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
  GetWorldTimerManager().SetTimer(HealthRegenTimerHandle, this, &AHumanCharacter::HealthRegeneration, HealthRegenInterval, true);
}

// Called every frame
void AHumanCharacter::Tick(float DeltaTime) {
  Super::Tick(DeltaTime);
  if (StaminaComp && !bIsSprinting) {
    StaminaComp->RegenerateStamina(DeltaTime);
  }
  if (bIsSprinting) {
    ContinueSprinting(DeltaTime);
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
    Health += HealthRegenRate;
    Health = FMath::Clamp(Health, 0.0f, MaxHealth);
  }
}

// Sprinting
void AHumanCharacter::StartSprinting() {
  if (!StaminaComp || StaminaComp->GetStamina() <= 0.0f)
    return;

  bIsSprinting = true;
  MovementComp->MaxWalkSpeed = SprintSpeed;
}
void AHumanCharacter::ContinueSprinting(float DeltaTime) {
  if (!StaminaComp || !bIsSprinting)
    return;
  if (StaminaComp->GetStamina() > 0.0f) {
    StaminaComp->TryConsumeStamina(StaminaComp->SprintCost * DeltaTime);
  } else {
    StopSprinting();
  }
}
// Stop sprinting
void AHumanCharacter::StopSprinting() {
  bIsSprinting = false;
  MovementComp->MaxWalkSpeed = WalkSpeed;
}
