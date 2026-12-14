/*
    This file is part of Solo Melee Combo.
    Solo Melee Combo is free software: you can redistribute it
    and/or modify it under the terms of the GNU General Public License
    as published by the Free Software Foundation, either version 3 of
    the License, or (at your option) any later version.
    Solo Melee Combo is distributed in the hope that it will
    be useful, but WITHOUT ANY WARRANTY; without even the implied
    warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
    See the GNU General Public License for more details.
    You should have received a copy of the GNU General Public License
    along with Solo Melee Combo. If not, see <https://www.gnu.org/licenses/>.
*/

// Solo Melee Combo: the player who starts a melee combo on a Majini can continue it on their own, without a partner.
//
// In the game, when a player's melee staggers a Majini into a combo state, the enemy's brain (uEmIntel10/20/22,
// vfunc 35 SelectDamageAction) marks that player in uEnemy::ActionFlags (bit 1 << (player + 1)); the damage action
// that follows offers the combo prompt to every player except the marked one (RE/Game/Melee.h). This plugin hooks
// that vfunc in the three brains and clears the mark right after it, so the prompt goes to everyone, the starter
// included. The partner (AI or human) can still take it too. Toggle in Play Game > Special Settings > Mods.

#include <RE/RE5.h>
#include <MTFE/MTFE.h>

#include <array>
#include <cstdint>
#include <utility>

namespace
{
    constexpr std::size_t kIntelCount = std::size(RE::Melee::kComboIntelVTables);

    MTFE::Menu::Control EnabledToggle;
    std::array<std::uintptr_t, kIntelCount> Originals{};

    RE::uEnemy* EnemyOf(void* Intel)
    {
        return *reinterpret_cast<RE::uEnemy**>(reinterpret_cast<std::uintptr_t>(Intel) + RE::Melee::kIntelEnemy);
    }

    template <std::size_t Index>
    std::int32_t __fastcall SelectDamageAction(void* Intel, void*)
    {
        const auto Action = REL::InvokeThiscall<std::int32_t>(Originals[Index], Intel);
        if (!EnabledToggle.GetBool())
        {
            return Action;
        }
        auto* Enemy = EnemyOf(Intel);
        if (!Enemy)
        {
            return Action;
        }
        auto& Flags = RE::Melee::ActionFlags(Enemy);
        if (const auto Starter = Flags & RE::Melee::kComboStarterMask)
        {
            Flags &= ~RE::Melee::kComboStarterMask;
            MTFE::Log::Debug("combo opened to its starter: enemy {:08X} action {:#x} starter bits {:#x}",
                             reinterpret_cast<std::uintptr_t>(Enemy), Action, Starter);
        }
        return Action;
    }

    template <std::size_t... I>
    void HookAll(std::index_sequence<I...>)
    {
        ((Originals[I] = REL::Relocation<std::uintptr_t>{ RE::Melee::kComboIntelVTables[I] }.WriteVFunc(
              RE::Melee::kSelectDamageAction, &SelectDamageAction<I>)),
         ...);
    }

    void OnMessage(MTFE::Message* Message)
    {
        if (Message->type == MTFE_MESSAGE_GAME_INIT)
        {
            HookAll(std::make_index_sequence<kIntelCount>{});
            MTFE::Log::Info("hooked SelectDamageAction (vfunc {}) of uEmIntel10/20/22", RE::Melee::kSelectDamageAction);
        }
    }
}

MTFE_PLUGIN_LOAD(const MTFE::LoadInterface* Interface)
{
    MTFE::Init(Interface);
    MTFE::Menu::SetTitle("Solo Melee Combo");
    EnabledToggle = MTFE::Menu::AddToggle("bEnabled", "Enabled",
                                          "The player who starts a melee combo can continue it on their own, without the partner.", true);
    MTFE::Log::Info("Solo Melee Combo loaded");
    return MTFE::RegisterListener(OnMessage);
}
