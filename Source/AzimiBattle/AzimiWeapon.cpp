#include "AzimiWeapon.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

AAzimiWeapon::AAzimiWeapon()
{
    PrimaryActorTick.bCanEverTick = false;
    AmmoInMagazine = MagazineSize;
    SetReplicates(true);
}

bool AAzimiWeapon::Fire(AController* Shooter)
{
    if (!Shooter || AmmoInMagazine <= 0 || !GetWorld()) return false;
    APawn* Pawn = Shooter->GetPawn();
    if (!Pawn) return false;

    FVector Start;
    FRotator ViewRotation;
    Shooter->GetPlayerViewPoint(Start, ViewRotation);
    const FVector End = Start + ViewRotation.Vector() * Range;

    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(AzimiWeaponTrace), true, this);
    Params.AddIgnoredActor(Pawn);
    --AmmoInMagazine;

    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
    {
        if (AActor* Target = Hit.GetActor())
            UGameplayStatics::ApplyPointDamage(Target, Damage, ViewRotation.Vector(), Hit,
                Shooter, this, UDamageType::StaticClass());
    }
    return true;
}

void AAzimiWeapon::Reload()
{
    AmmoInMagazine = MagazineSize;
}
