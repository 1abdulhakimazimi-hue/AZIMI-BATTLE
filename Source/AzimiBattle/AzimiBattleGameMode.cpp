#include "AzimiBattleGameMode.h"
#include "AzimiBattleCharacter.h"

AAzimiBattleGameMode::AAzimiBattleGameMode()
{
    DefaultPawnClass = AAzimiBattleCharacter::StaticClass();
}
