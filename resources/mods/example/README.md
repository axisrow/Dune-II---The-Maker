# Example mod

A minimal, complete mod demonstrating the mod format:

- one directory under `mods/` (this one ships as `mods/example`)
- a full rules set: `houses.ini`, `units.ini`, `structures.ini`, `bullets.ini`, `terrain.ini`,
  `specials.ini`, `upgrades.ini`, `particles.ini` (copies of the shipped `*.ini.org` values)
- the AI files: `AI.ini` and the `.brn` brain rule files
- `houses.ini` is the anchor file: a directory without it is not listed in the Mods menu

The only gameplay change: the skirmish AI starport order chance is raised from 36 to 80
(see `SkirmishRules.brn`), so the computer plays visibly more aggressive.

Pick it in the main menu under **Mods** (or launch with `-game mods/example`); the pick takes
effect after restarting the game.
