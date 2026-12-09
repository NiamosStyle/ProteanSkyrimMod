# Protean handoff

What exists, what was decided and why, and what is known and accepted. Read the section you need.

**What the mod does today is in `docs/FACTS.md`** (the source of truth, built from the code and data). This file
holds the current state, the open items, and the history: decisions, engine findings and dated notes. Older
sections below describe the mod as it was on their date; where a rule has since changed, it is marked
**[Replaced]** or **[Removed]**.

## Current state (2026-11-18)

- **Version 1.1.0, in testing:** `dist/Protean-1.1.0-test.zip` (2026-11-15). Everything in FACTS is built: the
  Strange Mound start, consuming, evolution, 35 forms, face stealing, the full 21-perk tree (25 ranks) and the five
  weapons.
- **Not yet released.** The `skill-tree` branch is not merged into `main`; the repo
  (`github.com/NiamosStyle/ProteanSkyrimMod`) is private until the Nexus release. The old
  `github.com/NiamosStyle/Protean` holds the pre-cleanup history: it must stay private (never public, shared or forked).
- **Docs cleaned up 2026-11-18:** FACTS created; README rewritten for players; CLAUDE.md updated; old plans,
  research and the perk spec moving to `docs/archive/`.

## Open items

**Albino spider listed as a form (user, 2026-12-08): left out of every version on purpose, but still listed in
data/creatures.json (nothing marks it off), docs/creature-table.md and tools/build_plugin.py DIET.** A tool reading
creatures.json took it for a 36th form. Mark it disabled (or drop it) in those lists; the README already says 35.

**Stolen Face + jail (user, 2026-12-08, 1.5.97 with Portal Spheres' jail escape): "some weirdness"; details not
written down yet.** Ask the user what happened before looking.

**Known quirk, not a bug (user, 2026-12-08):** with a man's face on, a female player still moves like a woman. A
stolen face changes the head only; the walk/run animations come from the player's own sex. Changing that would
mean switching the player's animation set: not planned.

**PERK TREE BUG (found by the user on 1.5.97, 2026-12-08; all versions): the capstones can be bought with only ONE parent.**
Apex is meant to need Survivor, Predator AND Stalker, Devastator to need Rending Claws, Prey's Flight AND Subtle Carapace
(docs/FACTS.md, and the perk descriptions say "Requires ..."). Only the tree links guard them (`Protean.json`), and Custom
Skills Framework, like vanilla, unlocks a linked perk when ANY one parent is owned. The PERK records carry no conditions
(`tools/build_plugin.py`: "Perk records are plain"). Fix the vanilla way: HasPerk conditions on PERK 0x965 (Apex) and
0x96C (Devastator) in build_plugin.py, so the menu greys them out. Unverified (~80%): that CSF honours PERK conditions like
the vanilla menu; check in game on a fresh character (capstone stays locked until all three parents are owned).

**NEXT SESSION (user, 2026-12-03): a Death Hound could not be consumed**, though it is in the creature table
(`docs/creature-table.md` #17, DLC1DeathHoundRace, Death Hound Heart). Not looked into yet. First checks: the log at the
attempt (does consume see the body at all?), how Consume.cpp picks eligible bodies (race list vs keywords: the Death
Hound is a Dawnguard undead vampire hound, ActorTypeUndead may be filtered out), whether creatures.json has it enabled,
and the heart/ingredient path.

**WAITING ON REPORTER (2026-12-04): consumed named NPCs look "bald and misshapen" with an NPC overhaul/replacer.**
Same Nexus reporter as the 1.1.2 face bug (they use High Poly Head: their face file named `High Poly Head.esm` parts).
Their words: "consuming named npcs appearing bald and misshapen ... I use NPC Overhaul/ Replacer and when I consume the
body, it doesn't look the same. Is this a load order issue or not?" Not reproduced: no overhaul is installed here.
- Diagnosis so far (`src/Face.cpp` `LookOf` / `WriteRecord`): world NPCs draw the overhaul's pre-built facegen
  (`facegeom\<plugin>\<id>.nif` + facetint), with hair and sculpting baked in. The player's head is always rebuilt
  live (`RegenerateHead`) from the record's head parts + sliders; `faceNPC` only lends the face geometry. Anything the
  facegen holds that the record doesn't is lost.
- Two candidate causes: (1) **bald**: hair baked into the facegen but not a head part in the winning record (overhaul
  plugin loses the NPC record to a later plugin, or a facegen-only replacer), or a hair head part the live rebuild
  can't draw; (2) **misshapen**: head sculpted / built on High Poly Head so the sliders don't rebuild it.
- Asked the reporter for: which overhaul(s), and `SKSE/Protean.log` after consuming one affected NPC. The log's
  `look of ...`, `face record ...` and `face files for ...: yes/no` lines show the head parts copied, the source record
  and whether facegen was found: enough to tell (1) from (2).
- Told them: most likely not load order (the NPC looks right in the world, so the overhaul wins there), unless another
  plugin overrides those NPC records after the overhaul; the log will show that.
- Optional local repro: the user installs one popular overhaul (+ HPH if needed) into the MO2 **Protean** profile via
  MO2 (never hand-install), then consume one of its NPCs with the dev commands and compare. Not started.
- **Reporter answered 2026-12-05:** uses Kalilies, Bijin, Pandorable + some no-ESP replacers; runtime 1.5.97,
  Protean 1.1.4. Log (pastebin SESf15U0): Fura Bloodmouth 02003363, `face files for 02003363: yes
  (...facegeom\Dawnguard.esm\00003363.nif)`, 8 head parts copied: FemaleBrowsHuman10, HumanBeard00NoBeard,
  PAN_HeadVampF(49002F9A), PAN_HairFura(49005744), PAN_HairLineFura, PAN_HairLine_F01, PAN_EyesVampF,
  FemaleMouthHumanoidDefault. So the overhaul's record DID win and its hair head part WAS copied: cause (1)'s
  "record lost" variant is ruled out. No errors. Player's own head: 00KLH_FemaleHeadNord (HPH) + many _BDO_ parts.
- **Leading cause:** Pandorable bakes hair into the facegen and (per Nexus posts) ships no separate hair meshes, so
  the head-part records point at meshes that don't exist; the live rebuild draws no hair (bald) and probably no
  PAN_HeadVampF head mesh (misshapen). No-ESP replacers: record is vanilla, so the rebuild gives the vanilla look.
  Not yet proven: next step is logging each copied head part's mesh path + whether it exists (like HasFaceFiles).
- **Fix options:** (A) put the NPC's facegen geometry on the player's head (swap the FaceGeom nif's shapes into the
  player's head node after the rebuild, reapply on 3D reload): exact look, covers no-ESP replacers, real work;
  needs a live repro (user installs Pandorable's NPCs - Dawnguard in the Protean profile). (B) cheap stopgap: a
  head part whose mesh is missing is replaced by the player's own part of that type (own hair instead of bald).
- **2026-12-05 reproduced, FIXED (built, tested live, not released).** Pandorable ships only 28 FaceGeom nifs +
  textures; its hair records point at `Pandorable\PAN_NPCs_DG\Hair\*.nif`, never shipped. Before the fix a stolen
  Fura was bald, dark-brown and round-faced (ScreenShot258/260 vs the real Fura 259).
- **The fix** (`src/Face.cpp`, "the finished head model"; INI `[Face] UseFaceModel=1`): while a face with finished
  head files is worn in human form, a keeper (10 Hz) hangs a DEEP copy of the NPC's FaceGeom nif on the player's
  skeleton, hides the head the game rebuilt from the parts, puts the model back after any rebuild, and hides the
  model's hair while the hair slot is covered. Verified live: Fura's face matches the real one side by side (266),
  iron helmet hides the hair and it comes back (267), save + load keeps the head (268). Not yet checked: animal and
  back, taking the face off, a generic bandit (no face files: old path), a no-ESP replacer, body mods (CBBE).
- **Three engine facts found on the way** (each cost a test cycle):
  1. A plain `Clone()` of the model is never DRAWN when the game has already built the player's head from the same
     model (the record names that NPC). `CreateDeepCopy` fixes it. (The first spike worked only because the player
     wore another face, so the game had not used Fura's model.) Shaders were NOT shared; the cause inside is unknown.
  2. That game-built head keeps the model's stand-in bones (same names, never animated) under the face node; binding
     to the first bone by name put the model at the origin. Bones are looked up outside the face node.
  3. Never drop the list of hidden rebuilt pieces without un-hiding them: they may be shared with the game's copy.
- The investigation (spike, diag and copy-mode dev commands) is kept on local branch `investigation/face-model`;
  main has only the clean fix.
- User decision: facial expressions / mouth movement on the player do NOT matter (players can't see their own).
- **User decision 2026-12-05: no shimmer for face changes.** Tried playing the animal change shimmer
  (WerewolfTrans02FXS) when a face goes on/off, then also delaying the look by 1 s into it: the timing never
  covered the rebuild. Both reverted. A second or two of the rebuilt (bald) head before the model goes on is
  accepted ("people with different character model mods can just deal with the moment of baldness").
- **2026-12-05 replacer test 1: The Men of Winter SSE (Nexus 10902, V5.3, no patches) on the 1.6.1170 copy: PASS.**
  This mod ALSO replaces the generic male head/body/hands/feet/argonian-tail meshes and skin/eye/brow/hair textures.
  Spawned copies (placeatme), consumed by the user: Belethor (Breton, beard), Runil (High Elf, own face texture),
  Derkeethus (Argonian: tail, hands, back to human after face off), Neloth (Dragonborn.esm face file, own texture +
  gold eyes; setessential 0 on the base for the session). Each: face identical side by side, body matches face, iron
  helmet hides + returns hair, Stolen Face off/on, save + load (Belethor). Log: model on, 0 bones missing, no errors.
  Seen every time: hair gone ~a moment on consume (accepted) and on helmet OFF -- the 10 Hz keeper only notices
  the uncovered hair slot on its next tick. **Candidate polish:** react to the helmet unequip event at once.
  Next replacers: Bijin AIO + Bijin Fixes (56047, fixes the mod's own wrong-coloured heads), The Ordinary Women
  (12376; reported Botox conflict = black faces/no hair, rule out before blaming us), High Poly Expressive NPCs (41107).
- **2026-12-05 replacer test 2: Bijin Warmaidens SE 3.1.3 + Bijin NPCs SE 1.2.1 (each its own ALL-IN-ONE esp, no
  USSEP, UNP = no body files; NOT the merged "Bijin AIO SE", NOT Bijin Fixes) on the 1.6.1170 copy.**
  - **CRASH FOUND + FIXED (built, deployed to the test copy only, uncommitted):** Bijin SE ships its head parts AND
    its FaceGeom nifs in LE format (stream version 83). Consuming Lydia crashed ~1 s later in the game's face
    animation (SkyrimSE.exe+01AF7EF, R9 BSTriShape "LydiaHeadHP", BSFaceGenMorphDataHead; lock at null+0x168: an
    LE shape is a plain BSTriShape, SE head parts must be dynamic). Two routes, both closed in `src/Face.cpp`:
    (1) WriteRecord swaps any LE head part (OldFormatMesh reads the nif header) for the race's own part of that
    type (face/eyes/hair/brows/facial hair; other kinds left out); (2) when the NPC's FaceGeom nif is LE, the record
    does NOT name it (faceNPC null), else the game builds the player's head from it. Protean's own model copy is
    safe (shapes in a plain node). Pre-existing in 1.1.4 (old path rebuilds from the same parts). Swaps are logged.
  - Lydia PASS after the fix (ScreenShot259 in the 1.6.1170 folder: face/eyes/colour match), helmet, save/load,
    shapeshift. Borgakh (Orc: tusks, head shape, green body) identical side by side (ScreenShot260).
  - **Seen once:** after Stolen Face off/on (same session as two Lydia copies), the model's hair came back in the
    player's own hair colour; after a load, off/on was fine. Not reproduced.
  - **Hair-colour guard, take 1 (WRONG, was deployed, now REPLACED by take 2, DLL md5 0896d0ea...):** the keeper set
    the model's HairTint material to the record's hair colour (BGSColorForm/255). Live log 11:10: it changed
    Lydia's hairlines (LydiaHairlineHP, LydiaHairlineHP2) from the face file's 0.157 0.167 0.157 to 0.078 0.078 0.094
    = half as bright. The face file's tint is NOT color/255. Main hair (LydiaHairHP) was untouched (not HairTint).
  - **Take 2 (DEPLOYED to BOTH MO2s, DLL md5 39a22f4f...; VERIFIED 2026-12-05 11:23 on the test copy: Lydia worn from the save, Stolen Face off/on, hair right, NO correction lines, no crash, no new warnings):** `g_hairTint` records each
    model hair piece's tint the FIRST time that face's model is hung this session (from the face file; right on a
    first consume and after loads) and the keeper holds it there, logging "face model hair colour a -> b" on any
    correction. (Done.) Was: launch
    the test copy (save is wearing Lydia), Stolen Face off/on: expect NO "face model hair colour" lines on a clean
    run. If take 2 misbehaves, drop the guard entirely (the bug was seen once) rather than tune it.
  - **Uncommitted in src/Face.cpp:** LE fix (OldFormatMesh/OldFormatFace/OldFormatPart/RacePart + WriteRecord) and
    the take-2 guard (g_hairTint/HairTint + keeper). Commit (TZ=UTC, check +0000) after take 2 is verified.
    Backups: test copy MO2/.backups/pre-facemodel-2026-12-05 and pre-leparts-2026-12-05; main instance
    .backups/pre-leparts-2026-12-05 (the morning face-model DLL 0b550d0b).
  - **Then for 1.1.5:** version bump (still logs 1.1.4), CHANGELOG (face-model fix; LE-format face replacers like
    Bijin SE no longer crash on consume), package, reply to the reporter. Still open from before: arms raised after
    load (2/5), body colour vs face (vampire Fura), helmet-off bald moment polish (react to unequip at once).
  - Replacer testing ENDED by the user here: Men of Winter (4 NPCs) + Bijin (Lydia, Borgakh) pass. Not done: Brelyna,
    Frea, The Ordinary Women, High Poly Expressive NPCs. Test copy has Men of Winter + Bijin installed.
  - Live-test notes: spawn ONE copy, the comparison copy only after the face is on (a witness copy attacks for
    murder); SetRestrained+SetDontMove+StopCombat to freeze it; housecarls need setessential 0 (protected is fine).
- **On the shelf (user, 2026-12-05): keep several faces.** An optional, off-by-default F1-menu setting to keep named
  faces instead of only the latest one. Proposed shape: ONE Stolen Face power plus a list in the F1 menu to pick
  which kept face it wears (and forget one), not one power per face (open-ended NPCs would need runtime-renamed
  power slots and clutter the powers menu); co-save list (old single bank migrates as entry 1); faces from removed
  mods shown unavailable; a cap (~20). Off by default keeps the user's Prototype rule (one face, the latest victim).
  Not to be built until the user takes it off the shelf; after the face-model fix ships.
- **Open: body colour.** The head now has the NPC's exact complexion, but the body keeps the copied record's colour;
  for vampire Fura the body is warm tan under a grey-pale face (266). Separate item.
- **Open: arms half-raised after loading a save made in a stolen face** (2 of 3 loads, female Fura on a male
  character). Not the head model (stayed raised with it switched off); a model reload (QueueNiNodeUpdate) did not
  help; taking the face off and on again did. Theory: the load's re-wear runs before the game finishes setting up the
  player, so the female skeleton gets the male animations. NEXT: check whether released 1.1.4 does it too (did this
  session cause it?), then fix separately (idea: wear the face again ~2 s after a load).

**1.6.1170 (2026-12-03):** tested in an isolated 1.6.1170 copy (`C:/Modding/VersionTesting/README.md`): mound, face steal +
take off + save/load in a stolen face, all 25 perks, Shield, Hammerfist, claws, glide, wolf + save/load, perk tree: all PASS.
**Fix (VERIFIED 2026-12-03 on 1.7.104, committed):** in animal form the Apex kin aura's calm (a spell hit
by the player each second) counted as a bite: +5 One-Handed per nearby animal per second while standing still. `Skills.cpp`
now skips hits whose source is a magic item (user OK: frostbite spit gives no XP either). Old DLL: `.backups/pre-fixes-2026-12-03/`.
**Open:** on 1.6.1170 the kin aura kept flipping animals hostile -> calmed again, ONLY in wolf form (mudcrabs every ~3 s,
157 times; started 1 s after shifting). User says it held near mudcrabs/mammoths on 1.7.104: compare there before digging.
**Cause found 2026-12-03 (seen on 1.7.104 too, deer + elk):** `Provoke.cpp`'s hit sink took the kin aura's calm (a hit by
the player) for a bite on a faction friend -> frenzied + StartCombat -> Apex calmed it -> Provoke let it go "out of combat"
after its 3 s grace -> next calm frenzied it again. Fix: Provoke skips hits whose source is ApexCalm (as Apex's HitSink
already did). Spit on a friend still provokes. VERIFIED 2026-12-03 13:49 on 1.7.104 (wolf form, kin aura on a wild wolf
and a mudcrab ~45 s: One-Handed XP 6976.15 unchanged, 0 frenzies; one real bite: +37.8 XP, frenzied once). Deployed both MO2s.
**Seen 2026-12-03 13:51 (low priority):** changing back from wolf logged `restore: FE006983 / FE006A35 is no longer in the
inventory` -- the right claw ARMO (0x983) and the drawn left Tendril Sleeve (0xA35), Protean's own temporary pieces, were
worn when the wolf shift saved the gear (8 pieces) and were taken away during the shift. Harmless, but the warning is
noise: Shift's gear save could skip Protean's claw/sleeve pieces. DECIDED (user, 2026-12-03): claws and sleeve do NOT
come back after changing back; the player draws them again. Nothing to fix; the two warnings are expected.

**1.1.1 (2026-11-26), Papyrus check:** verified live 2026-11-26 (SKSE functions found, made-up ones logged and
warned on screen, inherited ones found; face stolen, taken off, saved and loaded: unchanged). Packaged as
`dist/Protean-1.1.1.zip`. Waiting on the reporter (1.6.1170) to confirm, and on which mod provides their Game.pex.

**1.1.2 (2026-12-01), true face file misread:** a Nexus report (runtime 1.5.97): after loading, only the mouth
was left. The face file names head parts as `plugin|id`; 1.1.1 read up to the first space, so parts from plugins with
spaces in their names (face and hair mods) were dropped, and the drift check "repaired" 23 parts down to 2. Fixed:
whole lines read; a file naming forms this game lacks is never used. Added after the first test: a true face with no face mesh or no eyes is never put on a face
that has them (drift repair and taking a stolen face off); error in the log and a message on screen.
**Verified live 2026-12-01** (Mercer, 1.7.104): `No Such Mod.esp|000801` in the file was named whole and the file
refused; a save's copy missing the face mesh (a temporary dev command) was not put on and the face stayed whole.
**Decision (2026-12-01): no healing of damaged saves from the file.** A rule "a save's copy with fewer parts than its
file (same ID) takes the file's face" was built and worked, then removed before release: after adding a beard or scar
in RaceMenu (the file is rewritten, same ID), loading an older save would give it the newer face. The reporter fixes
their face once in RaceMenu. Released without waiting for their `Blanc-608F013D.txt`; if it arrives and others
report damaged saves, a narrow rule (heal only parts from plugins with spaces in their names) is the candidate.
**SOLVED 2026-12-08:** the reporter (1.5.97) logged `shield: hit patch on 1 call(s) of +FFFFFFFFFFFE399F`: another mod
had hooked the melee hit call first, so the target read from it was that mod's hook and only 1 of 8 calls was
patched (arrows passed the Shield). Same with Portal Spheres' Hollow Body (all versions). Fixed: the target is found
by id (RELOCATION_ID(37633, 38586)), and a taken melee call gets ProcessHitChained. Verified on 1.5.97 and 1.7.104,
with and without Portal Spheres.

**1.1.4 (2026-12-02), hitches going down stairs:** the user noticed stairs going down were not smooth since the glide
work. Cause: `Flight::KeepFall` (3992425, 2026-10-24) acted on any time without support, and stepping down stairs
leaves the ground between steps: after 0.05 s "on ground" with nothing underneath it forced the player into the air,
after 0.1 s out of the jump state it sent `JumpFall`. Measured on the Dragonsreach entry stairs (Mercer Save61, W held
by DevBench): 5 interventions per descent, and a frame of the falling pose mid-stairs. Fix: only when the time off the
ground began with a jump (`bInJumpState`, the controller's jumping flag or state, or Flight's own push). After: 0 on two
descents; a standing jump still gets both repairs. The user then tested stairs, Rush sprint jumps, mid-air jumps,
glides and a walk off a ledge: all smooth; the log showed 17 interventions, all after a jump, none without. Notes:
DevBench `input` could not start a sprint (Alt held with W: IsSprinting stayed false), its `sequence` ignores
`delayMs`, and two quick Space taps read as a held Jump (a glide). Test scripts `stairs_run.sh`, `jump_run.sh` (session
scratchpad). **Open (from the face bug, 2026-12-02): audit everything that acts on a character without Protean**
(load handlers, per-frame code, event sinks, hooks; Stalker's Quiet, Skills' SyncPerks/Deft and Shift's
RepairTemporary run on every load); test: load Heller, nothing about him may change.

**1.1.3 (2026-12-02), true face without Protean:** packaged as `dist/Protean-1.1.3.zip` (differs from 1.1.2's zip
only in the DLL and README; README's version line, stale at 1.1.0, now says 1.1.3). Not yet uploaded to Nexus. A Nexus report: "your true face was restored"
and a lost beard on a character who never touched the Mound. Cause: `Face::OnGameLoaded` took
`Protean-faces/<name>-<id>.txt` for any save without a true face, matching by name alone, and `CheckTrueFace` was not
gated on Protean either; a new character sharing an old Protean character's name (and race) was "repaired" to the
old face, the co-save then kept it, and RaceMenu could not fix it (that retake *is* gated). Fixed in `src/Face.cpp`
(`KnowsProtean()`: the starter spell): no file read and no check without Protean, and a true face in a save without
Protean is dropped on load. **Verified live 2026-12-02** (1.7.104): Heller (no Protean, has `HumanBeard02`) with a
hand-made beardless `Heller-11111111.txt`: file not read, beard kept; a save holding a true face but no starter:
"true face in this save dropped"; Mercer Save61: "true face checked: unchanged". (Mercer Save63 is the deliberately
damaged 1.1.2 test save: "true face NOT put on" there is expected.) Player workaround on 1.1.2: rename the file in
`SKSE/Protean-faces/` and load a save from before the first message; 1.1.3 needs neither.
Dev channel note: a command appended right after the game started ran ~35 s late; give it time before retrying.

**Blade + Bound Sword crash report (2026-12-02), NOT reproduced:** a Nexus report (1.6.1170, "Equip Enchantment Fix
NG 1.3.23, OnEquip=true"): Bound Sword in the left hand, Blade taken up (`ClearLeft` unequips it), swing, sheathe,
crash ~10 s later; their CrashLogger RSI named ENCH 00069CE7 "Bound Sword FX" (a real record: the bound sword's
enchantment). Tested live on 1.7.104 with Mercer Save61 (cast from the left hand by DevBench input, not
console-equipped): taking up the Blade removed the sword AND ended its effect (engine cleanup, item count 0, no Bound
effect left); 3 swings, sheathe, 30-40 s: no crash. Same with Equip Enchantment Fix 1.3.7 (SlavicPotato, Nexus 42839,
the only one found; it has no "NG" edition and no `OnEquip` setting), and the vanilla control (Iron Greatsword over
the same Bound Sword) also ran clean. No fix made: nothing to fix on our setup. Asked for: their full crash log file,
exact EEF name/version/INI, whether it happens with EEF off, and their load order. Test script:
`bound_test.sh <label> <weapon formid> [additem]` (session scratchpad; recreate from this note if needed).

**Check in game** (built, never seen working; steps in FACTS section 12):
1. ~~Infected.~~ Verified 2026-11-19.
2. ~~Subtle Carapace magic resistance.~~ Verified 2026-11-19.
3. ~~Shield blocking (all damage from the front, spells too; 5 Stamina a hit).~~ Verified 2026-11-25.
4. ~~Hammerfist left arm.~~ Verified 2026-11-19.
5. ~~Stalker rank 2.~~ Verified in game 2026-11-25.
5a. Dragons no longer edible (2026-11-25, the user's decision: a dead dragon is bones). Built and installed; a dead
   dragon should open its loot window as normal, with no consume prompt.

**Fix in the mod** (needs a rebuild):
6. ~~Unbound Form's description says kills.~~ Fixed and seen in game 2026-11-25.
7. ~~"an ash hopper", "an elk", "an ice wolf".~~ Fixed and seen in game 2026-11-25.
8. The spell tome (`Protean_SpellTomeInstinct`, xx803) **stays** (the user's decision, 2026-11-18): the console way in
   for a player whose load order breaks Helgen or the Strange Mound. Reading it teaches only Shapeshifter's
   Instinct; the Mound also gives Unbound Form for free, so a tome player spends their first perk point on it.
   Decided: the tome stays as it is (no free Unbound Form). Tried in game 2026-11-25: read it, consumed a deer, Evolution
   appeared with the first perk point (verified).
9. Strange Mound: appear when Helgen's ruins are enabled instead of when MQ101 is not running (a safety for untested
   alternate starts). Recommended, not done.

**Before release:**
10. ~~Build a new package.~~ `dist/Protean-1.1.0.zip` built 2026-11-25 (Commands=0, GitHub link in README and
    INTEGRATION, no personal details).
11. ~~Merge `skill-tree` into `main`.~~ Done 2026-11-25, tagged `v1.1.0`. Still to do: make the repo public on
    release day.
12. ~~Rewrite git history.~~ Done 2026-11-25: 42 old `.blend` versions swapped for the clean ones, every date set to
    UTC; pushed to the new repo `ProteanSkyrimMod`. Backups: `C:/Modding/Protean-backup-2026-11-25.git` (mirror) and
    `...-dotgit`.

**Ideas, postponed:**
13. Hammerfist "gorilla stance": hunched over, arms hanging heavily while the Hammerfists are out (a written
    animation, or the body bent at runtime).
14. The Blade's optional blood burst.


## Done at 1.0.0 (2026-10-21)

History. Several of these rules were replaced on 2026-10-22 and later: see FACTS for how the mod works now.

- 35 forms (table: `docs/INTEGRATION.md` section 4). Each is the vanilla race, skin and size; attacks are
  the race's own, sent to the animation graph. Health bonus = half the animal's health at the player's level.
  **[Replaced 2026-10-22:** 25% of the player's max + 25% of the gap; Health keeps its percentage. See FACTS.**]**
- Controls: A/S/D steer (the mouse turns the camera at a person's rate), tap/hold mouse buttons for
  attacks/power attacks, sprint for four-legged animals (stamina), Jump = flight (Chaurus Hunters) or a
  leap (ash hopper, hare).
- Changing: player-asked changes play Become Ethereal sound + shimmer (WerewolfTrans02FXS), the Vampire
  Lord's transformation sound at 1 s, the Vampire Lord's blood burst at 1.5 s as the body switches.
  Forced changes (death, load, too big indoors) are instant.
- Changing back is refused once (cast again within 10 s, or press Z again) when it would kill the player
  (damage taken beyond their own maximum) or drop them from the sky. **[Replaced 2026-10-22:** only when flying;
  changing back can no longer kill.**]**
- HUD: the health bar shows a black tick at the danger line, turns orange-yellow below it, stays visible
  while hurt; out of combat health tops up at 2%/s until changing back is safe. **[Removed 2026-10-22.]**
- World: witnesses of the change know; werewolf/werebear join PlayerWerewolfFaction so guards attack on
  sight (vanilla); mammoth/giant outdoors only; troll/horker caves but not buildings.
- Face stealing (Stolen Face power). **[Replaced:** a face is taken by consuming a person, with the Borrowed Visage
  perk. See FACTS.**]**
- Integration: keywords, Protean_ActiveForm, 13 dials (many more since: see INTEGRATION), mod events (`docs/INTEGRATION.md`); all verified
  live except watching the mod events arrive in a script.

## User decisions worth knowing

- **Licence (2026-11-26):** the code is GPL-3.0-or-later, not MIT. CommonLibSSE-NG 12.x (in `extern/`) is
  GPL-3.0 and binds plugins built on it; a Nexus moderator flagged the MIT licence. `LICENSE` is the official gnu.org
  text (CommonLib's own `COPYING.txt` has its indentation stripped, so it is not the unmodified text); every `src/`
  file has the notice header; the zip carries `LICENSE.txt`. Art stays "ask first". Nexus page: GitHub link in the
  description, permissions open for the code.
- Giant fights bare-handed (no club appearing from nowhere).
- No natural armour for were-forms (the `Protean_ArmorBonus` dial exists for a larger mod).
- Slaughterfish: no shoreline wall; it may change on land and slither into water; the game suffocates it on land.
- Spider spit = hold right mouse; costs half a power attack's stamina (it does about half the damage).
- Sprint: +33% (the horse's gallop) for four-legged animals, +40% elk/fox/hare, none for mammoth, horker,
  two-legged or many-legged forms; horse and were-forms keep their own.
- Taps go straight ahead for bears, ash hopper, mammoth (`taps` in `tools/build_plugin.py`).
- Albino spider dropped (its slot in the table stays, never enabled).

## Known and accepted

- The player's collision body stays human-sized in every form (vanilla behaviour; rebuilding it was judged
  too risky). Long animals' noses poke into walls; big ones fit through human gaps.
- A save once lacked powers given by console; since then, loading re-adds the power of every learned form.
- A crash at game exit (2026-10-21 09:43, SkyrimSE.exe+1193E50, UI code) was seen once; not reproduced.

## Engine findings (also in the game folder's KNOWLEDGEBASE.local.md)

- **Armor whose mesh partition names another body slot is not drawn (2026-12-03, 1.7.104).** The left Hammerfist
  (partition 60) worn in slot 52 was invisible; the same mesh with partition 52, or with a plain NiSkinInstance (no
  partitions), showed in slot 52, and the plain one in 44 too, moving normally. The armor's (ARMO) slot mask decides
  what is taken off; both ARMO and ARMA masks can be changed at runtime (SKSE) before equipping.

- **A Papyrus call to a missing function crashes the game (2026-11-26, first Nexus bug report).** The VM's static
  dispatch (`DispatchStaticCall`, ID 104802 on 1.6.1170 and 1.7.104, same code) looks the type up, then the function
  by name, and calls a virtual on the result without a null check (+0xAE `mov rax,[rcx]`). A player on 1.6.1170
  crashed on `Game.UpdateTintMaskColors` (SKSE's; their SKSE scripts missing or overwritten). Fix in 1.1.1:
  `Papyrus::Has` checks the type's function list before every call Protean makes; the dev command
  `papyrus Class.Fn` / `papyrusm Class.Fn` reports it. Read offline from the 1.7.104 exe with the format-5
  address library (header 0x60 bytes, then a dense u32 offset per ID).

- Flight/leaps: after `PlayerCharacter::Update`, set the character controller's gravity 0, state InAir,
  then `SetLinearVelocityImpl`; the engine keeps exactly what is set.
- The camera node's forward offset is ignored; distance comes from `fVanityModeMaxDist` (raised for big bodies).
- Taking the fighting controls (ControlMap kFighting) also stops some forms walking and the power key; the
  game's own attack is kept off the giant by hooking `AttackBlockHandler::CanProcess` instead.
- Giant graph: walk set chosen by `iState` (0 broken, 1 combat walk, 2 combat run set by the game).
- Some graph events need a state first: giant `combatIdleStart`; spider spit = `spitStanceStart` then
  `MLH_SpellRelease_event`; boar `attackStart_AttackRight1` and ash hopper lunges are refused for the player.
- A sound that follows the player's body is cut off when the race switch replaces the body: play it at
  the player's position instead.
- Perks with `Mod Attack Damage` reach animal attacks (+25% test perk: 5 -> 6.25).
- Bone turns made after `PlayerCharacter::Update` are overwritten by the frame's animation (only a wrist helper bone
  kept them, looking mangled); turn bones after `UpdateAnimation` (vfunc 0x7D).
- The fall loop has a fail-safe: when its clip ends without a landing the graph lands the player (a run showed every
  ~6 s of gliding with the 5.3 s clip). Keep a replacement fall clip longer than any fall.
- Animations written by PyNifly: keep them to ONE spline block (at most 256 frames). A 64 s clip of 8 blocks broke in
  game exactly where block 2 began (a 50 deg jump into a stiff pose) though PyNifly read it back fine. 10 fps is
  plenty for slow motion.
- A jump far higher than vanilla outlasts the jump animation: the graph drops out of its jump in mid-air (a run
  shows) unless `JumpFall` is sent at the top of the arc. A standing jump can also leave the controller in its
  OnGround state with nothing underneath: gravity off, sinking ~11 u/s (a "float"); set it back to InAir.
- Removing and re-adding an animation-graph event sink at a glide's start made the graph leave its fall for a moment;
  add a sink once per graph manager.
- Adding an item to an actor at its death (while it ragdolls) left a stiff body that could not be searched; add a
  heart as the body is searched (hook `TESNPC::Activate`, vfunc 0x37) instead.
- Outdoor wind loops are faint as a sound following the player; the dungeon "2D" loops are not.
- A control taken through ControlMap (Protean takes Activate in animal form) arrives in the input sink without its
  action name: match the key it is bound to (`ControlMap::GetMappedKey`), as for the giant's attack buttons.
- A load after a restart dropped the player's temporary modifiers on Health and AttackDamageMult (a save made as the
  wolf: +75 health and +0.02 gone; DamageResist +107 kept). Changing back then took the bonus off a second time
  (human maximum 25). The co-save now keeps those modifiers and puts Protean's part back (`Shift.cpp`
  RepairTemporary). Console `modav` changes the permanent modifier, not the temporary one.
- `AttackDamageMult` does multiply animal bites (5 -> 10 at x2). An elk spawned in an odd state (health -2363) took
  5 whatever the multiplier and misled the first test; check a test target's health first.
- `tai` (AI off) also stops magic effects ticking on the frozen actor: the poison did nothing until AI was back.
- A graph can refuse an idle event straight after a walk that it accepts standing (the deer's feeding): ask again
  for a moment.
- Most creatures' own eating sounds (goat chew, cow chew cud) were not heard when played at the player; the player's
  `ITMFoodEat` and `NPCWerewolfFeeding` were.
- Dev channel: numbers must rise across batches too; a script that restarted from `date +%s` each loop wrote lower
  numbers and every later command was skipped.

## Ideas not done

- Watching the mod events arrive (needs a listening script in the larger mod).
- The user's own MO2 install still has the dev channel on (`[Dev] Commands=1`); the release zip has it off.
- A quest NPC can still start a conversation with an animal (force greet: the woman who starts the Mistwatch quest
  talked to the deer, 2026-10-24). Closing dialogue in animal form is an idea; check how the game retries a force
  greet first.
- Eating a plant briefly shows the ingredient "added" message before Protean takes it back.

## Perk tree work (branch `skill-tree`, 2026-10-22)

Spec: `docs/protean-perk-spec.md`. Changes to Protean itself, all tested live unless noted:
- Health keeps its percentage across a change (both ways, never below 1%); bonus = `Protean_HealthBonusPct` (0.25)
  x own max + `Protean_HealthGapShare` (0.25) x how far the animal's health exceeds it. Revert warning (except
  flying), danger line and top-up healing removed. A revert sets health first, so it never passes through zero
  (the engine killed the player mid-fight otherwise).
- Gear put back after a revert no longer carries the prevent-removal lock.
- Evolution points (`src/Evolve.cpp`): a running count of feedings; perk points cost 1, 1, 2, 2, 3, 3... (totals 1, 2, 4,
  6, 9, 12...; 2026-10-25, was 1, 2, 3...); the 1st/3rd/5th/10th/15th/20th heart of a kind give points; 5 kill boosts at
  once give one a fight; named faces will add perk points directly. **[Replaced 2026-10-28:** perk points cost 1, 2,
  3...; every consumed body gives evolution points by its size; hearts and fight points are gone; 21 renowned people
  give a perk point each. See FACTS section 5.**]**
- Perk tree via Custom Skills Framework (user installs it): `data/SKSE/Plugins/CustomSkills/Protean.json` from the
  PERKS table in `tools/build_plugin.py`; points in `Protean_PerkPoints`; the Evolution power opens it. All 18 perks
  are placed **[now 21 perks, all built, no placeholders]**; Unbound Form, Keen, Rending Claws and Tendril work (Unbound Form: Instinct, disease immunity, kill boost +15% stamina regen per kill for 90 s,
  stacking); placeholders are taken back when the menu closes. Changing form costs 15 stamina.
- Rending Claws: done and tested in game (damage follows the stamina bar, 5 stamina a swing, werewolf hit
  sounds, claw animations in either hand via OAR). See `src/Claws.cpp`, `tools/build_claws.py`,
  `tools/build_claw_anims.py` (claw animations from the game archive).
- Tendril: done and tested in game. The perk teaches a spell for either hand (the user preferred the casting
  motion to an inventory item). 25 stamina and a 3 s cooldown; a miss gives both back. A hit yanks light
  targets in (negative `KnockExplosion`, force 15) or hauls the player to Large/Extra Large races. The throw
  sound (vampire lord swipe) is played by Protean at the cast: as the projectile's sound it came late. The
  extra blood art on a hit showed nothing in game (three tried) and was left as it is. See `src/Tendril.cpp`,
  `tools/build_tendril.py`; dev `tendril`, `tendrilproj`, `tendrilthrow`, `tendrilblood`, `tendrilimpact`.
- Keen: done and tested in game. Favorites (Q) works in animal form like the Vampire Lord's (tested: the game shows
  the Vampire Lord list because of the race alone), listing Revert Form and the three senses. Protean wraps the menu's
  creator and message handler, lends the animal's race and a runtime list to the `VampireRace`/`VampireSpells`
  default objects while they run, frees the Favorites key like Esc and gives the menu controls back while it is open
  (without that the menu froze). Detect Life/Dead glow on the creatures, not the player, so they are 2 s pulses
  Protean repeats each second while on (a day-long cast left glows that nothing could clear). See `src/Keen.cpp`.

- Predator's Rush and Prey's Flight: done and tested in game (2026-10-24); see the spec and `src/Rush.cpp`,
  `src/Flight.cpp`. Dev: `glidediag <frames>` (per-frame pose probe), `glidepose`, `glidearm`, `glidefx`,
  `glidesound <SNDR> [volume] [layers]`, `glidesteer`, `slamsound`, `slamshake`.
- Survivor, Predator, Subtle Carapace: done and tested in game (2026-10-24), numbers agreed as starting points for
  the user's playtest (Survivor 50/75%; Predator +2%/level to double, rank 2 poison 5 + 0.3/level a second for 5 s;
  Carapace 50 + 4/level, rank 2 100 + 7/level, animal form or no body armor). Survivor 2 feeding in `src/Feed.cpp`
  (diets in `DIET`, `tools/build_plugin.py`), Carapace in `src/Carapace.cpp`, Predator in `src/Predator.cpp`.
  Co-save v15 (carapaceApplied, eaten, savedTemp).

Live-testing notes: DevBench calls take ~1.5 s (time samples by wall clock). `devbench-cli.sh call CustomSkills
DebugReload '[]'` reloads the tree after copying the json. Moving cells (`coc`) right after a death reload crashed the
game twice (render code, Protean not in the stack).

## 2026-11-14
- Survivor 2: arrive at 100% health, whole surplus of tougher animals added. Apex (damage floor, kin, Call) built; Call's summon untested.
- Bug found and fixed (f5f6543): taking a stolen face off forgave the bounty but left the game's witness record, so witnesses (Alva, Brutius in Morthal) kept attacking. `ForgiveSince` now also calls `PlayerPayCrimeGold(false,false)` on the faction and restores the earlier bounty. Verified live by the user with a new crime.
- Logging: the previous session's log is kept as `Protean.1.log`; every load logs the Protean factions and who is hostile 3 s later.
- Apex verified by the user (kin, damage floor, Call incl. caves).
- **Perk tree constellation (user-verified):** seven smooth tentacles, three great ones for the branches, curls inward, no
  suckers. Drawn in Blender from hand-placed curves (`art/constellation/draw_tentacles.py`, render `lines.png`);
  `tools/build_constellation.py` makes the glow texture and Protean's own skydome: the vampire-lord skydome with
  `cImage00` (the picture CSF shows at `Point00`, was the werewolf) re-pathed to ours, turned 40 degrees upright and
  scaled 0.55 so the tentacles gather at the root star. `tools/fit_constellation.py` holds the hand-placed star
  positions (drawing units) and the screen mappings measured from the user's screenshots; `build_plugin.py` takes the
  node coordinates from it, and it draws `build/constellation_mock.png`. User tweaks: Apex touching the tall thin
  tentacle; siblings fanned so no line runs through another star.
- **Perk texts:** the menu shows only ~300 characters of a description: keep them under 280. "In human form" (works in
  a stolen face) replaced "your own form" on Inconspicuous, Assassin, Predator's Rush, Devastator.
- **Subtle Carapace natural armor:** the old list plus Shrouded (all), Thieves Guild, Guild Master's, Linwe's, Morag
  Tong, Forsworn/Old Gods (user: not the metal-studded leather-tempered sets such as the hold guards').
- **Stamina never slowed** from Unbound Form (user's core design: spend and refill, faster with every kill): the combat
  slowdown (`fCombatStaminaRegenRateMult`) is cancelled by a temporary StaminaRateMult modifier (co-save 28), and the
  recovery pause is held at zero. Measured in a fight: 11.7/s = full speed. Dials `Protean_StaminaNoCombatSlow`,
  `Protean_StaminaNoRegenDelay`.
- **Public identity:** the author is **NiamosStyle**; history rewritten so no real name, email or time zone remains;
  repo `github.com/NiamosStyle/ProteanSkyrimMod` (private until the Nexus release; merge `skill-tree` into `main` first).
  Never put a Windows user path or personal detail in tracked files.

## 2026-11-14/15: sleeves, Tendril sleeve, Strange Mound (all user-verified in game unless noted)
- **Tendril sleeve** (`art/tendril/`, `tools/build_tendril_sleeve.py`): flesh, cords, shoulder tentacles and a bone
  harpoon. Shown only while the Tendril is fully drawn (user: a sleeve left on when sheathed was "too incongruent");
  3rd person shows the palm harpoon. The "Rest" pieces/records (harpoon along the fingers) are unused but KEPT (user).
  1st person: the spike runs through the 1st-person MagicNode (`tools/measure_magic_node.py`); the right spike is turned
  16 deg (`THROW_*` in `make_parts_t.py`, measured live at sgtm 0.1 by `tools/measure_aim_live.py watch B`) because the
  right throw animation is not the mirrored left. Sleeve pieces have an empty 1st-person model (`Sleeve_None.nif`):
  the game draws slot 61 in 1st person.
- **Draw/sheathe sound** for every sleeve and the claws: `NPCKillStabIn` / `NPCKillStabOut` (user: "perfect");
  dev `drawsound` / `sheathesound`. **Grow**: each new skinned Protean piece grows from 15% to full over 0.6 s on a
  draw, by scaling its skin-to-bone transforms (`Blade::UpdateGrow`); dev `growtest [s]`.
- **Strange Mound** (the way into Protean): a heap of burnt flesh in Helgen's ruins at (18224.8, -77421.0, 8335.4)
  angle 0.286. "Search" it: Miraak tentacle-stab sound, Dawnguard blood burst + 10 blood splatters, the mound casts
  the Strange Infection poison at the player (real hit, so they cry out), the shapeshift shadow (WerewolfTrans02FXS),
  then `Evolve::Infect` (a free point spent on Unbound Form); it shrivels and is deleted. Placed at runtime by
  `src/Mound.cpp` (no cell edit) when a player without Protean comes within 8000 units and MQ101 is not running.
  Model `tools/build_mound.py` (box collision; needs BSX 130), art `art/mound/`. Co-save 29 (ref, used).
  Dev `moundhere [spot]`, `moundreset`. Verified with a new character (Realm of Lorkhan start).
  **Open:** gate on Helgen's ruins being enabled instead of MQ101 (safety for untested alternate starts) - recommended,
  not done.
- **Assassin fix**: Very Aggressive (2) no longer counts as "attacks on sight" for a friend/ally (a stolen face's
  people): bandits passing a bandit-faced player now take x10 (verified).
- **Textures**: Fist/Shell shrunk to 2048; release zip ~71 MB. `tools/package.py` now packs every Protean mesh/texture.
- **Privacy**: `.blend` files are zstd-compressed and hid `C:\Users\<account>` paths; `tools/blend_privacy.py`
  cleans/scans them. HEAD versions clean; OLD .blend versions in git history still hold it - rewrite history before
  the repo goes public (needs the user's OK + force push).
- Perk pace: the user is at Protean 26 / character 16 with the tree full; left as is for now (may tune animal
  evolution points later).
- **Equip Enchantment Fix dropped from the requirements** (2026-11-15, the user's decision): tested with it off -
  six enchanted worn items (Shrouded set, Amulet of Arkay, Silver-Blood ring) all kept every effect through a
  transform + change back, and through a save made in animal form loaded from the main menu, then changed back.
  The README now names it as the fix to install **if** anyone sees an enchantment missing after changing back
  (Protean re-equips by code in `Shift::RestoreGear`, the path where the engine is known to drop enchantments).
  If such a report ever comes in, point them to it first.

## 2026-11-19: face drift and the true face

- Mercer's war paint/eyeliner/dirt had drifted. Save scan (ReSaver `changeform 0x14`, tint table at the end of the
  player ACHR's unparsed tail, see KNOWLEDGEBASE.local.md): head parts and sliders never drifted; colour layers drifted
  at Save33 (10-27) and Save58 (11-15), both after saves made in a stolen face. Cause in code: TakeOff restored own
  colour layers with a type+position fallback; after loading a stolen-face save the list had 33 masks (one mislabelled)
  so layers landed on the wrong slots, and the next put-on copied the wrong face as "own".
- Fixes: exact-texture restore (ef3613f, 6f1f7b8: mask lists via GetPlayerRuntimeData - a hard-coded 1.6 offset
  crashed on 1.7.104); the true face (d5818dd, co-save v30), user's design. Mercer repaired from a Save1 dump and his
  true face set from Save1 (user's choice).
- ROOT CAUSE (found by the round-trip test): the game builds the player's colour-mask list only at chargen and on
  load (from race-asset numbers); a race/sex change keeps the old list. A save made in a female stolen face loads
  with the female list, and taking it off left a male player on it. Fix f619d29: RebuildMasks() makes the list the
  look's race+sex asset list before painting (main thread only). Round trip VERIFIED by the user 2026-11-19 (female
  Redguard face: 33 -> 31 -> 34 masks, all 34 own layers painted, truecheck unchanged). Female player wearing a male
  face also VERIFIED (Meiya, Wood Elf: 34 -> 30 masks, all 30 painted; her true face matches her character-creation
  save exactly; truecheck unchanged).

## 2026-11-19: Apex kin aura, Shield arrows

- Forsworn ignored Mercer: Apex had put the player in every animal's faction, and those factions are friends of
  people and monsters (Goat: Forsworn; Skeever and Spider: draugr, Falmer, skeletons, vampires; Chaurus: Falmer,
  hagravens; Troll: hagravens; Wolf: vampires). Found with dev `whyfriendly <ref>`. User chose an invisible calm aura
  (c802a54, 0e30d58): spell xxA3A / effect xxA39, globals xxA3B range, xxA3C forget seconds; old faction kin taken off
  once (co-save 31). First build killed every animal it touched: the Calm's actor value was None (-1); it must be
  Aggression like every vanilla Calm. The game reports the calm as a hit by the player, so the aura's own hit tracker
  skips its spell. A safety switch turns the aura off if an animal dies within 2 s of a calm. Verified: animals live
  and ignore the player; Forsworn hostile again.
- Shield: arrows never reached the melee-only patch, and the game never counts an arrow blocked (vanilla blocks arrows
  by the shield model's collision; ours has none). Patch now on all 8 calls of the apply-hit function (+6CA640) and a
  Protean rule blocks bows/crossbows within Protean_ShieldWardAngle. Each arrow passes twice (+6CD798, then +66A35D,
  same HitData); b9d5102 stops the second charge (recheck: 5 Stamina per arrow).

## 2026-12-03: arm pieces no longer take off the player's clothes (bug report, 1.7.104)

- Report: "Hammerfist makes their clothes come off if they use both Hammerfists at once". Cause: every arm piece is
  hidden armor in a fixed spare body slot (Hammerfist 56/60, claws 59/58, Blade 57, Shield 54, Tendril 48/61), and mod
  outfits use those same slots; the game takes off whatever shares a slot, and the per-frame check then took off
  anything the player put back on. Reproduced with vanilla only: SKSE `Armor.AddSlotToMask` (memory only) put slot 60
  on the worn Shrouded Armor; drawing both Hammerfists took it off and it stayed off.
- User's choice (option B, over a slot setting players would not understand, or hanging the 3rd-person models on the
  skeleton): `src/Wear.cpp` puts each piece in its own slot when nothing worn uses it, else in the first spare slot
  (44-61, not 50/51) that nothing uses, by setting the ARMO and ARMA slot masks at runtime just before it goes on. A
  piece the player's new gear pushes off goes back on in another slot the next frame, with no grow or sound. Both are
  logged ("slot 56 is worn by '...': goes on in slot 44"); if every spare slot is worn it keeps its own and warns.
- Needed for that: the 20 3rd-person arm meshes carry no body-slot partition (`tools/unslot_meshes.py`, run by every
  arm build script), and the six non-Tendril arm addons have an empty 1st-person model as the Tendril's had (the game
  draws slot 61 in 1st person; a piece moved there would show twice).
- VERIFIED 2026-12-03 on 1.7.104 (user): armor with slots 56+60 stays on with both fists showing (44, 45); re-equipping
  the armor with 44 added while drawn moved the right fist to 46, no sound; then armor blocking 48/54/57/58/59/61 too:
  claws, Blade, Shield and Tendril all moved, armor stayed on, 3rd and 1st person right. 1.6.1170 copy
  VERIFIED too (user, 21:44): Scaled Armor given 56+60, both fists drawn, armor on, fists in 44/45.
- Guards added after a review of what could go wrong (user: "add both guards"), all VERIFIED 2026-12-03 unless noted:
  - Slots the body itself fills (the skin's models, where body mods hang parts, often 52) count as used, and 52 is the
    last spare tried. Test: skin addons given slot 44 in memory, armor 56+60: fists went to 45 and 46.
  - A piece the game refuses is tried 5 times, then left off with one warning until next put away (NOT tested: nothing
    known makes the game refuse one).
  - After a load each worn piece is checked once (`Wear::OnGameLoaded`, `Crowded`): moved slots are not saved, so a save
    made with the fists moved loaded them back in 56/60 beside the armor using those slots, and NEITHER fist was drawn
    (seen before the fix). Now they are taken off and put on in a free slot, quietly. Test (a fresh launch imitated in
    one session: fists drawn in 44/45, quicksave, their records set back to 56/60, quickload): both fists showed,
    log "after the load it shares slot 56 with 'Shrouded Armor': moved".
- Also verified: a normal session (no clash) keeps every piece in its own slot; changing into an animal with the moved
  fists drawn and back: armor back on, the two expected "no longer in the inventory" warnings only.
- Seen while testing, NOT from this change (already in the earlier session's log, same DLL): repeated "colour masks:
  the game keeps an overlay list now (RaceMenu?)" warnings, and once a block of "colour mask ... was labelled type 0:
  set back" on changing into an animal (src/Face.cpp RebuildMasks). Worth a look separately.
