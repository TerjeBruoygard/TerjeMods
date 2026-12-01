modded class HeatStrokePhase1Mdfr
{
	override protected void OnActivate(PlayerBase player)
	{
		super.OnActivate(player);
		Print("OnActivate HeatStroke LvL" + 1);
		player.GetTerjeStats().SetHeatStrokeValue(1);
	}
	
	override protected void OnDeactivate(PlayerBase player)
	{
		super.OnDeactivate(player);
		Print("OnDeactivate HeatStroke LvL" + 1);
		player.GetTerjeStats().SetHeatStrokeValue(0);
	}
}

modded class HeatStrokePhase2Mdfr
{
	override protected void OnActivate(PlayerBase player)
	{
		super.OnActivate(player);
		Print("OnActivate HeatStroke LvL" + 2);
		player.GetTerjeStats().SetHeatStrokeValue(2);
	}
	
	override protected void OnDeactivate(PlayerBase player)
	{
		super.OnDeactivate(player);
		Print("OnDeactivate HeatStroke LvL" + 2);
		player.GetTerjeStats().SetHeatStrokeValue(0);
	}
}

modded class HeatStrokePhase3Mdfr
{
	override protected void OnActivate(PlayerBase player)
	{
		super.OnActivate(player);
		Print("OnActivate HeatStroke LvL" + 3);
		player.GetTerjeStats().SetHeatStrokeValue(3);
	}
	
	override protected void OnDeactivate(PlayerBase player)
	{
		super.OnDeactivate(player);
		Print("OnDeactivate HeatStroke LvL" + 3);
		player.GetTerjeStats().SetHeatStrokeValue(0);
	}
}

modded class HeatStrokePhase4Mdfr
{
	override protected void OnActivate(PlayerBase player)
	{
		super.OnActivate(player);
		Print("OnActivate HeatStroke LvL" + 4);
		player.GetTerjeStats().SetHeatStrokeValue(4);
	}
	
	override protected void OnDeactivate(PlayerBase player)
	{
		super.OnDeactivate(player);
		Print("OnDeactivate HeatStroke LvL" + 4);
		player.GetTerjeStats().SetHeatStrokeValue(0);
	}
}
