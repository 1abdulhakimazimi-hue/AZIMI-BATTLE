#include "AzimiSafeZone.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"
#include "Engine/World.h"

AAzimiSafeZone::AAzimiSafeZone()
{
    PrimaryActorTick.bCanEverTick = true;
    SetReplicates(true);
}

void AAzimiSafeZone::BeginPlay()
{
    Super::BeginPlay();
    CurrentRadius = InitialRadius;
}

void AAzimiSafeZone::BeginShrink(float NewRadius, float Duration)
{
    TargetRadius = FMath::Clamp(NewRadius, 100.f, InitialRadius);
    ShrinkDuration = FMath::Max(Duration, 1.f);
    Elapsed = 0.f;
}

void AAzimiSafeZone::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (Elapsed < ShrinkDuration)
    {
        Elapsed += DeltaSeconds;
        CurrentRadius = FMath::Lerp(InitialRadius, TargetRadius,
            FMath::Clamp(Elapsed / ShrinkDuration, 0.f, 1.f));
    }

    TArray<AActor*> Characters;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), ACharacter::StaticClass(), Characters);
    const FVector Center = GetActorLocation();
    for (AActor* Actor : Characters)
    {
        if (!Actor) continue;
        FVector Flat = Actor->GetActorLocation() - Center;
        Flat.Z = 0.f;
        if (Flat.SizeSquared() > FMath::Square(CurrentRadius))
            UGameplayStatics::ApplyDamage(Actor, DamagePerSecond * DeltaSeconds,
                nullptr, this, UDamageType::StaticClass());
    }
}