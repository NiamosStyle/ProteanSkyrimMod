// Protean - a shapeshifter mod for Skyrim SE
// Copyright (C) 2026 NiamosStyle
//
// This program is free software: you can redistribute it and/or modify it under the terms of the GNU General
// Public License as published by the Free Software Foundation, either version 3 of the License, or (at your
// option) any later version. It is distributed WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the LICENSE file or <https://www.gnu.org/licenses/>.

#pragma once

namespace protean
{
	// A piece of gear that was worn when the player transformed, so it can be put back exactly.
	struct WornItem
	{
		RE::FormID    base{ 0 };
		std::uint16_t uniqueId{ 0 };  // ExtraUniqueID of the exact stack (enchanted / tempered items), 0 = none
		bool          left{ false };
	};

	// Everything that must survive a save and load. Stored in the SKSE co-save (Protean.skse), so
	// removing the mod leaves no trace in the save proper beyond what the engine itself changed.
	struct State
	{
		std::set<std::string> known;   // creature ids whose form the player has learned (consumed; a heart until 2026-10-28)
		std::string           active;  // creature id the player is currently transformed into, or empty

		// Saved at the moment of transforming, used to revert.
		RE::FormID                realRace{ 0 };
		float                     healthBonus{ 0.0f };
		std::vector<WornItem>     worn;
		RE::FormID                leftHand{ 0 };   // spell equipped in the left hand
		RE::FormID                rightHand{ 0 };  // spell equipped in the right hand
		RE::FormID                power{ 0 };      // equipped shout or power
		std::vector<RE::FormID>   addedFactions;   // factions the player joined (not ones they were already in)
		std::vector<RE::FormID>   witnesses;       // who saw the transformation
		std::vector<RE::FormID>   hostileWitnesses;  // the witnesses that were hostile, now in Protean_WitnessFaction
		RE::FormID                bodySkin{ 0 };     // the player's own record skin and height while an animal's are worn
		float                     bodyHeight{ 0.0f };  // 0 = the animal's body is not on
		float                     sprintBoost{ 0.0f };  // SpeedMult the sprint has added now (taken off again on load)
		float                     armorBonus{ 0.0f };   // DamageResist added at the change (Protean_ArmorBonus then)
		float                     damageBonus{ 0.0f };  // AttackDamageMult added at the change (Protean_DamageMult - 1)

		// Phase 2: the move on each mouse button, per animal: creature id -> (LMB event, RMB event); empty = default attacks.
		std::map<std::string, std::pair<std::string, std::string>> moves;

		// Corpses that had their heart added (hearts were dropped 2026-10-28; still read from old saves).
		std::set<RE::FormID> looted;

		// Crime gold (per crime faction) when the player turned into an animal; anything gained as the animal is
		// forgiven on turning back if nobody saw the change.
		struct CrimeSnap
		{
			RE::FormID   faction{ 0 };
			std::int32_t violent{ 0 };
			std::int32_t nonViolent{ 0 };
		};
		std::vector<CrimeSnap> crime;
		std::vector<CrimeSnap> faceCrime;  // the bounties when the stolen face went on
		bool                   faceCrimeTaken{ false };  // faceCrime holds a snapshot (a save from before it: none)
		bool                   regenOn{ false };         // Regeneration switched on
		std::map<std::string, float> dialDefaults;       // Protean.esp's dial values when saved (Registry::SettleDials)
		std::map<std::string, std::uint32_t> consumed;   // bodies consumed per kind: creature id, "people" or "other"
		bool                   consumeWarned{ false };   // the first-time warning was shown
		bool                   consumeLoot{ false };     // the Protean page's "Take the loot when consuming"
		bool                   consumeAsk{ true };       // the Protean page's "Ask first" (Loot / Consume / Cancel, own form)
		bool                   stealthLoot{ true };      // the Protean page's "Stealth Consume takes the loot"
		std::int8_t            consumeWear{ -1 };        // the page's "Wear the face ...": -1 none chosen ([Face] WearOnConsume), 0/1 (co-save 32)
		float                  carapaceMagicApplied{ 0.0f };  // MagicResist Subtle Carapace added now (co-save 27)
		std::set<std::string>  renowned;                 // renowned people consumed (Registry::Renowned's matches)
		std::set<RE::FormID>   consumedBodies;           // consumed bodies a plugin placed: the game turns some back on at a load (co-save 33)

		// Face stealing. The face of the last corpse copied is "banked" (one at a time) and can be put on and
		// taken off with the Stolen Face power. The player's own look is kept here while a stolen one is worn.
		RE::FormID              bankedNpc{ 0 };  // base NPC of the banked face, 0 = none
		bool                    disguised{ false };
		RE::FormID              ownRace{ 0 };    // the player's own race
		bool                    ownFemale{ false };
		float                   ownHeight{ 1.0f };
		float                   ownWeight{ 0.0f };
		std::uint8_t            ownTint[3]{ 0, 0, 0 };
		RE::FormID              ownFaceNpc{ 0 };  // the player's faceNPC pointer (normally none)
		std::vector<RE::FormID> disguiseFactions;  // factions joined with the stolen face
		std::vector<RE::FormID> exposed;           // who saw the theft; now in Protean_ExposedFaction

		// A full appearance: everything the game needs to build a face and body. Kept for the stolen face (bank) and
		// for the player's own look while a stolen one is worn, so neither needs the original NPC after a load.
		struct Tint
		{
			std::uint8_t type{ 0 };   // RE::TintMask::Type
			std::uint8_t index{ 0 };  // nth mask of that type
			std::uint8_t rgba[4]{ 0, 0, 0, 0 };
			float        alpha{ 0.0f };
			std::string  texture;     // mask texture path, matched first
		};
		struct Look
		{
			bool                         valid{ false };
			RE::FormID                   race{ 0 };
			bool                         female{ false };
			float                        height{ 1.0f };
			float                        weight{ 0.0f };
			std::uint8_t                 body[3]{ 0, 0, 0 };  // body tint colour
			RE::FormID                   hairColor{ 0 };
			RE::FormID                   faceDetails{ 0 };
			RE::FormID                   skin{ 0 };     // NPC skin (0 = the race's)
			RE::FormID                   faceNpc{ 0 };  // use this NPC's finished face files (0 = build the face from the data)
			std::vector<RE::FormID>      headParts;
			std::array<float, 19>        morphs{};
			std::array<std::int32_t, 4>  presets{};
			bool                         hasFaceData{ false };
			std::vector<Tint>            tints;
		};
		Look own;   // the player's own look, valid while disguised
		Look bank;  // the stolen look
		Look          truth;        // the true face (src/Face.cpp; co-save 30)
		std::uint32_t truthId{ 0 };  // names its file: <name>-<id>.txt
		bool          apexFactionsCleared{ false };  // Apex's old faction kin taken off this character (co-save 31)

		// Evolution points and the perks (src/Evolve.cpp). The count only goes up; perk points are worked out from it.
		std::uint32_t                        evoTotal{ 0 };
		std::uint32_t                        facePoints{ 0 };  // perk points given directly (renowned victims, the dev channel)
		std::map<std::string, std::uint32_t> feeds;            // creature id -> hearts eaten (until 2026-10-28; kept)
		std::vector<float>                   boosts;           // biomass boost stacks: seconds left on each
		float                                boostApplied{ 0.0f };    // StaminaRateMult added now
		float                                staminaCombatApplied{ 0.0f };  // StaminaRateMult cancelling the combat slowdown now (co-save 28)
		float                                diseaseApplied{ 0.0f };  // ResistDisease added now
		float                                rushApplied{ 0.0f };     // SpeedMult Predator's Rush added now
		float                                carapaceApplied{ 0.0f };  // DamageResist Subtle Carapace added now
		std::set<RE::FormID>                 eaten;                    // bodies already eaten (Survivor 2)
		bool                                 comboSpent{ false };      // unused since 2026-10-28 (the kill-boost point is gone)
		float                                stalkerNoiseApplied{ 0.0f };  // MovementNoiseMult Stalker's fade took off now
		std::vector<std::pair<RE::FormID, float>> provoked;  // animals frenzied for biting back, and their own Aggression
		float                                inconspicuousApplied{ 0.0f };  // Sneak Inconspicuous added now
		RE::FormID                           infected{ 0 };            // the one person infected (0 = none)
		float                                infectedUntil{ 0.0f };    // game days passed when it runs its course
		float                                infectedAssistance{ 0.0f };  // their own Assistance and Confidence, put back
		float                                infectedConfidence{ 0.0f };
		RE::FormID                           moundRef{ 0 };      // the Strange Mound placed in Helgen (co-save 29), 0 = none
		bool                                 moundUsed{ false };  // it has been searched: it is gone and never comes back
		// The temporary modifiers of the actor values Protean changes (kTempChecked), as they were at the save. A load
		// lost some of them (2026-10-24: the health bonus and AttackDamageMult were gone after a load as the wolf,
		// DamageResist was kept); Shift::OnGameLoaded puts back Protean's part when exactly that much is missing.
		std::vector<std::pair<std::uint32_t, float>> savedTemp;

		static State& Get();
		void          Reset();
	};

	// the actor values whose temporary modifier Protean changes, checked after a load
	inline constexpr RE::ActorValue kTempChecked[] = { RE::ActorValue::kHealth, RE::ActorValue::kAttackDamageMult,
		RE::ActorValue::kDamageResist, RE::ActorValue::kSpeedMult, RE::ActorValue::kStaminaRateMult,
		RE::ActorValue::kResistDisease, RE::ActorValue::kWaterBreathing, RE::ActorValue::kMovementNoiseMult, RE::ActorValue::kSneak,
		RE::ActorValue::kResistMagic };

	namespace Persist
	{
		void Install();  // registers the co-save callbacks
	}
}
