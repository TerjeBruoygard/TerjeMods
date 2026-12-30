class TerjePlayerModifierLifetime : TerjePlayerModifierBase
{
	override float GetTimeout()
	{
		return 1;
	}
	
	override void OnServerFixedTick(PlayerBase player, float deltaTime)
	{
		super.OnServerFixedTick(player, deltaTime);
		
		TerjePlayerStats stats = player.GetTerjeStats();
		if (stats)
		{
			player.OnTerjeCharacterLifetimeUpdated(stats.IncrementLifetime());
		}
	}
}