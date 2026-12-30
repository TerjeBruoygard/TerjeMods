class TerjePlayerModifierHematomas : TerjePlayerModifierBase
{
	override float GetTimeout()
	{
		return 1;
	}
	
	override void OnServerFixedTick(PlayerBase player, float deltaTime)
	{
		super.OnServerFixedTick(player, deltaTime);
		
		TerjePlayerStats stats = player.GetTerjeStats();
		if (!stats) return;
		
		float salveTimer = stats.GetSalveValue();
		if (salveTimer > 0)
		{
			stats.SetSalveValue(salveTimer - deltaTime);
		}
		
		if (GetTerjeSettingBool(TerjeSettingsCollection.MEDICINE_HEMATOMAS_ENABLED) == false)
		{
			stats.SetHematomas(0);
			return;
		}
		
		if (!player.GetAllowDamage())
		{
			return;
		}
		
		float hematomas = stats.GetHematomas();
		if (hematomas > 0)
		{
			int hematomasIntOrig = (int)hematomas;
			float hematomaHealModifier = 1;
			if (salveTimer > 0)
			{
				GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_HEMATOMAS_HEAL_MEDS_MODIFIER, hematomaHealModifier);
			}
			else
			{
				GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_HEMATOMAS_HEAL_COMMON_MODIFIER, hematomaHealModifier);
			}	
			
			if (player.GetTerjeSkills())
			{
				float perkHematomrecMod;
				if (player.GetTerjeSkills().GetPerkValue("immunity", "hematomrec", perkHematomrecMod))
				{
					hematomaHealModifier *= (1.0 + perkHematomrecMod);
				}
			}
			
			hematomas -= (hematomaHealModifier * deltaTime);
			stats.SetHematomas(hematomas);
			
			float hematomasCriticalCount = 1;
			GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_HEMATOMAS_CRITICAL_COUNT, hematomasCriticalCount);
			if (hematomas > hematomasCriticalCount)
			{
				float hematomasCriticalDamage = 1;
				GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_HEMATOMAS_CRITICAL_DAMAGE, hematomasCriticalDamage);
				
				float dmgForce = (hematomas - hematomasCriticalCount) * hematomasCriticalDamage;
				DecreasePlayerHealth(player, TerjeDamageSource.HEMATOMAS, dmgForce * deltaTime);
				if (!player || !player.IsAlive())
				{
					return;
				}
			}
			
			if ((int)hematomas < hematomasIntOrig)
			{
				float immunityExpGain = 0;
				GetTerjeSettingInt(TerjeSettingsCollection.MEDICINE_IMMUNITY_HEMATOMA_EXP_GAIN, immunityExpGain);
				if (immunityExpGain > 0 && player.GetTerjeSkills())
				{
					player.GetTerjeSkills().AddSkillExperience("immunity", immunityExpGain);
				}
			}
		}
	}
}
