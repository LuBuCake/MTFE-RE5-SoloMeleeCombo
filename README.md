Solo Melee Combo
================

A **Resident Evil 5** plugin for [MTFE](https://github.com/LuBuCake/MTFE) that lets **one player do the whole melee combo chain alone**.

In the game, when a melee move staggers a Majini into a combo state (Chris's hook, for example), only the **partner** gets the prompt to follow up (combo upper, combo hook, finish blow...), and the chain goes back and forth between the two. With this plugin the player who started the combo gets the prompt too, so a single player can chain the combo on their own. The partner (AI or a second player) can still take it as well.

## Features

* **The combo prompt for the player who started it**, on every Majini that has combos.
* Nothing else changes: the moves, their damage and the partner's own follow-ups are the game's.
* **Settings in the game's menu**: Play Game > Special Settings > Mods > Solo Melee Combo (on/off).

## How It Works

When a hit opens a combo, the enemy's brain (`uEmIntel10`, `uEmIntel20`, `uEmIntel22`; vtable slot 35, `SelectDamageAction`) marks the player who hit it, and the enemy's next damage action offers the combo prompt to every player except the marked one. The plugin hooks that slot in the three vtables (keeping any other hook in the chain) and clears the mark right after the game's own function. The engine details are in [CommonLibRE5](https://github.com/LuBuCake/CommonLibRE5) (`include/RE/Game/Melee.h`).

## Requirements

* Resident Evil 5 (Steam, Gold Edition, version 1.2.0).
* [MTFE](https://github.com/LuBuCake/MTFE) 1.1 or newer.

## Installing

1. Install MTFE.
2. Copy `SoloMeleeCombo.dll` into `<game>\MTFE\Plugins\`.
3. Settings: Play Game > Special Settings > Mods > Solo Melee Combo, saved in `<game>\MTFE\Config\SoloMeleeCombo.ini`. Log: `<game>\MTFE\Logs\SoloMeleeCombo.log`.

| Setting | Default | |
| --- | --- | --- |
| `bEnabled` | 1 | 0 = the game's own rule (only the partner can follow up) |

## Building

### Pre-requisites

* [Visual Studio](https://visualstudio.microsoft.com/) with the *Desktop development with C++* workload (MSVC x86) and the Windows SDK 10.0.26100.
* [XMake](https://xmake.io) 3.0 or newer.
* [CommonLibRE5](https://github.com/LuBuCake/CommonLibRE5) cloned **next to** this repository:

```
GitHub\
  MTFE-RE5-SoloMeleeCombo\
  CommonLibRE5\
```

### Building

From a PowerShell or Developer prompt in this folder:

```
xmake f -y -p windows -a x86 -m releasedbg --vs_sdkver=10.0.26100.0
xmake build
```

The plugin is `build\windows\x86\releasedbg\SoloMeleeCombo.dll`.

## License

[GPL-3.0](LICENSE).
