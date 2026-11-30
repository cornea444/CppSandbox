#include "FlashLight.h"
#include "Components/SpotLightComponent.h"
#include "EnhancedInputComponent.h"
#include "InputAction.h"

UFlashLight::UFlashLight() {
  PrimaryComponentTick.bCanEverTick = true;
}

void UFlashLight::BeginPlay() {
  Super::BeginPlay();

  // получение владельца компонента
  if (Owner = GetOwner()) {
    if (UEnhancedInputComponent *InputComponent = Cast<UEnhancedInputComponent>(Owner->FindComponentByClass<UEnhancedInputComponent>())) {
      InputComponent->BindAction(ToggleFlashLightAction, ETriggerEvent::Triggered, this, &UFlashLight::ToggleFlashLight);
    }
  }

  // получение компонента фонарика из владельца
  SpotLightComp = GetOwner()->FindComponentByClass<USpotLightComponent>(); // получение фонарика из компонентов владельца
  if (!SpotLightComp)
    return;

  // Синхронизация фонарика при старке
  if (SpotLightComp) {
    SpotLightComp->SetVisibility(bIsEnabled);
  }
}

// синхронизация состояния фонарика с его видимостью
void UFlashLight::SyncLightState() {
  if (!SpotLightComp)
    return;
  SpotLightComp->SetVisibility(bIsEnabled);
}

// зарядка фонарика
void UFlashLight::ChargeFlashLight(float DeltaTime) {

  if (!bIsEnabled)
    return;

  Charge -= DrainTime * DeltaTime; // Уменьшение заряда на X единиц в секунду

  Charge = FMath::Clamp(Charge, 0.0f, 100.0f); // Ограничение заряда между 0 и 100

  if (Charge <= 0.0f) {
    ForceTurnOff();
    return;
  }
}

// принудительное выключение фонарика при 0 заряда
void UFlashLight::ForceTurnOff() {
  bIsEnabled = false;
  SyncLightState();
}

// переключение состояния фонарика
void UFlashLight::ToggleFlashLight() {
  if (!bIsEnabled && Charge <= 0.0f) {
    return;
  }

  bIsEnabled = !bIsEnabled;

  if (SpotLightComp) {
    SpotLightComp->SetVisibility(bIsEnabled);
  }
}

// Called every frame
void UFlashLight::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction *ThisTickFunction) {
  Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
  ChargeFlashLight(DeltaTime);
}