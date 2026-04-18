# DEEP CALL — Blueprint Implementation Guide

## Project Setup Checklist

### 1. Create UE5 Project
1. Epic Games Launcher → Create Project
2. Template: Blank, C++, PC

### 2. Enable Plugins
- Gameplay Abilities ✅
- Gameplay Tasks ✅
- Gameplay Tags ✅
- Enhanced Input ✅

### 3. Copy C++ Files
Current draft files live in `Docs/Engineering/CppDrafts/DeepCall/`.

Do not copy them into `Source/` unchanged. They still need module wiring and compile fixes before they should become part of the project build.

### 4. Create Blueprint Classes

#### Player Character: BP_PlayerCharacter
- Parent: DeepCallCharacter
- Settings: WalkSpeed=300, SprintSpeed=800, CanCrouch=true

#### Weapon: BP_Revolver
- Parent: WeaponBase
- WeaponType: Revolver
- MagazineSize: 6
- Damage: 25
- FireRate: 120 RPM

#### Enemy: BP_Wanderer
- Parent: EnemyBase
- Health: 50
- Damage: 10
- SightDistance: 1500 cm

#### Enemy: BP_Watcher
- Parent: Watcher
- ActivationRange: 3000 cm
- GazeAngleThreshold: 30°
- SanityDrainPerSecond: 10

### 5. Test Controls
- WASD: Move
- Mouse: Look
- LMB: Fire
- R: Reload
- Shift: Sprint

### Next Steps
1. Create Input Mapping Context
2. Configure Behavior Trees
3. Create test level
4. Iterate and polish
