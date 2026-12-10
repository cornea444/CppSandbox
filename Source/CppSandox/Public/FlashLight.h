#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FlashLight.generated.h"

class UInputAction;
class UEnhancedInputComponent;
class USpotLightComponent;
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent), Blueprintable, BlueprintType)
class CPPSANDOX_API UFlashLight : public UActorComponent {
  GENERATED_BODY()


public:
  UPROPERTY()
  TObjectPtr<AActor> Owner = nullptr;
  UPROPERTY()
  TObjectPtr<USpotLightComponent> SpotLightComp = nullptr;
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FlashLight")
  TObjectPtr<UInputAction> ToggleFlashLightAction = nullptr;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FlashLight")
  bool bIsEnabled = false;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FlashLight")
  float Charge = 100.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FlashLight")
  float DrainTime = 0.1f;

  // функции
  UFUNCTION(BlueprintCallable, Category = "FlashLight")
  virtual void ToggleFlashLight();

  UFUNCTION(BlueprintCallable, Category = "FlashLight")
  virtual void ChargeFlashLight(float DeltaTime);

  UFUNCTION(BlueprintCallable, Category = "FlashLight")
  virtual void ForceTurnOff();
  UFUNCTION(BlueprintCallable, Category = "FlashLight")
  virtual void SyncLightState();


  // Sets default values for this component's properties
  UFlashLight();

protected:
  // Called when the game starts
  virtual void BeginPlay() override;

public:
  // Called every frame
  virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction *ThisTickFunction) override;
};
