#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AzimiBattleCharacter.generated.h"

UCLASS()
class AZIMIBATTLE_API AAzimiBattleCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    AAzimiBattleCharacter();
protected:
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
};
