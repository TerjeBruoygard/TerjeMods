modded class MissionGameplay
{
	override void OnMissionStart()
	{
		super.OnMissionStart();
		PPERequesterBank.GetRequester(PPERequesterBank.REQ_TERJEMED_RADIATION).Start();
	}
	
	override void OnMissionFinish()
	{
		super.OnMissionFinish();
		PPERequesterBank.GetRequester(PPERequesterBank.REQ_TERJEMED_RADIATION).Stop();
	}
	
	override void OnUpdateTerjeCustomBadges(PlayerBase player, bool detailedDiseaseHudBadges, bool detailedHealingHudBadges)
	{
		super.OnUpdateTerjeCustomBadges(player, detailedDiseaseHudBadges, detailedHealingHudBadges);
		
		TerjePlayerStats stats = player.GetTerjeStats();
		if (!stats) return;
		
		if (detailedDiseaseHudBadges)
		{
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_RADIATION, stats.GetRadiationLevel());
		}
		
		if (detailedHealingHudBadges)
		{
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_ANTIRAD, stats.GetAntiradLevel());
		}
	}
	
	override void OnUpdateTerjeCustomGUI(PlayerBase player, float deltaTime)
	{
		super.OnUpdateTerjeCustomGUI(player, deltaTime);
		
		TerjePlayerStats stats = player.GetTerjeStats();
		if (!stats) return;
		
		PPERequester_TerjeMedRadiation.Cast(PPERequesterBank.GetRequester(PPERequesterBank.REQ_TERJEMED_RADIATION)).SetRadiationEffect(stats.GetRadiationLevel());
		PPERequesterBank.GetRequester(PPERequesterBank.REQ_TERJEMED_RADIATION).SetRequesterUpdating(true);
	}
}
