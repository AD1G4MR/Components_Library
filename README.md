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

## Communication & Support

### Releases

Download packaged plugin builds from the [GitHub Releases page](https://github.com/AD1G4MR/Components_Library/releases). The latest release includes a prebuilt Unreal Engine 5.8 Windows x64 package and its source. Read the release notes for installation steps and compatibility details.

### Discussions

Use [GitHub Discussions](https://github.com/AD1G4MR/Components_Library/discussions) for community conversation:

- **Announcements:** Maintainer posts for upcoming releases, release updates, and project news. Community members can comment.
- **Bug Reports & Fixes:** Discuss bugs, workarounds, and fixes. For a reproducible bug that needs to be tracked, open an [Issue](https://github.com/AD1G4MR/Components_Library/issues).
- **Ideas:** Suggest components, features, or improvements.
- **Q&A:** Ask questions and share answers about using the components.
- **General:** Other project conversation.

### Issues

Use [Issues](https://github.com/AD1G4MR/Components_Library/issues) to report reproducible problems or track specific work. Include the Unreal Engine version, steps to reproduce, expected behavior, and any relevant logs or screenshots.

### Contributing changes

Only the repository owner and people explicitly granted collaborator write access can push commits. At present, no collaborators are invited, so only the owner has direct repository access. The owner can manage trusted contributors in [repository access settings](https://github.com/AD1G4MR/Components_Library/settings/access).

The `main` branch is protected by the active **Protect main** ruleset. Changes must be submitted through a pull request; force pushes are blocked and branch deletion is restricted. Repository admins can bypass the pull request requirement. Collaborators with write access can push to topic branches; people without write access can fork the repository and open a pull request against `main`.
