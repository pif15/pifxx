# pifxx — Project Rules for Claude

## What this project is
UE5 tactical shooter. Realistic CQB. Starting with a shoot house test level.
Solo dev. C++ primary, Blueprints only for rapid prototyping.

## Git rules — ALWAYS follow these
- After every new file created: `git add <file> && git commit -m "feat: <description>"`
- After every bug fix: `git commit -m "fix: <description>"`
- After every refactor: `git commit -m "refactor: <description>"`
- NEVER let more than one logical change sit uncommitted
- NEVER commit Binaries/, Intermediate/, Saved/, or .sln files

## Folder structure
```
Source/pifxx/
├── Core/         ← GameMode, PlayerController, GameState
├── Weapons/      ← AWeaponBase and all weapon classes
├── Characters/   ← APlayerCharacter, AEnemyBase
└── Components/   ← reusable components (HealthComponent, etc.)

Content/
├── Core/
├── Weapons/
├── Characters/
├── Environment/
├── UI/
└── FX/
```

## C++ conventions
- One class per file, always
- Every .h file gets a one-line comment at the top describing the class
- Class names: prefix A for Actors, U for UObjects, F for structs
- Use Gameplay Ability System (GAS) for health, damage, abilities
- Use Enhanced Input for all player input
- No magic numbers — use UPROPERTY() exposed variables

## Plugins enabled
- Enhanced Input
- Gameplay Ability System
- Modular Game Features
- Motion Warping

## Do not
- Write monolithic classes — split into components
- Skip UPROPERTY() macros on anything that needs GC protection
- Hardcode values that should be data-driven
- Leave TODO comments without a git issue reference
