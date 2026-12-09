# Protean changelog

## Unreleased

**New**
- **Choose whether a consumed person's face goes on.** A new switch, "Wear the face of a person you consume", in the
  Protean page's Consuming section (SKSE Menu Framework). Off, the face is kept and you put it on when you like by
  casting Stolen Face. Without Menu Framework, set `WearOnConsume=0` under `[Face]` in Protean.ini. On by default, so
  nothing changes unless you switch it.

**Fixes**
- **The Shield blocks arrows again when another mod hooks the same hit.** With Portal Spheres (Hollow Body) or some
  combat mods installed, the Shield only stopped melee: arrows and other projectiles went through it. Both mods now
  work together.
- **No more extra flesh weapons after jail.** Jail (or a chest) took the Blade, Hammerfists, Shield or claws, Protean
  grew new ones, and the old ones came back too. Extras are now removed; the ones you have equipped stay in your hands.
- **Changing back no longer charges you for an old bounty (1.5.97).** On 1.5.97, clearing an animal's or a stolen
  face's bounty also charged the gold of any bounty you already owed in that hold (the game's "pay the fine" took it).
  The gold is now given back at once, with a message saying so; the old bounty stays as it was.
- **Consumed guards and bandits stay gone.** Bodies the game spawns from a leveled list (most guards, bandit camps,
  dungeon enemies) came back, lying where they died, after loading a save. Protean now remembers the bodies it
  consumed and hides them again; one that is alive again (the area reset) is forgotten.

**Skyrim SE 1.5.97**
- Works on 1.5.97 (needs the "Custom Skills Framework for 1.5.97" file). Every feature was tested there: the Strange
  Mound, buying perks, every animal form and its attacks, claws, Blade, Hammerfists, Shield (melee, arrows, spells),
  Tendril, Devastator, Regeneration, Metamorphosis, stealing faces, Keen, Inconspicuous, Assassin, Stealth Consume,
  Apex Call and kin aura, double jump, speed and gliding, and save/load.

**Note**
- Saves made with this version keep a little more Protean data. Protean 1.1.5 and older cannot read it: keep the
  newer version once you have saved with it.
- Release check: the plugin must keep header 1.70 and FormIDs 0x800-0xFFF, so it still loads on 1.5.97.

## 1.1.5

**Fixes**
- **Stolen faces from NPC face mods now look right.** With a mod that replaces NPC faces, a consumed person's face
  could come out bald, darker than the body, or the wrong shape. Protean now wears the person's finished face,
  exactly as their face mod made it: same hair, same face, same skin. Helmets still hide the hair, and the face stays
  right through Stolen Face off and on, saves and loads, and changing into an animal and back.
- **No more crash when consuming people from older face mods.** Some face mods (Bijin SE among them) still use meshes
  in the old Skyrim LE format. Consuming one of their NPCs crashed the game about a second later. Protean now works
  around those meshes, and you still get the person's face.

**Tested with these face mods** (each face compared side by side with the real NPC):
- **Pandorable's NPCs - Dawnguard** (Fura Bloodmouth, on 1.7.104): face, hair and complexion match.
- **The Men of Winter SSE** (on 1.6.1170): Belethor, Runil (High Elf), Derkeethus (Argonian, tail and all) and
  Neloth (Dragonborn). This mod also replaces the standard male head, body and skin, and everything matched.
- **Bijin Warmaidens SE** and **Bijin NPCs SE** (on 1.6.1170, each with its own plugin): Lydia and Borgakh (Orc, tusks
  and all).

**Should also work** (the same kind of mod as the ones tested, but not tested themselves):
- Other NPC overhauls that ship a plugin plus finished face files: Bijin Wives, Seranaholic, Kalilies NPCs, The
  Ordinary Women, Northbourne NPCs and similar.
- Face mods for the base game or any DLC, and other older face mods still using LE-format meshes.

**Not tested yet** (please report how they behave):
- **Face mods without a plugin** (only the face files are replaced).
- **High Poly Head** and NPC packs built on it, and **Expressive Facegen Morphs**.
- **Merged face setups made with EasyNPC**, where the plugin and the face files come from different mods.
- **Body mods (CBBE, 3BA, BHUNP)** and skin texture mods: the face should still match, but the body under it has not
  been checked.
- Faces of NPCs added by mods (new followers), rather than replaced vanilla NPCs.

**Notes**
- For a second or two while a stolen face goes on, and for a moment when you take off a helmet, you may see the head
  without its hair. It corrects itself.
- New setting: `[Face] UseFaceModel=1` in `Protean.ini`. Setting it to 0 brings back the old way of building the
  face, in case a face mod misbehaves with the new one.
- Faces from LE-format face mods show up in `Protean.log` as warnings; that is expected.
- The expressions of a stolen face don't move (you can't see your own face anyway).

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
