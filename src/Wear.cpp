// Protean - a shapeshifter mod for Skyrim SE
// Copyright (C) 2026 NiamosStyle
//
// This program is free software: you can redistribute it and/or modify it under the terms of the GNU General
// Public License as published by the Free Software Foundation, either version 3 of the License, or (at your
// option) any later version. It is distributed WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the LICENSE file or <https://www.gnu.org/licenses/>.

#include "Wear.h"

namespace protean::Wear
{
	namespace
	{
		using Slot = RE::BGSBipedObjectForm::BipedObjectSlot;

		// the spare body slots: vanilla gear keeps to 30-43; 50 and 51 are the game's own, for a head cut off. 52 last:
		// body mods often hang a part of the body itself there (in the skin, which no worn item shows)
		constexpr int kSpare[] = { 44, 45, 46, 47, 48, 49, 53, 54, 55, 56, 57, 58, 59, 60, 61, 52 };
		// a piece the game will not put on (still off right after equipping) is tried this often, then left off with a
		// warning until it is next taken off, so a refusal cannot equip it again every frame
		constexpr int kTries = 5;

		std::map<RE::FormID, std::uint32_t> g_home;   // each piece's slot in Protean.esp, taken before it is ever moved
		std::set<RE::FormID>                g_on;     // pieces put on and not yet taken off
		std::map<RE::FormID, int>           g_tries;  // puts-on in a row that did not take
		std::set<RE::FormID>                g_seen;   // pieces checked since the last load

		constexpr std::uint32_t Bit(int a_slot) { return 1u << (a_slot - 30); }

		int Number(std::uint32_t a_bit) { return a_bit ? 30 + std::countr_zero(a_bit) : 0; }

		std::uint32_t Mask(const RE::TESObjectARMO* a_piece) { return std::to_underlying(a_piece->GetSlotMask().get()); }

		std::uint32_t Home(const RE::TESObjectARMO* a_piece)
		{
			return g_home.try_emplace(a_piece->GetFormID(), Mask(a_piece)).first->second;
		}

		RE::TESObjectARMO* WornIn(RE::PlayerCharacter* a_p, std::uint32_t a_bit) { return a_p->GetWornArmor(static_cast<Slot>(a_bit)); }

		bool IsOn(RE::PlayerCharacter* a_p, RE::TESObjectARMO* a_piece)
		{
			const auto mask = Mask(a_piece);
			return mask && WornIn(a_p, mask) == a_piece;
		}

		// the slots the body itself fills for the player's race (its skin's models): a body mod's added parts
		std::uint32_t SkinMask(RE::PlayerCharacter* a_p)
		{
			std::uint32_t mask = 0;
			auto*         skin = a_p->GetSkin();
			auto*         race = a_p->GetRace();
			if (skin) {
				for (auto* addon : skin->armorAddons) {
					if (addon && (!race || addon->IsValidRace(race))) {
						mask |= std::to_underlying(addon->GetSlotMask().get());
					}
				}
			}
			return mask;
		}

		bool Free(RE::PlayerCharacter* a_p, RE::TESObjectARMO* a_piece, std::uint32_t a_bit, std::uint32_t a_skin)
		{
			auto* worn = WornIn(a_p, a_bit);
			return (!worn || worn == a_piece) && !(a_skin & a_bit);
		}

		// another worn item (or the body) in the piece's slot: after a load. Moved slots are not saved, so a save made with
		// a piece moved loads with the piece back in its own slot beside the outfit that uses it, and neither is drawn
		// (both Hammerfists invisible, 2026-12-03). The game sorts this out when something is put on, not on a load.
		RE::TESObjectARMO* Crowded(RE::PlayerCharacter* a_p, RE::TESObjectARMO* a_piece, std::uint32_t a_skin)
		{
			const auto mask = Mask(a_piece);
			RE::TESObjectARMO* other = nullptr;
			const auto inv = a_p->GetInventory([](RE::TESBoundObject& a_obj) { return a_obj.IsArmor(); });
			for (const auto& [obj, data] : inv) {
				auto* armor = obj ? obj->As<RE::TESObjectARMO>() : nullptr;
				if (armor && armor != a_piece && data.second && data.second->IsWorn() && (Mask(armor) & mask)) {
					other = armor;
					break;
				}
			}
			return other ? other : (a_skin & mask) ? a_p->GetSkin() : nullptr;
		}

		const char* Name(RE::TESObjectARMO* a_armor) { return a_armor ? a_armor->GetName() : ""; }

		// the piece and its models into one slot (only while it is off: the game reads the slot as it puts it on)
		void Move(RE::TESObjectARMO* a_piece, std::uint32_t a_bit)
		{
			a_piece->SetSlotMask(static_cast<Slot>(a_bit));
			for (auto* addon : a_piece->armorAddons) {
				if (addon) {
					addon->SetSlotMask(static_cast<Slot>(a_bit));
				}
			}
		}

		std::int32_t Count(RE::PlayerCharacter* a_p, RE::TESBoundObject* a_item)
		{
			const auto counts = a_p->GetInventoryCounts([a_item](RE::TESBoundObject& a_obj) { return &a_obj == a_item; });
			const auto it = counts.find(a_item);
			return it != counts.end() ? it->second : 0;
		}
	}

	void OnGameLoaded()
	{
		g_on.clear();
		g_tries.clear();
		g_seen.clear();
	}

	Change Set(RE::PlayerCharacter* a_p, RE::TESObjectARMO* a_piece, bool a_want, const char* a_tag)
	{
		if (!a_p || !a_piece) {
			return Change::kNone;
		}
		const auto id = a_piece->GetFormID();
		const auto home = Home(a_piece);
		auto*      mgr = RE::ActorEquipManager::GetSingleton();
		if (!a_want) {
			auto change = Change::kNone;
			if (IsOn(a_p, a_piece)) {
				mgr->UnequipObject(a_p, a_piece, nullptr, 1, nullptr, false, true, false, true);
				change = Change::kOff;
			}
			g_on.erase(id);
			g_tries.erase(id);
			if (const auto n = Count(a_p, a_piece); n > 0) {
				a_p->RemoveItem(a_piece, n, RE::ITEM_REMOVE_REASON::kRemove, nullptr, nullptr);
			}
			return change;
		}
		std::uint32_t avoid = 0;  // the slot it was crowded out of, if the game takes it off a frame late
		if (IsOn(a_p, a_piece)) {
			auto* other = g_seen.insert(id).second ? Crowded(a_p, a_piece, SkinMask(a_p)) : nullptr;
			if (!other) {
				g_on.insert(id);
				g_tries.erase(id);
				return Change::kNone;
			}
			// off, and on again in a free slot below, quietly (it was already out)
			logger::info("{}: after the load it shares slot {} with '{}': moved", a_tag, Number(Mask(a_piece)), Name(other));
			mgr->UnequipObject(a_p, a_piece, nullptr, 1, nullptr, false, true, false, true);
			g_on.insert(id);
			avoid = Mask(a_piece);
		}
		if (const int tries = ++g_tries[id]; tries > kTries) {
			if (tries == kTries + 1) {
				logger::warn("{}: the game did not put it on {} times in a row: left off until it is next put away", a_tag, kTries);
			}
			return Change::kNone;
		}
		// its own slot if nothing is worn there, else the first spare one nothing uses
		const auto    skin = SkinMask(a_p) | avoid;
		std::uint32_t bit = 0;
		if (Free(a_p, a_piece, home, skin)) {
			bit = home;
		} else {
			for (const int s : kSpare) {
				if (Free(a_p, a_piece, Bit(s), skin)) {
					bit = Bit(s);
					break;
				}
			}
			if (bit) {
				auto* holder = WornIn(a_p, home);
				logger::info("{}: slot {} is {}: goes on in slot {}", a_tag, Number(home),
					holder ? fmt::format("worn by '{}'", Name(holder)) : std::string("part of the body (skin)"), Number(bit));
			} else {
				bit = home;
				auto* holder = WornIn(a_p, home);
				logger::warn("{}: every spare body slot is in use: in slot {} it {}", a_tag, Number(home),
					holder ? fmt::format("takes off '{}'", Name(holder)) : std::string("hides that part of the body (skin)"));
			}
		}
		if (Mask(a_piece) != bit) {
			Move(a_piece, bit);
		}
		if (Count(a_p, a_piece) == 0) {
			a_p->AddObjectToContainer(a_piece, nullptr, 1, nullptr);
		}
		// no prevent-removal lock (see Shift::RestoreGear): unequipping the weapon takes the piece off
		mgr->EquipObject(a_p, a_piece, nullptr, 1, nullptr, false, false, false, true);
		return g_on.insert(id).second ? Change::kOn : Change::kMoved;
	}
}
