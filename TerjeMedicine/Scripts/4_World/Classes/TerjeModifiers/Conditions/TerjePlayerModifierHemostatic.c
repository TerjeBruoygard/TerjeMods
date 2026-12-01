class TerjePlayerModifierHemostatic : TerjePlayerModifierBase
{
	override float GetTimeout()
	{
		return 3;
	}
	
	override void OnServerFixedTick(PlayerBase player, float deltaTime)
	{
		super.OnServerFixedTick(player, deltaTime);
		
		TerjePlayerStats stats = player.GetTerjeStats();
		if (!stats) return;
		
		float hemostaticValue = 0;
		float hemostaticTimer = 0;
		if (stats.GetHemostatic(hemostaticValue, hemostaticTimer))
		{			
			if (hemostaticTimer > 0)
			{
				stats.SetHemostatic(hemostaticValue, hemostaticTimer - deltaTime);
			}
			else if (hemostaticValue > 0)
			{
				stats.SetHemostatic(0, 0);
			}
		}
	}
}