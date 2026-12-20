#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AzimiBattleCharacter.generated.h"

class UAzimiHealthComponent;

UCLASS()
class AZIMIBATTLE_API AAzimiBattleCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    AAzimiBattleCharacter();

    UFUNCTION(BlueprintPure, Category="AZIMI|Health")
    UAzimiHealthComponent* GetHealthComponent() const { return HealthComponent; }

protected:
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void StartSprint();
    void StopSprint();
    void StartCrouch();
    void StopCrouch();

private:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="AZIMI|Health", meta=(AllowPrivateAccess="true"))
    TObjectPtr<UAzimiHealthComponent> HealthComponent;

    UPROPERTY(EditDefaultsOnly, Category="AZIMI|Movement")
    float NormalWalkSpeed = 480.f;

    UPROPERTY(EditDefaultsOnly, Category="AZIMI|Movement")
    float SprintSpeed = 720.f;
};
