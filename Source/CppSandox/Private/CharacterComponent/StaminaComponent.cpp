#include "CharacterComponent/StaminaComponent.h"

// Sets default values for this component's properties
UStaminaComponent::UStaminaComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}

// Called when the game starts
void UStaminaComponent::BeginPlay()
{
	Super::BeginPlay();	
}
// Check enough stamina and consume it if possible
bool UStaminaComponent::TryConsumeStamina(float StaminaAmount) {
  if (StaminaAmount <= 0.0f) {
    return false; // Invalid stamina amount
  }
  if (CurrentStamina >= StaminaAmount) {
    CurrentStamina -= StaminaAmount;
    return true;
  }
  return false;
}
// Regenerate stamina over time
void UStaminaComponent::RegenerateStamina(float DeltaTime) {
  if (CurrentStamina < MaxStamina) {
    CurrentStamina += StaminaRegenRate * DeltaTime;
    CurrentStamina = FMath::Clamp(CurrentStamina, 0.0f, MaxStamina);
  }
}

