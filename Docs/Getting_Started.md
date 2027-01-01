# Components Library — Getting Started

**Publisher:** ADI Studios  
**Plugin:** Components Library  
**Supported engine version:** Unreal Engine 5.8  
**Supported development platform:** Windows 64-bit  
**Supported packaged target:** Windows 64-bit (Win64)

## 1. Requirements and limitations

- Unreal Engine 5.8 installed.
- A C++-capable Unreal Engine installation and a supported C++ toolchain for Windows.
- No third-party plugins, libraries, or external runtime dependencies are required.
- The plugin contains one Runtime code module: `Components_Library`.
- The plugin is not network replicated. Its health and currency values are local to the instance; it does not implement replicated properties, RPCs, or server-authoritative transactions.
- The plugin provides Actor Components and Blueprint events/functions. It does not include ready-made UI or a save system.

## 2. Installation

1. Close the Unreal Editor.
2. Copy the complete `Components_Library` plugin folder into your project's `Plugins` directory. Create the directory if it does not exist.
3. Confirm that `Components_Library.uplugin` is directly inside that folder.
4. Reopen the project. If prompted, enable the plugin and restart the editor.
5. For a C++ project, allow Unreal Build Tool to compile the plugin. If the project does not compile automatically, regenerate project files and build the project in your IDE.
6. In the editor, open **Edit → Plugins** and confirm that Components Library is enabled.

## 3. Add a component

1. Open an Actor Blueprint.
2. In the Components panel, select **Add**.
3. Search for **AC Health System** or **AC Currency System**.
4. Add the required component and configure its properties in the Details panel.
5. Compile and save the Blueprint.

Both components are Blueprint-spawnable Actor Components and can also be created/managed from C++.

## 4. AC Health System

Class: `UAC_Health_System`

### Properties

- `MaxHealth`: maximum and starting health. Current health is initialised from this value at BeginPlay.
- `Enable_Debug_Messages`: enables optional on-screen debug output.
- `Debug_Color`: colour used for debug output.
- `Message_Duration`: duration of each debug message in seconds.

### Functions

- `TakeHealth(float DamageTaken, const AActor* Damaged_By)`: subtracts positive damage. Health is clamped to zero. If health reaches zero, `OnDeath` is broadcast; otherwise `OnDamaged` is broadcast.
- `AddHealth(float HealthToAdd)`: adds positive health up to `MaxHealth`. Healing is ignored while dead; `OnHealed` reports the actual amount added and resulting health.
- `ResetHealth()`: restores health to the configured maximum.
- `IsDead()`: returns whether current health is zero or below.

### Events

- `OnDamaged`: damage amount and the actor responsible.
- `OnDeath`: the actor responsible for the death (may be null).
- `OnHealed`: actual health added and resulting health.

Bind to these events in the Event Graph to update UI, trigger effects, or run game-specific logic. The component does not automatically destroy, respawn, or otherwise control its owning Actor.

## 5. AC Currency System

Class: `UAC_Currency_System`

### Properties

- `Starting_Currency`: initial balance applied at BeginPlay.
- `Currency_Symbol`: symbol available for use by your own UI; it does not format or display UI automatically.
- `Enable_Currency_Cap`: enables the maximum balance.
- `Max_Currency`: maximum balance when the cap is enabled.
- `Enable_Debug_Messages`, `Debug_Color`, and `Message_Duration`: optional debug output settings.

### Functions

- `AddCurrency(float Amount_to_add)`: adds a positive amount. When the cap is enabled, the balance is clamped to `Max_Currency`. The event reports the actual amount added.
- `TakeCurrency(float Amount_to_take, bool& CanTakeCurrency)`: attempts to subtract a positive amount. The output is true only when the transaction succeeds. Failed transactions leave the balance unchanged.
- `CheckCanTakeCurrency(float Amount_to_take)`: checks whether the balance can cover a non-negative amount without changing it.
- `GetCurrentCurrency()`: returns the current balance.

### Events

- `OnCurrencyAdded`: actual amount added and resulting balance. It is only broadcast when the balance increases.
- `OnCurrencyTaken`: amount successfully taken and resulting balance. It is only broadcast when the transaction succeeds.

Use these functions and events to connect the component to your own shop, score, pickup, or HUD logic. The component does not provide a currency UI, persistence, or multiplayer synchronisation.

## 6. Example Blueprint setup

For a simple health setup:
1. Add **AC Health System** to a Character or Actor Blueprint.
2. Set `MaxHealth` to the desired starting/maximum value.
3. In the Event Graph, bind to `OnDamaged`, `OnDeath`, and `OnHealed`.
4. Call `TakeHealth` from your damage logic, passing the damage amount and the responsible Actor.
5. Call `AddHealth` from your healing logic, or `ResetHealth` when your game decides the Actor should respawn.

For a simple currency setup:
1. Add **AC Currency System** to the Actor that owns the balance (for example, a player character).
2. Set `Starting_Currency`; optionally enable the cap and set `Max_Currency`.
3. Call `AddCurrency` when currency is earned.
4. Call `TakeCurrency` when making a purchase and check the `CanTakeCurrency` output before confirming the purchase.
5. Bind to the currency events or call `GetCurrentCurrency` to update your own UI.

## 7. Packaging and troubleshooting

- Package only the plugin's required source and configuration files. Do not include generated `Binaries`, `Intermediate`, or `Saved` folders in the Fab submission.
- The current descriptor allow-lists the Win64 platform. Other development or packaged target platforms are not supported by this listing.
- If the module is not visible or fails to compile, verify the plugin folder structure, engine version, enabled plugin state, and build output. Ensure the C++ toolchain required by your Unreal Engine installation is installed.
- If you change the plugin source, rebuild it for the target engine version before distributing a precompiled package.

## 8. Example project

A separate Unreal Engine 5.8 example project is available from the [Components Library Example Project release](https://github.com/AD1G4MR/Components_Library/releases/tag/example_project).

The project demonstrates:
- Adding and using the AC Health System Actor Component.
- Handling damage, healing, health resets, and health-related Blueprint events.
- Adding and using the AC Currency System Actor Component.
- Adding and taking currency, checking balances, using the optional currency cap, and responding to currency Blueprint events.

### Download and open the example

1. Open the [example project release](https://github.com/AD1G4MR/Components_Library/releases/tag/example_project).
2. Download the `Component_Library.zip` asset and extract it.
3. Ensure the Components Library plugin is installed in the project as described in **Installation** above.
4. Open the example project with Unreal Engine 5.8.
5. Allow Unreal Engine to compile any required C++ modules if prompted.
6. Explore the included Blueprints and project setup.

The example project is a learning reference; it does not replace the separately distributed plugin. Keep the plugin installed and enabled when opening the example project.

## 9. Support

Report reproducible issues at https://github.com/AD1G4MR/Components_Library/issues. Include the Unreal Engine version, steps to reproduce, expected and actual results, and relevant build logs.
