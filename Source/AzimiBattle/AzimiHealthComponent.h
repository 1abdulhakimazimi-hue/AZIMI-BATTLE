#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AzimiHealthComponent.generated.h"

UCLASS(ClassGroup=(AZIMI), meta=(BlueprintSpawnableComponent))
class AZIMIBATTLE_API UAzimiHealthComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UAzimiHealthComponent();
    UFUNCTION(BlueprintCallable, Category="AZIMI|Health")
    void ApplyHealing(float Amount);
    UFUNCTION(BlueprintCallable, Category="AZIMI|Health")
    float GetHealth() const { return Health; }
    UFUNCTION(BlueprintCallable, Category="AZIMI|Health")
    bool IsEliminated() const { return bEliminated; }
protected:
    virtual void BeginPlay() override;
    UFUNCTION()
    void HandleAnyDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType,
        AController* InstigatedBy, AActor* DamageCauser);
private:
    UPROPERTY(EditDefaultsOnly, Category="AZIMI|Health", meta=(ClampMin="1.0"))
    float MaxHealth = 100.f;
    UPROPERTY(VisibleAnywhere, Category="AZIMI|Health")
    float Health = 100.f;
    bool bEliminated = false;
};