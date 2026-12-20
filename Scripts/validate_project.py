import json
from pathlib import Path

root = Path(__file__).resolve().parents[1]
required = [
    "AZIMI-BATTLE.uproject",
    "Config/azimi_game_defaults.json",
    "Source/AzimiBattle/AzimiBattle.cpp",
    "Source/AzimiBattle/AzimiBattleCharacter.h",
    "Source/AzimiBattle/AzimiBattleCharacter.cpp",
    "Source/AzimiBattle/AzimiBattleGameMode.h",
    "Source/AzimiBattle/AzimiBattleGameMode.cpp",
    "Source/AzimiBattle/AzimiHealthComponent.h",
    "Source/AzimiBattle/AzimiHealthComponent.cpp",
    "Source/AzimiBattle/AzimiWeapon.h",
    "Source/AzimiBattle/AzimiWeapon.cpp",
    "Source/AzimiBattle/AzimiSafeZone.h",
    "Source/AzimiBattle/AzimiSafeZone.cpp",
]
missing = [p for p in required if not (root / p).is_file()]
if missing:
    raise SystemExit("Missing project files: " + ", ".join(missing))

project = json.loads((root / "AZIMI-BATTLE.uproject").read_text(encoding="utf-8"))
settings = json.loads((root / "Config/azimi_game_defaults.json").read_text(encoding="utf-8"))
assert project["Modules"][0]["Name"] == "AzimiBattle"
assert settings["target_platform"] == "Android"
assert settings["match_sizes"] == [50, 100]
assert settings["squad_modes"] == [1, 2, 3, 4]
print("AZIMI BATTLE repository structure and JSON configuration: OK")
print("Note: this check does not compile Unreal C++ or build an Android APK.")
