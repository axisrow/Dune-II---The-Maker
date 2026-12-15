# General of Dune (playable mod)

The General's own mod, a companion to the GeneralMode setting (`settings.ini` or `-general`):
the AI plays the sides, the human General watches and gives target-level orders
(G: click = attack, drag = hold a zone).

Ships with the base rule values as a starting point — this is the file set to tune:

- the rules INI files (`houses.ini`, `units.ini`, `structures.ini`, `bullets.ini`,
  `terrain.ini`, `specials.ini`, `upgrades.ini`, `particles.ini`) — unit/structure stats,
  costs, tech tree
- `AI.ini` and the `.brn` files — how the AI thinks (word list: `docs/ai-rules.md`)
- `techtree/` — the per-house tech tree rules; without it the game refuses to start when
  the mod is selected
- `houses.ini` is the anchor: a mods/ directory without it is not listed in the Mods menu

Pick it in the main menu under **Mods** (or `-game mods/general-of-dune`); applies after a
restart. The `example` mod next to it shows what a gameplay tweak looks like.
