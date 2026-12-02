modded class TerjeStartScreenParams
{
	// Server only
	float m_sleep = -1;
	float m_mind = -1;
	
	override void Build(PlayerBase player)
	{
		super.Build(player);
		
		TerjePlayerStats stats = player.GetTerjeStats();
		if (stats)
		{
			m_sleep = stats.GetSleepingValue();
			m_mind = stats.GetMindValue();
		}
	}
	
	override void OnServerTick(PlayerBase player, float deltaTime)
	{
		super.OnServerTick(player, deltaTime);
		
		if (g_Game && g_Game.IsDedicatedServer())
		{
			TerjePlayerStats stats = player.GetTerjeStats();
			if (stats)
			{
				stats.SetSleepingValue(m_sleep);
				stats.SetMindValue(m_mind);
			}
		}
	}
	
	override void SetPlayerStats(TerjeXmlObject xmlNode)
	{
		super.SetPlayerStats(xmlNode);
		
		string attrValue;
		
		if (xmlNode.FindAttribute("sleep", attrValue))
		{
			m_sleep = attrValue.ToFloat();
		}
		
		if (xmlNode.FindAttribute("mind", attrValue))
		{
			m_mind = attrValue.ToFloat();
		}
	}
	
	override void OnServerDone(PlayerBase player)
	{
		super.OnServerDone(player);
		
		if (player.IsAlive())
		{
			TerjePlayerStats stats = player.GetTerjeStats();
			if (stats)
			{
				if (m_sleep > 0)
				{
					stats.SetSleepingValue(m_sleep);
				}
				
				if (m_mind > 0)
				{
					stats.SetMindValue(m_mind);
				}
			}
		}
	}
}