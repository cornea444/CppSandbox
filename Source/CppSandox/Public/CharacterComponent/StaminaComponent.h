#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StaminaComponent.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent)) class CPPSANDOX_API UStaminaComponent : public UActorComponent {
  GENERATED_BODY()

public:
  UStaminaComponent();

public:
  virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction *ThisTickFunction) override;


protected:
  virtual void BeginPlay() override;

public:
  // Base Character stats variables
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
  float MaxStamina = 100.0f;
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
  float CurrentStamina = 100.0f;
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
  float StaminaRegenRate = 5.0f;

  // functions
  UFUNCTION(BlueprintCallable, Category = "Character")
  virtual void TryConumeStamina(float StaminaAmount, float DeltaTime);
  UFUNCTION(BlueprintCallable, Category = "Character")
  virtual void RegenerateStamina(float DeltaTime);
};
