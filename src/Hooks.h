#pragma once

#include "Config.h"

namespace Hooks
{
	RE::BSContainer::ForEachResult ContainerVisitor(RE::ContainerObject& a_entry);
	void RemoveGlowFX(RE::Actor* a_actor);

	class CharacterEx
	{
	public:
		static inline REL::Relocation<decltype(&RE::Character::LoadGame)> func;

		static void Hook_LoadBuffer(RE::Character* a_this, RE::BGSLoadFormBuffer* a_buf)  // 0F
		{
			DEBUG("Load Character: {}|{:X}", a_this->GetName(), a_this->GetFormID());
			func(a_this, a_buf);
			RemoveGlowFX(a_this);
		}

		static void Install();
	};

	class PlayerCharacterEx
	{
	public:
		static inline REL::Relocation<decltype(&RE::PlayerCharacter::LoadGame)> func;

		static void Hook_LoadBuffer(RE::PlayerCharacter* a_this, RE::BGSLoadFormBuffer* a_buf)  // 0F
		{
			DEBUG("Load PC: {}|{:X}", a_this->GetName(), a_this->GetFormID());
			func(a_this, a_buf);
			RemoveGlowFX(a_this);
		}

		static void Install();
	};

	void Install();
}  // namespace Hooks