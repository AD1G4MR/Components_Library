# Changelog

Notable changes to the Components Library are documented here.

## [Unreleased] / v1.1.0 preparation

### Added
- **AC Currency System (`UAC_Currency_System`):** New reusable Actor Component for actor-owned currency or score balances.
- Configurable starting currency, optional maximum currency cap, and currency symbol metadata.
- Blueprint-callable functions to add currency, attempt to take currency, check whether a balance can cover a requested amount, and read the current balance.
- Blueprint-assignable `OnCurrencyAdded` and `OnCurrencyTaken` events.
- Optional on-screen debug messages with configurable colour and duration.

### Fixed
- **AC Health System initialisation:** The configured `MaxHealth` value was not being applied to current health at the start of play. Current health is now explicitly set to `MaxHealth` in `BeginPlay`, so actors start with their configured health rather than waiting for a respawn/reset to apply it.

### Notes
- `OnCurrencyTaken` is broadcast whenever `TakeCurrency` is called, including when the balance is insufficient. Use the function's `CanTakeCurrency` output to determine whether the deduction succeeded.
- A packaged Unreal Engine 5.8 Windows x64 build and release asset are pending maintainer upload.
