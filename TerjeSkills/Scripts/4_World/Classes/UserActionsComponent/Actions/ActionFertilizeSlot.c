modded class CAContinuousFertilizeGardenSlot
{
	protected PlayerBase m_TerjeFertilizingPlayer;
	
	override void Setup(ActionData action_data)
	{
		super.Setup(action_data);
		
		m_TerjeFertilizingPlayer = action_data.m_Player;
	}
	
	override void FertilizeSlot(ItemBase item, GardenBase gardenBase, float consumedQuantity)
	{
		float usageMult = GetTerjeSettingFloat(TerjeSettingsCollection.SKILLS_FARMING_OVERRIDE_FERTILIZE_USAGE_MULT);
		float terjeConsumedQuantity = consumedQuantity * usageMult;
		
		if (m_TerjeFertilizingPlayer && m_TerjeFertilizingPlayer.GetTerjeSkills())
		{
			float richSoilValue;
			if (m_TerjeFertilizingPlayer.GetTerjeSkills().GetPerkValue("farm", "richsoil", richSoilValue))
			{
				terjeConsumedQuantity = terjeConsumedQuantity * (1.0 + richSoilValue);
			}
		}
		
		bool wasFertilized = TerjeIsSlotFertilized();
		
		super.FertilizeSlot(item, gardenBase, terjeConsumedQuantity);
		
		// This action has no finish event: it is stopped by its own condition once the slot is fertilized,
		// which looks the same as the player cancelling it. So the experience is granted here, by the tick
		// that actually fertilizes the slot, and never for an action that was only started.
		if (!wasFertilized)
		{
			if (TerjeIsSlotFertilized())
			{
				TerjeGrantFertilizeExperience();
			}
		}
	}
	
	protected bool TerjeIsSlotFertilized()
	{
		if (!m_Slot)
		{
			return false;
		}
		
		return m_Slot.GetFertilityState() == eFertlityState.FERTILIZED;
	}
	
	protected void TerjeGrantFertilizeExperience()
	{
		if (!g_Game.IsServer() || !m_TerjeFertilizingPlayer || !m_TerjeFertilizingPlayer.GetTerjeSkills())
		{
			return;
		}
		
		int expGain = GetTerjeSettingInt(TerjeSettingsCollection.SKILLS_FARMING_FERTILIZE_EXP_GAIN);
		if (expGain > 0)
		{
			m_TerjeFertilizingPlayer.GetTerjeSkills().AddSkillExperience("farm", expGain);
		}
	}
}
