#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StaminaComponent.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent)) class CPPSANDOX_API UStaminaComponent : public UActorComponent {
  GENERATED_BODY()

public:
  UStaminaComponent();

protected:
  virtual void BeginPlay() override;

public:
  // Геттер, чтобы персонаж или UI могли узнать текущее ХП
  UFUNCTION(BlueprintPure, Category = "Health")
  float GetStamina() const {
    return CurrentStaminaSC;
  }
  // Base Character stats variables
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
  float MaxStamina = 100.0f;
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
  float CurrentStaminaSC = 100.0f;
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
  float StaminaRegenRate = 5.0f;
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
  float SprintCost = 5.0f;

  // functions
public:
  UFUNCTION(BlueprintCallable, Category = "Character")
  bool TryConsumeStamina(float StaminaAmount);
  UFUNCTION(BlueprintCallable, Category = "Character")
  void RegenerateStamina(float DeltaTime);
};
