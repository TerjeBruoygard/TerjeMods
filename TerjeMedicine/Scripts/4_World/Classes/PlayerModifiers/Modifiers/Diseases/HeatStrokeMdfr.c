modded class HeatStrokeMdfr
{
	int HeatStroke_LVL = -1;
	
	override protected void OnActivate(PlayerBase player)
	{
		super.OnActivate(player);
		Print("OnActivate HeatStroke LvL" + HeatStroke_LVL);
		player.GetTerjeStats().SetHeatStrokeValue(HeatStroke_LVL);
	}
	
	override protected void OnDeactivate(PlayerBase player)
	{
		super.OnDeactivate(player);
		Print("OnDeactivate HeatStroke LvL" + HeatStroke_LVL);
		player.GetTerjeStats().SetHeatStrokeValue(0);
	}
}

modded class HeatStrokePhase1Mdfr
{
	override int HeatStroke_LVL = 1;
}

modded class HeatStrokePhase2Mdfr
{
	override int HeatStroke_LVL = 2;
}

modded class HeatStrokePhase3Mdfr
{
	override int HeatStroke_LVL = 3;
}

modded class HeatStrokePhase4Mdfr
{
	override int HeatStroke_LVL = 4;
}
