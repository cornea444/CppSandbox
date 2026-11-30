#include "HumanCharacter.h"
#include "TimerManager.h"

AHumanCharacter::AHumanCharacter() {

  PrimaryActorTick.bCanEverTick = true;
}


void AHumanCharacter::BeginPlay() {
  Super::BeginPlay();

  // Запускаем таймер для регенерации здоровья каждые 60 секунд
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

// Функция получения урона персонажем. Если здоровье меньше или равно нулю, то персонаж считается мертвым.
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
  if (bISSprinting == true) {
    Stamina -= StaminaAmount * DeltaTime;
  }
  Stamina = FMath::Clamp(Stamina, 0.0f, MaxStamina);
}

void AHumanCharacter::HealthRegeneration() {
  if (!bIsAlive) {
    return;
  }
  Health += 1.0f;
  Health = FMath::Clamp(Health, 0.0f, MaxHealth);

  if (Health <= 0) {
    bIsAlive = false;
  }
}

void AHumanCharacter::StaminaRegeneration(float DeltaTime) {
  if (!bIsAlive) {
    return;
  }
  if (bISSprinting == false) {
    Stamina += 1.0f * DeltaTime;
  }
  Stamina = FMath::Clamp(Stamina, 0.0f, MaxStamina);
}