#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AzimiSafeZone.generated.h"

UCLASS()
class AZIMIBATTLE_API AAzimiSafeZone : public AActor
{
    GENERATED_BODY()
public:
    AAzimiSafeZone();
    virtual void Tick(float DeltaSeconds) override;
    UFUNCTION(BlueprintCallable, Category="AZIMI|Zone")
    void BeginShrink(float NewRadius, float Duration);
    UFUNCTION(BlueprintPure, Category="AZIMI|Zone")
    float GetCurrentRadius() const { return CurrentRadius; }
protected:
    virtual void BeginPlay() override;
private:
    UPROPERTY(EditAnywhere, Category="AZIMI|Zone")
    float InitialRadius = 12000.f;
    UPROPERTY(EditAnywhere, Category="AZIMI|Zone")
    float DamagePerSecond = 5.f;
    float CurrentRadius = 12000.f;
    float TargetRadius = 3000.f;
    float ShrinkDuration = 300.f;
    float Elapsed = 0.f;
};