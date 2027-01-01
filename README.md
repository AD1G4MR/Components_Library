# Components Library

A growing collection of reusable Unreal Engine Actor Components, built in C++ and exposed to Blueprint where practical. The aim is to provide focused, reusable systems that can be added to actors without rebuilding the same gameplay logic for every project. A separate [example project release](${exampleLink}) demonstrates how to integrate the components into an Unreal Engine 5.8 project.

## Fab Technical Information

- **Features:** Reusable C++ Actor Components for health and currency/score tracking. Includes Blueprint-callable functions, Blueprint-assignable events, configurable health/currency values, optional currency cap, and optional on-screen debug messages.
- **Code Modules:** `Components_Library` — Runtime.
- **Number of Blueprints:** 0 included.
- **Number of C++ Classes:** 3 (two Actor Component classes and one module interface class).
- **Network Replicated:** No. Component state and transactions are local and are not automatically replicated.
- **Supported Development Platforms:** Windows: Yes (Win64). macOS: No.
- **Supported Target Build Platforms:** Windows 64-bit (Win64).
- **Documentation:** [Getting Started Guide](Docs/Getting_Started.md).
- **Example Project:** [Download the separate Unreal Engine 5.8 example project](https://github.com/AD1G4MR/Components_Library/releases/tag/example_project). The example project demonstrates both Actor Components through Blueprint integration. The plugin is distributed separately; install the Components Library plugin before opening the example project.
- **Important / Additional Notes:** Requires Unreal Engine 5.8 and a compatible Windows C++ toolchain. Uses Unreal Engine built-in modules only (Core, CoreUObject, Engine); no third-party dependencies. Does not include UI, save-game persistence, or multiplayer replication. Configure and compile the plugin for the target engine version.

## Components

### AC Health System

`UAC_Health_System` is a reusable Actor Component for tracking and changing an actor's health.

- **Maximum health:** Configure `MaxHealth` (100 by default). Current health is now explicitly initialised to the configured maximum in `BeginPlay`, so a custom maximum is applied as soon as play begins rather than only after a reset or respawn.
- **Take damage:** `TakeHealth` subtracts the supplied damage amount. When health reaches zero or below, health is clamped to zero and `OnDeath` is broadcast with the actor credited with the damage. Otherwise, `OnDamaged` is broadcast with the damage amount and damaging actor.
- **Heal:** `AddHealth` adds the supplied amount, caps health at `MaxHealth`, and broadcasts `OnHealed` with the amount added and resulting health.
- **Reset:** `ResetHealth` restores health to the configured maximum.
- **Check for death:** `IsDead` returns whether current health is zero or below.
- **Debug messages:** Optional on-screen messages report health changes and death. Configure whether messages are enabled, their colour, and how long they remain visible.

The `OnDamaged`, `OnDeath`, and `OnHealed` multicast delegates are Blueprint-assignable, allowing Blueprint logic to respond to health changes.

### AC Currency System

`UAC_Currency_System` is a reusable Actor Component for tracking an actor's currency or score.

- **Starting balance:** Set `Starting_Currency`; the component applies this value when `BeginPlay` runs.
- **Add currency:** `AddCurrency` increases the current balance. If the currency cap is enabled, the balance is clamped to `Max_Currency`.
- **Take currency:** `TakeCurrency` attempts to subtract a positive amount and provides a `CanTakeCurrency` boolean output indicating whether the transaction succeeded. Failed or invalid transactions leave the balance unchanged.
- **Check affordability:** `CheckCanTakeCurrency` checks whether the current balance can cover a requested amount without changing the balance.
- **Read balance:** `GetCurrentCurrency` returns the current balance and is available as a Blueprint-pure function.
- **Currency settings:** Configure the starting amount, optional maximum balance, and a currency symbol for use by your own UI.
- **Blueprint events:** `OnCurrencyAdded` and `OnCurrencyTaken` are Blueprint-assignable multicast delegates. They provide the actual amount added or taken and the resulting current balance. `OnCurrencyAdded` only broadcasts when the balance increases; `OnCurrencyTaken` only broadcasts when the transaction succeeds. Check the `CanTakeCurrency` output when handling a take attempt.
- **Debug messages:** Optional on-screen messages can report successful additions and take attempts, the current balance, and when the cap prevents an increase. Configure the debug colour and message duration.

The component is designed for actor-owned balances such as player currency, pickups, shop systems, or score tracking. It does not provide a currency UI; use the exposed values and events to drive your own interface.

## Latest changes

- Added the AC Currency System for configurable actor currency/score tracking.
- Fixed AC Health System initialisation so the configured `MaxHealth` value is applied to current health at `BeginPlay`, rather than relying on a later respawn/reset.

See [CHANGELOG.md](CHANGELOG.md) for the change history.

## Communication & Support

### Releases

Download packaged plugin builds from the [GitHub Releases page](https://github.com/AD1G4MR/Components_Library/releases). Releases include a prebuilt Unreal Engine 5.8 Windows x64 package and source. Read the release notes for installation steps and compatibility details.

### Discussions

Use [GitHub Discussions](https://github.com/AD1G4MR/Components_Library/discussions) for community conversation:

- **Announcements:** Maintainer posts for upcoming releases, release updates, and project news.
- **Bug Reports & Fixes:** Discuss bugs, workarounds, and fixes. For a reproducible bug that needs tracking, open an [Issue](https://github.com/AD1G4MR/Components_Library/issues).
- **Ideas:** Suggest components, features, or improvements.
- **Q&A:** Ask questions and share answers about using the components.
- **General:** Other project conversation.

### Issues

Use [Issues](https://github.com/AD1G4MR/Components_Library/issues) to report reproducible problems or track specific work. Include the Unreal Engine version, steps to reproduce, expected behaviour, and any relevant logs or screenshots.

### Contributing changes

Only the repository owner and people explicitly granted collaborator write access can push commits. The `main` branch is protected by the active **Protect main** ruleset. Changes should be submitted through a pull request; force pushes are blocked and branch deletion is restricted. Repository admins can bypass the pull request requirement. Collaborators with write access can push to topic branches; people without write access can fork the repository and open a pull request against `main`.
