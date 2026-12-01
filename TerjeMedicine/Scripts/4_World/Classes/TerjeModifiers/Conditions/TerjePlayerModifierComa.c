class TerjePlayerModifierComa : TerjePlayerModifierBase
{
	override float GetTimeout()
	{
		return 1.0;
	}
	
	override void OnServerFixedTick(PlayerBase player, float deltaTime)
	{
		super.OnServerFixedTick(player, deltaTime);
		
		if (!player.GetAllowDamage())
		{
			return;
		}
		
		if (!GetTerjeSettingBool(TerjeSettingsCollection.MEDICINE_ENABLE_MEDICAL_COMA))
		{
			return;
		}
		
		if (player.HasActiveTerjeStartScreen())
		{
			return;
		}
		
		TerjePlayerStats stats = player.GetTerjeStats();
		if (!stats) return;
		
		bool criticalState = IsPlayerStateCritical(player);
		if (GetTerjeSettingBool(TerjeSettingsCollection.MEDICINE_ENABLE_KNOCKOUT_TO_COMA))
		{
			float knockoutDelay = stats.GetKnockoutDelay();
			if (knockoutDelay >= 0)
			{
				stats.SetKnockoutDelay(knockoutDelay - deltaTime);
			}
			
			float knockoutTimerMax = GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_KNOCKOUT_TIME_MAX);
			float knockoutTimer = stats.GetKnockoutTimer();
			if (knockoutTimer < 0)
			{
				if (knockoutDelay < 0)
				{
					if (!player.GetTerjeIndestructible())
					{
						player.SetTerjeIndestructible(true);
					}
					
					if (criticalState)
					{
						stats.SetKnockoutTimer(deltaTime);
						stats.SetAdrenalinValue(0);
						stats.SetHealthExtraRegenTimer(0);
						stats.ResetKnockoutFinisher();
					}
				}
				
				if (criticalState)
				{
					SetPlayerShock(player, TerjeDamageSource.COMA, 0);
				}
			}
			else if ((knockoutTimerMax > 0) && (knockoutTimer > knockoutTimerMax))
			{
				if (player.GetTerjeIndestructible())
				{
					player.SetTerjeIndestructible(false);
				}
				
				stats.SetKnockoutTimer(-1);
				SetPlayerHealth(player, TerjeDamageSource.COMA, 0);
				return;
			}
			else if (criticalState)
			{
				SetPlayerShock(player, TerjeDamageSource.COMA, 0);
				stats.SetKnockoutTimer(knockoutTimer + deltaTime);
				
				if (knockoutTimer >= GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_KNOCKOUT_TIME_SAFE))
				{
					if (stats.GetKnockoutFinisher() >= GetTerjeSettingInt(TerjeSettingsCollection.MEDICINE_KNOCKOUT_FINISHER_COUNT))
					{
						if (player.GetTerjeIndestructible())
						{
							player.SetTerjeIndestructible(false);
						}
						
						stats.SetKnockoutTimer(-1);
						SetPlayerHealth(player, TerjeDamageSource.COMA, 0);
						return;
					}
				}
				else
				{
					stats.ResetKnockoutFinisher();
				}
			}
			else
			{
				if (player.GetTerjeIndestructible())
				{
					SetPlayerHealthMaxFatalZones(player);
					player.SetTerjeIndestructible(false);
				}
				
				stats.SetKnockoutTimer(-1);
				stats.SetKnockoutDelay(GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_KNOCKOUT_TIME_COOLDOWN));
				stats.ResetKnockoutFinisher();
			}
		}
		else if (criticalState && (stats.GetAdrenalinValue() <= 0))
		{
			SetPlayerShock(player, TerjeDamageSource.COMA, 0);
		}
	}
	
	void SetPlayerHealthMaxFatalZones(PlayerBase player)
	{
		float health = player.GetTerjeHealth().GetHealth();
		float blood = player.GetTerjeHealth().GetBlood();
		float shock = player.GetTerjeHealth().GetShock();
		
		player.SetFullHealth();
		player.GetTerjeHealth().SetHealth(health, TerjeDamageSource.COMA);
		player.GetTerjeHealth().SetBlood(blood, TerjeDamageSource.COMA);
		player.GetTerjeHealth().SetShock(shock, TerjeDamageSource.COMA);
	}
	
	bool IsPlayerStateCritical(PlayerBase player)
	{
		bool criticalBlood = (GetPlayerBlood(player) < PlayerConstants.SL_BLOOD_CRITICAL);
		bool criticalHealth = (GetPlayerHealth(player) < PlayerConstants.SL_HEALTH_CRITICAL);
		return criticalBlood || criticalHealth;
	}
}
