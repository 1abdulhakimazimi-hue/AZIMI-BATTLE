#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AzimiWeapon.generated.h"

UCLASS()
class AZIMIBATTLE_API AAzimiWeapon : public AActor
{
    GENERATED_BODY()
public:
    AAzimiWeapon();
    UFUNCTION(BlueprintCallable, Category="AZIMI|Weapon")
    bool Fire(AController* Shooter);
    UFUNCTION(BlueprintCallable, Category="AZIMI|Weapon")
    void Reload();
    UFUNCTION(BlueprintPure, Category="AZIMI|Weapon")
    int32 GetAmmo() const { return AmmoInMagazine; }
private:
    UPROPERTY(EditDefaultsOnly, Category="AZIMI|Weapon")
    float Damage = 24.f;
    UPROPERTY(EditDefaultsOnly, Category="AZIMI|Weapon")
    float Range = 12000.f;
    UPROPERTY(EditDefaultsOnly, Category="AZIMI|Weapon")
    int32 MagazineSize = 30;
    UPROPERTY(VisibleAnywhere, Category="AZIMI|Weapon")
    int32 AmmoInMagazine = 30;
};