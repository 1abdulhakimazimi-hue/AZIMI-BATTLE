#include "AzimiBattleCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/InputComponent.h"

AAzimiBattleCharacter::AAzimiBattleCharacter()
{
    PrimaryActorTick.bCanEverTick = false;
    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
    GetCharacterMovement()->MaxWalkSpeed = 480.f;
    USpringArmComponent* Arm = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraArm"));
    Arm->SetupAttachment(RootComponent);
    Arm->TargetArmLength = 320.f;
    Arm->bUsePawnControlRotation = true;
    UCameraComponent* Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    Camera->SetupAttachment(Arm, USpringArmComponent::SocketName);
    Camera->bUsePawnControlRotation = false;
}

void AAzimiBattleCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis("MoveForward", this, &AAzimiBattleCharacter::MoveForward);
    PlayerInputComponent->BindAxis("MoveRight", this, &AAzimiBattleCharacter::MoveRight);
    PlayerInputComponent->BindAxis("Turn", this, &AAzimiBattleCharacter::Turn);
    PlayerInputComponent->BindAxis("LookUp", this, &AAzimiBattleCharacter::LookUp);
}
void AAzimiBattleCharacter::MoveForward(float Value)
{
    if (Controller && Value != 0.f) AddMovementInput(FRotationMatrix(FRotator(0.f, Controller->GetControlRotation().Yaw, 0.f)).GetUnitAxis(EAxis::X), Value);
}
void AAzimiBattleCharacter::MoveRight(float Value)
{
    if (Controller && Value != 0.f) AddMovementInput(FRotationMatrix(FRotator(0.f, Controller->GetControlRotation().Yaw, 0.f)).GetUnitAxis(EAxis::Y), Value);
}
void AAzimiBattleCharacter::Turn(float Value) { AddControllerYawInput(Value); }
void AAzimiBattleCharacter::LookUp(float Value) { AddControllerPitchInput(Value); }
