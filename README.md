# Components Library

A collection of reusable Unreal Engine components. Each component has its own section below so its purpose, features, and Blueprint-facing events can be found as the library grows.

## Components

### AC Health System

`UAC_Health_System` is a reusable Actor Component for tracking and changing an actor's health.

- **Health settings:** Configure the maximum health (100 by default). The component starts with its current health set to the maximum.
- **Take damage:** `TakeHealth` subtracts the supplied damage amount. When health reaches zero or below, it sets health to zero and broadcasts `OnDeath`. Otherwise, it broadcasts `OnDamaged` with the damage amount and the actor credited with the damage.
- **Heal:** `AddHealth` adds the supplied amount, caps health at the maximum, and broadcasts `OnHealed` with the amount added and the resulting health.
- **Reset:** `ResetHealth` restores health to the maximum.
- **Check for death:** `IsDead` returns whether current health is zero or below.
- **Debug messages:** Optional on-screen messages can report damage, healing, current health, death, and reset. Configure whether messages are enabled, their color, and how long they remain visible.

The `OnDamaged`, `OnDeath`, and `OnHealed` multicast delegates are exposed as Blueprint-assignable events, so Blueprint logic can respond to health changes without being placed inside the component.

### Additional components
