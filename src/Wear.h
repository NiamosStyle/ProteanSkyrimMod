// Protean - a shapeshifter mod for Skyrim SE
// Copyright (C) 2026 NiamosStyle
//
// This program is free software: you can redistribute it and/or modify it under the terms of the GNU General
// Public License as published by the Free Software Foundation, either version 3 of the License, or (at your
// option) any later version. It is distributed WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the LICENSE file or <https://www.gnu.org/licenses/>.

#pragma once

namespace protean::Wear
{
	// The pieces Protean puts on the player's arms (claws, the Hammerfist arms, the Blade, Shield and Tendril sleeves)
	// are hidden armor, and armor takes off whatever else is worn in its body slot. A bug report (2026-12-03: an
	// outfit came off with both Hammerfists drawn) showed mod outfits use the same spare slots. So each piece goes on
	// in its own slot only when nothing else is worn there; otherwise in the first spare slot (44 to 61) nothing uses.
	// The player's clothes always stay on, and a piece moves again if the player puts on something in its slot.
	// Slots the body itself fills (the skin's models: body mods hang parts there, often in 52) count as used, and 52
	// is the last spare tried. A piece the game will not put on is tried 5 times, then left off with a warning.
	// The 3rd-person models carry no body-slot partition (tools/unslot_meshes.py), which is what lets them show
	// in any slot: a model whose partition names another slot is not drawn (measured 2026-12-03, 1.7.104).

	enum class Change
	{
		kNone,   // nothing to do
		kOn,     // put on (it grows)
		kMoved,  // put on again in another slot after something the player wore took its place (no grow)
		kOff,    // taken off (it goes back)
	};

	// after a save loads: each piece worn is checked once more, since a moved slot is not saved (src/Wear.cpp Crowded)
	void OnGameLoaded();

	// puts a_piece on (a_want) or takes it off and out of the inventory; every frame is fine
	Change Set(RE::PlayerCharacter* a_p, RE::TESObjectARMO* a_piece, bool a_want, const char* a_tag);
}
