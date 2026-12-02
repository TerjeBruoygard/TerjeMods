class TerjePlayerModifierHand : TerjePlayerModifierBase
{
	override void OnServerFixedTick(PlayerBase player, float deltaTime)
	{
		super.OnServerFixedTick(player, deltaTime);
		
		if (!GetTerjeSettingBool(TerjeSettingsCollection.MEDICINE_ENABLE_DETAILED_SANITARY_DISPLAY))
		{
			return;
		}
		
		TerjePlayerStats stats = player.GetTerjeStats();
		if (!stats) return;
		
		int handLevel;
		ItemBase gloves;
		if (ItemBase.CastTo(gloves, player.GetItemOnSlot("Gloves")))
		{
			if (gloves.IsDisinfected())
			{
				handLevel = 1;
			}
			else handLevel = 3;
		}
		else if (stats.GetDisinfected())
		{
			handLevel = 1;
		}
		else if (player.HasBloodyHands())
		{
			handLevel = 4;
		}
		else handLevel = 2;
		
		stats.SetHandLevel(handLevel);
	}
}
