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
  if (CurrentStaminaSC >= StaminaAmount) {
    CurrentStaminaSC -= StaminaAmount;
    return true;
  }
  return false;
}
// Regenerate stamina over time
void UStaminaComponent::RegenerateStamina(float DeltaTime) {
  if (CurrentStaminaSC < MaxStamina) {
    CurrentStaminaSC += StaminaRegenRate * DeltaTime;
    CurrentStaminaSC = FMath::Clamp(CurrentStaminaSC, 0.0f, MaxStamina);
  }
}

