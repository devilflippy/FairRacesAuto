# Fair Races Auto

Fair Races Auto is a companion plugin for offline GTA VI story mode. It selects Own top speed while you drive a vehicle registered in the game's garage and Player-relative in a loaner or another unregistered vehicle.

## Requirements

- GTA VI Xbox Series build 1.0.2.1 on Windows x64.
- Fair Races 0.4.1 by har0x, installed and enabled. Download it separately from https://gta6-mods.fr/en/fair-races/.
- VISE with its bundled ViceHook compatibility bridge and the native plugin loader enabled. Tested on VODKA RDNA with the VISE 0.9.7 bridge. The standalone ViceHook package is unnecessary for this setup.

## Install with 6Mods

1. Close the game and confirm 6Mods points to the VISE-enabled VODKA runtime.
2. In My Mods, choose Install an archive from this PC and select this ZIP.
3. In the preview, confirm that FairRacesAuto.asi targets the VISE plugins folder, next to vise-menu.asi. If the preview targets the ordinary mods folder or proposes adding or replacing a hook, cancel and use the manual instructions below.
4. Launch the game normally.

## Manual installation

With the game closed, copy plugins/FairRacesAuto.asi from this archive into the plugins folder of the runtime containing vise_core.dll. Keep Fair Races in its existing location.

## Settings and verification

- Automatic selection starts enabled. The Fair Races Auto menu page has a session toggle called Vehicle-based speed cap in menus that display the ViceHook plugin registry.
- To reproduce the tested 10% margin for loaners, set player_margin=0.10 under [race] in your existing FairRaces.ini while the game is closed. The companion uses your configured margin and leaves the Off mode alone.
- Check vise.log for Fair Races Auto: ready, registered car -> own, and other car -> player. Mode changes are applied through the Fair Races menu and may be saved by Fair Races in its INI.
- To uninstall, close the game and remove plugins/FairRacesAuto.asi, or uninstall the companion in 6Mods if you imported it. Set your preferred speed cap in Fair Races afterward.

## Build from source

In an x64 Visual Studio Developer Command Prompt, run these commands from source:

    lib /nologo /machine:x64 /def:ViceHook.def /out:ViceHook.lib
    cl /nologo /std:c++20 /EHsc /O2 /MT /LD /DNOMINMAX /Ivicehook-sdk FairRacesAuto.cpp ViceHook.lib /link /OUT:FairRacesAuto.asi

## Credits

- har0x for Fair Races.
- Ethan Aldrich for the ViceHook SDK. See LICENSE-ViceHook-SDK.txt.
- Persistent Cars for documenting the garage registration marker: https://github.com/affifuddin-hazam/persistent-cars/blob/HEAD/src/mods/kept.rs#L245.
