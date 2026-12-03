class TerjePlayerModifierImmunity : TerjePlayerModifierBase
{
	protected float m_skillExpGainTimer = 0;
	
	override float GetTimeout()
	{
		return 10.0;
	}
	
	override void OnServerFixedTick(PlayerBase player, float deltaTime)
	{
		super.OnServerFixedTick(player, deltaTime);
		
		TerjePlayerStats stats = player.GetTerjeStats();
		if (!stats) return;
		
		float gainForce;
		float gainTime;
		float immunity = stats.GetInternalImmunity();
		float maxImmunity = Math.Clamp(GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_INTIMM_MAX), 0, 1);
		stats.GetImmunityGainValue(gainForce, gainTime);
		
		if (gainForce > 0)
		{
			immunity += GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_INTIMM_GAIN_MOD) * gainForce * deltaTime * 0.001;
			
			m_skillExpGainTimer += deltaTime;
			if (m_skillExpGainTimer >= 60)
			{
				m_skillExpGainTimer = 0;
				
				if (player.GetTerjeSkills())
				{
					int expGain = GetTerjeSettingInt(TerjeSettingsCollection.MEDICINE_IMMUNITY_VITAMINS_EXP_GAIN);
					if (expGain > 0)
					{
						player.GetTerjeSkills().AddSkillExperience("immunity", expGain);
					}
				}
			}
			
			gainTime = Math.Max(0, gainTime - deltaTime);
			if (gainTime <= 0)
			{
				gainForce = 0;
			}
			
			stats.SetImmunityGainValue(gainForce, gainTime);
		}
		else
		{
			immunity -= GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_INTIMM_LOSE_MOD) * deltaTime * 0.001;
		}
		
		stats.SetInternalImmunity(Math.Clamp(immunity, 0, maxImmunity));
	}
}
