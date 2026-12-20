#include "AzimiHealthComponent.h"
#include "GameFramework/Actor.h"

UAzimiHealthComponent::UAzimiHealthComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UAzimiHealthComponent::BeginPlay()
{
    Super::BeginPlay();
    Health = MaxHealth;
    if (AActor* Owner = GetOwner())
        Owner->OnTakeAnyDamage.AddDynamic(this, &UAzimiHealthComponent::HandleAnyDamage);
}

void UAzimiHealthComponent::HandleAnyDamage(AActor* DamagedActor, float Damage,
    const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser)
{
    if (bEliminated || Damage <= 0.f) return;
    Health = FMath::Clamp(Health - Damage, 0.f, MaxHealth);
    if (Health <= 0.f)
    {
        bEliminated = true;
        if (DamagedActor) DamagedActor->SetActorEnableCollision(false);
    }
}

void UAzimiHealthComponent::ApplyHealing(float Amount)
{
    if (!bEliminated && Amount > 0.f)
        Health = FMath::Clamp(Health + Amount, 0.f, MaxHealth);
}