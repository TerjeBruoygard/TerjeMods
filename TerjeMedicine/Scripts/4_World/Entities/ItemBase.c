modded class ItemBase
{
	float GetTerjeSurgeryVisceraEffectivity(PlayerBase player)
	{
		float result = GetTerjeGameConfig().ConfigGetFloat("CfgVehicles " + GetType() + " terjeSurgeryVisceraEffectivity");
		if (result <= 0)
		{
			result = 0.01;
		}
		
		if (player && player.GetTerjeSkills())
		{
			float perkValue;
			if (player.GetTerjeSkills().GetPerkValue("med", "surgint", perkValue))
			{
				float perkAffectRange = Math.Clamp(1.0 - result, 0, 1);
				result += perkAffectRange * perkValue;
			}
		}
		
		float settingMod;
		if (!GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_VISCERA_SURGERY_EFF_MOD, settingMod))
		{
			settingMod = 1.0;
		}
		
		return result * settingMod;
	}
	
	float GetTerjeSurgeryVisceraTime(PlayerBase player)
	{
		float result = GetTerjeGameConfig().ConfigGetFloat("CfgVehicles " + GetType() + " terjeSurgeryVisceraTime");
		if (result < 1)
		{
			result = 60;
		}
		
		if (player && player.GetTerjeSkills())
		{
			float perkValue;
			if (player.GetTerjeSkills().GetPerkValue("med", "surgeon", perkValue))
			{
				result *= Math.Clamp(1.0 + perkValue, 0, 1);
			}
		}
		
		float settingMod;
		if (!GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_VISCERA_SURGERY_TIME_MOD, settingMod))
		{
			settingMod = 1.0;
		}
		
		return result * settingMod;
	}
	
	float GetTerjeSurgeryBulletEffectivity(PlayerBase player)
	{
		float result = GetTerjeGameConfig().ConfigGetFloat("CfgVehicles " + GetType() + " terjeSurgeryBulletEffectivity");
		if (result <= 0)
		{
			result = 0.01;
		}
		
		if (player && player.GetTerjeSkills())
		{
			float perkValue;
			if (player.GetTerjeSkills().GetPerkValue("med", "surgbw", perkValue))
			{
				float perkAffectRange = Math.Clamp(1.0 - result, 0, 1);
				result += perkAffectRange * perkValue;
			}
		}
		
		float settingMod;
		if (!GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_BULLET_SURGERY_EFF_MOD, settingMod))
		{
			settingMod = 1.0;
		}
		
		return result * settingMod;
	}
	
	float GetTerjeSurgeryBulletTime(PlayerBase player)
	{
		float result = GetTerjeGameConfig().ConfigGetFloat("CfgVehicles " + GetType() + " terjeSurgeryBulletTime");
		if (result < 1)
		{
			result = 30;
		}
		
		if (player && player.GetTerjeSkills())
		{
			float perkValue;
			if (player.GetTerjeSkills().GetPerkValue("med", "surgeon", perkValue))
			{
				result *= Math.Clamp(1.0 + perkValue, 0, 1);
			}
		}
		
		float settingMod;
		if (!GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_BULLET_SURGERY_TIME_MOD, settingMod))
		{
			settingMod = 1.0;
		}
		
		return result * settingMod;
	}
	
	float GetTerjeSurgeryStubEffectivity(PlayerBase player)
	{
		float result = GetTerjeGameConfig().ConfigGetFloat("CfgVehicles " + GetType() + " terjeSurgeryStubEffectivity");
		if (result <= 0)
		{
			result = 0.01;
		}
		
		if (player && player.GetTerjeSkills())
		{
			float perkValue;
			if (player.GetTerjeSkills().GetPerkValue("med", "surgsw", perkValue))
			{
				float perkAffectRange = Math.Clamp(1.0 - result, 0, 1);
				result += (perkAffectRange * perkValue);
			}
		}
		
		float settingMod;
		if (!GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_STUB_SURGERY_EFF_MOD, settingMod))
		{
			settingMod = 1.0;
		}
		
		return result * settingMod;
	}
	
	float GetTerjeSurgeryStubTime(PlayerBase player)
	{
		float result = GetTerjeGameConfig().ConfigGetFloat("CfgVehicles " + GetType() + " terjeSurgeryStubTime");
		if (result < 1)
		{
			result = 20;
		}
		
		if (player && player.GetTerjeSkills())
		{
			float perkValue;
			if (player.GetTerjeSkills().GetPerkValue("med", "surgeon", perkValue))
			{
				result *= Math.Clamp(1.0 + perkValue, 0, 1);
			}
		}
		
		float settingMod;
		if (!GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_STUB_SURGERY_TIME_MOD, settingMod))
		{
			settingMod = 1.0;
		}
		
		return result * settingMod;
	}
	
	override bool CanBeDisinfected()
	{
		if (super.CanBeDisinfected())
		{
			return true;
		}
		
		if (GetTerjeGameConfig().ConfigGetBool("CfgVehicles " + GetType() + " canBeDisinfected"))
		{
			return true;
		}
		
		return false;
	}
	
	bool IsTerjeEmptyQuantity()
	{
		return GetQuantity() <= GetQuantityMin();
	}
	
	override void AddAction(typename actionName)
	{
		// Change ActionSew to ActionSurgery
		if (actionName == ActionSewSelf)
		{
			super.AddAction(ActionSurgeryVisceraSelf);
			super.AddAction(ActionSurgeryBulletSelf);
			super.AddAction(ActionSurgeryStubSelf);
			return;
		}
		else if (actionName == ActionSewTarget)
		{
			super.AddAction(ActionSurgeryVisceraTarget);
			super.AddAction(ActionSurgeryBulletTarget);
			super.AddAction(ActionSurgeryStubTarget);
			return;
		}
		
		// Default
		super.AddAction(actionName);
		
		// Bind additional actions to support rebandaging
		if (actionName == ActionBandageSelf)
		{
			super.AddAction(ActionRebandageSelf);
		}
		else if (actionName == ActionBandageTarget)
		{
			super.AddAction(ActionRebandageTarget);
		}
		
		// Bind additional actions to support sutures disinfection
		if (actionName == ActionDisinfectSelf)
		{
			super.AddAction(ActionDisinfectSutureSelf);
			super.AddAction(ActionDisinfectBandagedWoundSelf);
		}
		else if (actionName == ActionDisinfectTarget)
		{
			super.AddAction(ActionDisinfectSutureTarget);
			super.AddAction(ActionDisinfectBandagedWoundTarget);
		}
	}
	
	override int TerjeOverrideDescriptionByConsumableEffects()
	{
		if (g_Game.IsClient())
		{
			PlayerBase player = PlayerBase.Cast( g_Game.GetPlayer() );
			if (player && player.GetTerjeSkills())
			{
				if (GetTerjeGameConfig().ConfigGetBool("CfgVehicles " + GetType() + " medicalPillsCategory"))
				{
					if (!player.GetTerjeSkills().IsPerkRegistered("med", "pillrecog") || player.GetTerjeSkills().GetPerkLevel("med", "pillrecog") > 0)
					{
						return 1;
					}
				}
				else if (GetTerjeGameConfig().ConfigGetBool("CfgVehicles " + GetType() + " medicalAmpoulsCategory"))
				{
					if (!player.GetTerjeSkills().IsPerkRegistered("med", "amplrecog") || player.GetTerjeSkills().GetPerkLevel("med", "amplrecog") > 0)
					{
						return 1;
					}
				}
				else if (GetTerjeGameConfig().ConfigGetBool("CfgVehicles " + GetType() + " medicalInjectorsCategory"))
				{
					if (!player.GetTerjeSkills().IsPerkRegistered("med", "injrecog") || player.GetTerjeSkills().GetPerkLevel("med", "injrecog") > 0)
					{
						return 1;
					}
				}
			}
		}
		
		return super.TerjeOverrideDescriptionByConsumableEffects();
	}
	
	// Influenza an infected player left on food or drink (PlayerBase.OnTerjeInfluenzaConsume) fades after
	// Medicine.InfluenzaItemMarkMinutes. Item agents are bits with no age, so the item keeps the time it was
	// last marked. Every reader goes through GetAgents (eating, drinking, pouring, test kits). The time is not
	// saved: a mark loaded from storage has none and is dropped on its first read, so a restart clears it.
	// A flag rather than a "-1 = no time" value: a time early after a server start can be anything.
	protected bool m_terjeInfluenzaMarkStamped = false;
	protected float m_terjeInfluenzaMarkTime = 0;

	override int GetAgents()
	{
		int agents = super.GetAgents();
		if ((agents & eAgents.INFLUENZA) && g_Game && g_Game.IsDedicatedServer() && IsTerjeInfluenzaMarkFaded())
		{
			RemoveAgent(eAgents.INFLUENZA);
			agents = super.GetAgents();
		}

		return agents;
	}

	override void InsertAgent(int agent, float count = 1)
	{
		super.InsertAgent(agent, count);

		if ((agent & eAgents.INFLUENZA) && count >= 1)
		{
			StampTerjeInfluenzaMark();
		}
	}

	// Pouring carries the agents along; the influenza starts its time again in the new container.
	override void TransferAgents(int agents)
	{
		super.TransferAgents(agents);

		if (agents & eAgents.INFLUENZA)
		{
			StampTerjeInfluenzaMark();
		}
	}

	protected void StampTerjeInfluenzaMark()
	{
		if (g_Game)
		{
			m_terjeInfluenzaMarkTime = g_Game.GetTime() * 0.001;
			m_terjeInfluenzaMarkStamped = true;
		}
	}

	protected bool IsTerjeInfluenzaMarkFaded()
	{
		float minutes = GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_INFLUENZA_ITEM_MARK_MINUTES);
		if (minutes <= 0)
		{
			return false;
		}

		if (!m_terjeInfluenzaMarkStamped)
		{
			return true;
		}

		return (g_Game.GetTime() * 0.001) - m_terjeInfluenzaMarkTime > minutes * 60.0;
	}
}