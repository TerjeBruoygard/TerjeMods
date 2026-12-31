modded class CAContinuousWaterSlot
{
	override int Execute(ActionData action_data)
	{
		bool wasWet = TerjeIsSlotWet();
		
		int result = super.Execute(action_data);
		
		// This action has no finish event: it is stopped by its own condition once the slot is watered,
		// which looks the same as the player cancelling it. So the experience is granted here, by the tick
		// that actually waters the slot, and never for an action that was only started.
		if (!wasWet)
		{
			if (TerjeIsSlotWet())
			{
				TerjeGrantWaterExperience(action_data.m_Player);
			}
		}
		
		return result;
	}
	
	protected bool TerjeIsSlotWet()
	{
		if (!m_Slot)
		{
			return false;
		}
		
		return m_Slot.GetWateredState() == eWateredState.WET;
	}
	
	protected void TerjeGrantWaterExperience(PlayerBase player)
	{
		if (!g_Game.IsServer() || !player || !player.GetTerjeSkills())
		{
			return;
		}
		
		int expGain = GetTerjeSettingInt(TerjeSettingsCollection.SKILLS_FARMING_WATER_EXP_GAIN);
		if (expGain > 0)
		{
			player.GetTerjeSkills().AddSkillExperience("farm", expGain);
		}
	}
	
	override void CalcAndSetQuantity(ActionData action_data)
	{
		if (!g_Game.IsServer())
		{
			return;
		}
		
		float bottleCost = m_SpentQuantity * TerjeGetWaterBottleCostMultiplier(action_data.m_Player);
		
		if (m_SpentUnits)
		{
			m_SpentUnits.param1 = bottleCost;
			SetACData(m_SpentUnits);
		}
		
		if (action_data.m_MainItem)
		{
			action_data.m_MainItem.AddQuantity(-bottleCost, false, false);
		}
	}
	
	protected float TerjeGetWaterBottleCostMultiplier(PlayerBase player)
	{
		float waterUsageMult = GetTerjeSettingFloat(TerjeSettingsCollection.SKILLS_FARMING_OVERRIDE_WATER_USAGE_MULT);
		float waterBalanceMult = 1.0;
		
		if (player && player.GetTerjeSkills())
		{
			float waterBalanceValue;
			if (player.GetTerjeSkills().GetPerkValue("farm", "wtrbal", waterBalanceValue))
			{
				waterBalanceMult = Math.Clamp(1.0 + waterBalanceValue, 0.15, 1.0);
			}
		}
		
		return waterUsageMult * waterBalanceMult;
	}
}

modded class CAContinuousWaterPlant
{
	override int Execute(ActionData action_data)
	{
		bool neededWater = TerjeIsPlantSlotDry(action_data);
		
		int result = super.Execute(action_data);
		
		// Same rule as for an empty slot: the experience is granted by the tick that actually gives
		// the plant the water it needs, and never for an action that was only started.
		if (neededWater)
		{
			if (!TerjeIsPlantSlotDry(action_data))
			{
				TerjeGrantWaterExperience(action_data.m_Player);
			}
		}
		
		return result;
	}
	
	protected bool TerjeIsPlantSlotDry(ActionData action_data)
	{
		if (!action_data || !action_data.m_Target)
		{
			return false;
		}
		
		PlantBase plant = PlantBase.Cast(action_data.m_Target.GetObject());
		if (!plant || !plant.GetSlot())
		{
			return false;
		}
		
		return plant.GetSlot().NeedsWater();
	}
	
	protected void TerjeGrantWaterExperience(PlayerBase player)
	{
		if (!g_Game.IsServer() || !player || !player.GetTerjeSkills())
		{
			return;
		}
		
		int expGain = GetTerjeSettingInt(TerjeSettingsCollection.SKILLS_FARMING_WATER_EXP_GAIN);
		if (expGain > 0)
		{
			player.GetTerjeSkills().AddSkillExperience("farm", expGain);
		}
	}
	
	override void CalcAndSetQuantity(ActionData action_data)
	{
		if (!g_Game.IsServer())
		{
			return;
		}
		
		float bottleCost = m_SpentQuantity * TerjeGetWaterBottleCostMultiplier(action_data.m_Player);
		
		if (m_SpentUnits)
		{
			m_SpentUnits.param1 = bottleCost;
			SetACData(m_SpentUnits);
		}
		
		if (action_data.m_MainItem)
		{
			action_data.m_MainItem.AddQuantity(-bottleCost, false, false);
		}
	}
	
	protected float TerjeGetWaterBottleCostMultiplier(PlayerBase player)
	{
		float waterUsageMult = GetTerjeSettingFloat(TerjeSettingsCollection.SKILLS_FARMING_OVERRIDE_WATER_USAGE_MULT);
		float waterBalanceMult = 1.0;
		
		if (player && player.GetTerjeSkills())
		{
			float waterBalanceValue;
			if (player.GetTerjeSkills().GetPerkValue("farm", "wtrbal", waterBalanceValue))
			{
				waterBalanceMult = Math.Clamp(1.0 + waterBalanceValue, 0.15, 1.0);
			}
		}
		
		return waterUsageMult * waterBalanceMult;
	}
}
