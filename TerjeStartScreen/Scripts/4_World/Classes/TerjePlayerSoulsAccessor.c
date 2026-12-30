modded class TerjePlayerSoulsAccessor
{
	const string SOULS_ICON = "set:TerjeStartScreen_icons image:tss_soul";
	const string SOULS_BADGE = "set:TerjeStartScreen_icons image:tss_soul_badge";
	
	override bool IsEnabled()
	{
		return GetTerjeSettingBool(TerjeSettingsCollection.STARTSCREEN_SOULS_ENABLED);
	}
	
	override int GetCount()
	{
		int result = 0;
		if (m_Player && (m_Player.GetTerjeProfile() != null))
		{
			result = m_Player.GetTerjeProfile().GetSoulsCount();
		}
		
		return result;
	}
	
	override void SetCount(int count, bool showNotification = true)
	{
		if (g_Game && g_Game.IsDedicatedServer() && IsEnabled())
		{
			if (m_Player && (m_Player.GetTerjeProfile() != null))
			{
				int maxCount = GetTerjeSettingInt(TerjeSettingsCollection.STARTSCREEN_SOULS_MAXCOUNT);
				if (maxCount < 1)
				{
					maxCount = 1;
				}
				
				int newSouls = TerjeMathHelper.ClampInt(count, 0, maxCount);
				int oldSouls = m_Player.GetTerjeProfile().GetSoulsCount();
				if (oldSouls != newSouls)
				{
					m_Player.GetTerjeProfile().SetSoulsCount(newSouls);
					
					if (showNotification && GetTerjeSettingBool(TerjeSettingsCollection.STARTSCREEN_SOULS_NOTIFY) && m_Player.GetIdentity())
					{
						string title = "#STR_TERJESTARTSCREEN_SOUL_TITLE";
						string message = "#STR_TERJESTARTSCREEN_SOUL_ADD " + newSouls;
						if (newSouls < oldSouls)
						{
							message = "#STR_TERJESTARTSCREEN_SOUL_REM " + newSouls;
						}
						
						if (newSouls == 0)
						{
							message = message + "<br/>#STR_TERJESTARTSCREEN_SOUL_ZERO";
						}
						
						NotificationSystem.SendNotificationToPlayerIdentityExtended(m_Player.GetIdentity(), 8, title, message, SOULS_ICON);
					}
				}
			}
		}
	}
	
	override void AddCount(int count, bool showNotification = true)
	{
		if (g_Game && g_Game.IsDedicatedServer())
		{
			int oldSouls = GetCount();
			int newSouls = oldSouls + count;
			if ((newSouls > oldSouls) && m_Player && (!m_Player.GetTerjeMaintenanceMode()))
			{
				TerjePlayerStats stats = m_Player.GetTerjeStats();
				if (stats)
				{
					int timeout = GetTerjeSettingInt(TerjeSettingsCollection.STARTSCREEN_SOULS_GAIN_TIMEOUT);
					if (timeout > 0)
					{
						int lastGainTimestamp = 0;
						int serverTimestamp = GetTerjeServertime().GetTimestamp();
						if (stats.GetInstantTimestamp("$tss.sg", lastGainTimestamp) && (serverTimestamp < (lastGainTimestamp + timeout)))
						{
							return;
						}
						
						stats.SetInstantTimestamp("$tss.sg", serverTimestamp + timeout);
					}
				}
			}
			
			SetCount(newSouls, showNotification);
		}
	}
}