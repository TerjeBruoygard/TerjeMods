class TerjePlayerModifierInfluenza : TerjePlayerModifierBase
{
	private float m_immunityInterval = 0;
	
	override float GetTimeout()
	{
		return 1.0;
	}
	
	override void OnServerFixedTick(PlayerBase player, float deltaTime)
	{
		super.OnServerFixedTick(player, deltaTime);
		
		TerjePlayerStats stats = player.GetTerjeStats();
		if (!stats) return;
		
		int antibioticLevel = 0;
		float antibioticTime = 0;
		if (stats.GetAntibiotic(antibioticLevel, antibioticTime))
		{
			if (antibioticTime > 0)
			{
				stats.SetAntibiotic(antibioticLevel, antibioticTime - deltaTime);
			}
			else if (antibioticLevel > 0)
			{
				stats.SetAntibiotic(0, 0);
			}
		}
		
		float vacineTime = stats.GetInfluenzaVacineValue();
		if (vacineTime > 0)
		{
			stats.SetInfluenzaVacineValue(vacineTime - deltaTime);
		}
		
		// Taken every tick, so nothing stale is left for later (influenza off, god mode).
		float contagionChance = player.TakeTerjeInfluenzaExposure();

		if (GetTerjeSettingBool(TerjeSettingsCollection.MEDICINE_INFLUENZA_ENABLED) == false)
		{
			stats.SetInfluenzaValue(0);
			return;
		}
		
		if (!player.GetAllowDamage())
		{
			return;
		}
		
		if (m_immunityInterval > 0)
		{
			m_immunityInterval -= deltaTime;
		}
		
		float influenzaIncPerSec = 0;
		GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_INFLUENZA_INC_PER_SEC, influenzaIncPerSec);
		
		float influenzaTemperatureDropModifier = 0;
		float influenzaValue = stats.GetInfluenzaValue();
		int influenzaIntOrig = (int)influenzaValue;
		
		float vacineModifier = 1.0;
		if (vacineTime > 1)
		{
			vacineModifier = 0.5;
		}
		
		float perkColdresMod = 1.0;
		if (player.GetTerjeSkills())
		{
			float perkColdres;
			if (player.GetTerjeSkills().GetPerkValue("immunity", "coldres", perkColdres))
			{
				perkColdresMod -= Math.Clamp(perkColdres, 0, 1);
			}
		}
		
		float immunityMod = Math.Clamp(1.0 - GetPlayerImmunity(player), 0, 1);
		if (vacineTime < 1 || influenzaValue > 1)
		{
			float currHeatComf = player.GetStatHeatComfort().Get();
			if (currHeatComf < PlayerConstants.THRESHOLD_HEAT_COMFORT_MINUS_EMPTY)
			{
				if (GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_INFLUENZA_TEMPERATURE_EMPTY_MODIFIER, influenzaTemperatureDropModifier) && influenzaTemperatureDropModifier > 0)
				{
					influenzaValue += (influenzaIncPerSec * vacineModifier * immunityMod * perkColdresMod * deltaTime * influenzaTemperatureDropModifier);
				}
			}
			else if (currHeatComf < PlayerConstants.THRESHOLD_HEAT_COMFORT_MINUS_CRITICAL)
			{
				if (GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_INFLUENZA_TEMPERATURE_CRIT_MODIFIER, influenzaTemperatureDropModifier) && influenzaTemperatureDropModifier > 0)
				{
					influenzaValue += (influenzaIncPerSec * vacineModifier * immunityMod * perkColdresMod * deltaTime * influenzaTemperatureDropModifier);
				}
			}
			else if (currHeatComf < PlayerConstants.THRESHOLD_HEAT_COMFORT_MINUS_WARNING)
			{
				if (GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_INFLUENZA_TEMPERATURE_WARN_MODIFIER, influenzaTemperatureDropModifier) && influenzaTemperatureDropModifier > 0)
				{
					influenzaValue += (influenzaIncPerSec * vacineModifier * immunityMod * perkColdresMod * deltaTime * influenzaTemperatureDropModifier);
				}
			}
		}
		
		int influenzaVanillaAgents = player.GetSingleAgentCount(eAgents.INFLUENZA);
		if (influenzaVanillaAgents > 0)
		{
			if (vacineTime < 1 || influenzaValue > 1)
			{
				float influenzaTransferAgentsModifier = 0;
				GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_INFLUENZA_TRANSFER_AGENTS_MODIFIER, influenzaTransferAgentsModifier);
				influenzaValue += (influenzaTransferAgentsModifier * vacineModifier * immunityMod * perkColdresMod * (float)influenzaVanillaAgents);
			}
			
			player.RemoveAgent(eAgents.INFLUENZA);
		}
		
		// Caught from another player (PlayerBase: a cough or sneeze nearby, eating or drinking after them).
		// A catch starts the illness at once instead of adding agents the immunity would clear again.
		if (contagionChance > 0 && vacineTime < 1)
		{
			float contagionInfectValue = 0;
			GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_INFLUENZA_CONTAGION_INFECT_VALUE, contagionInfectValue);
			if (influenzaValue < contagionInfectValue && TerjeEvent(contagionChance * immunityMod * perkColdresMod))
			{
				influenzaValue = contagionInfectValue;
			}
		}
 		
		if (influenzaValue > 0)
		{
			float influenzaDecPerSec = 1;
			float influenzaImmunityHealThreshold = 0;
			GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_INFLUENZA_DEC_PER_SEC, influenzaDecPerSec);
			GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_INFLUENZA_IMMUNITY_HEAL_THRESHOLD, influenzaImmunityHealThreshold);

			if (player.GetTerjeSkills())
			{
				float perkFtwarmMod;
				if (player.GetTerjeSkills().GetPerkValue("immunity", "ftwarm", perkFtwarmMod))
				{
					influenzaImmunityHealThreshold *= 1.0 + perkFtwarmMod;
					influenzaDecPerSec *= 1.0 + perkFtwarmMod;
				}
			}
			
			if (player.GetHeatBufferStage() > 0 && influenzaValue < influenzaImmunityHealThreshold)
			{
				float influenzaDefaultImmunityStrength = 0;
				GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_INFLUENZA_DEFAULT_IMMUNITY_STRENGTH, influenzaDefaultImmunityStrength);
				influenzaValue -= (influenzaDefaultImmunityStrength * influenzaDecPerSec * deltaTime);
			}
			else if (influenzaValue > GetInfluenzaVirusAutoReproductionThreshold(player))
			{
				if (vacineTime < 1 || influenzaValue > 1)
				{
					influenzaValue += (influenzaIncPerSec * vacineModifier * immunityMod * perkColdresMod * deltaTime);
				}
			}
			
			int influenzaLevel = (int)influenzaValue;
			if (antibioticLevel > 0 && antibioticLevel >= influenzaLevel)
			{
				float antibioticStrength = (antibioticLevel - influenzaLevel) + 1;
				influenzaValue -= (antibioticStrength * influenzaDecPerSec * deltaTime);	
			}
			
			if (influenzaValue < 1.0 && vacineTime > 1)
			{
				influenzaValue = 0.0;
			}
			
			stats.SetInfluenzaValue(influenzaValue);
			
			if (influenzaLevel == 1)
			{
				if (TerjeEvent(GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_INFLUENZA_LIGHT_SYMPTOM_CHANCE) * deltaTime))
				{
					player.GetSymptomManager().QueueUpPrimarySymptom(SymptomIDs.SYMPTOM_SNEEZE);
				}
			}
			else if (influenzaLevel == 2)
			{
				if (TerjeEvent(GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_INFLUENZA_HEAVY_SYMPTOM_CHANCE) * deltaTime))
				{
					player.GetSymptomManager().QueueUpPrimarySymptom(SymptomIDs.SYMPTOM_COUGH);
				}
			}
			else if (influenzaLevel >= 3)
			{
				float influenzaCriticalDmgMultiplier = 1;
				GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_INFLUENZA_CRITICAL_DMG_MULTIPLIER, influenzaCriticalDmgMultiplier);
				float dmgForce = (influenzaValue - 3.0) * influenzaCriticalDmgMultiplier;
				DecreasePlayerHealth(player, TerjeDamageSource.INFLUENZA, dmgForce * deltaTime);
				
				if (!player || !player.IsAlive())
				{
					return;
				}
				
				if (TerjeEvent(GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_INFLUENZA_CRITICAL_SYMPTOM_CHANCE) * deltaTime))
				{
					player.GetSymptomManager().QueueUpPrimarySymptom(SymptomIDs.SYMPTOM_COUGH);
				}
			}
			
			if (influenzaIntOrig > 0 && influenzaValue < 1 && m_immunityInterval <= 0)
			{
				float immunityExpGain = 0;
				GetTerjeSettingInt(TerjeSettingsCollection.MEDICINE_IMMUNITY_INFLUENZA_EXP_GAIN, immunityExpGain);
				if (immunityExpGain > 0 && player.GetTerjeSkills())
				{
					player.GetTerjeSkills().AddSkillExperience("immunity", immunityExpGain);
					m_immunityInterval = 900;
				}
			}
		}
	}
	
	float GetInfluenzaVirusAutoReproductionThreshold(PlayerBase player)
	{
		return 0.5;
	}
}
