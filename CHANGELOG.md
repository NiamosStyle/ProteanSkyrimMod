# Protean changelog

## 1.1.4

**Fixes**
- **Flesh weapons no longer take off your clothes.** The claws, Hammerfists, Blade, Shield and Tendril each grow a
  hidden armor piece on the arm, and each piece used one fixed body slot. Many armor and clothing mods use those same
  slots, so drawing the weapon took the outfit off (reported with both Hammerfists drawn). Now each piece looks for a
  body slot nothing you wear is using, and your gear always stays on. If you put on something in a piece's slot while
  the weapon is out, the piece moves quietly to another one. Loading a save sorts out the slots too.
- **Smooth stairs.** Walking down stairs no longer goes down in hitches: the jump repairs now act only after a jump,
  not every time your feet leave the ground for a moment.
- **The Apex kin aura no longer counts as a bite.** In animal form, nearby animals were given One-Handed experience as
  if bitten every second, and animals friendly to you were angered and calmed again every few seconds. Both are gone;
  a real bite still gives experience and still angers a friendly animal.

**Notes**
- The arm pieces' 3rd-person models were rebuilt so they can be worn in any slot; overwrite the old files when
  updating.
- Tested on Skyrim SE 1.7.104 and 1.6.1170.
- If an outfit uses every spare body slot, a piece falls back to its own slot; the log
  (`Documents/My Games/Skyrim Special Edition/SKSE/Protean.log`) then names the item it had to take off.

## Earlier versions

- **1.1.3**: no true face without Protean.
- **1.1.2**: true-face files read with spaced plugin names; a face without a mesh or eyes is never put on.
- **1.1.1**: every Papyrus call checked first (a missing SKSE script no longer crashes the game).
- **1.1.0**: the perk tree, the weapons and the Strange Mound.
- **1.0.0**: first release.
