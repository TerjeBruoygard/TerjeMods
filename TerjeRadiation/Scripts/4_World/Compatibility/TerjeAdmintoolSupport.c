modded class TerjeAdmintoolSupport
{
	override void OnInit()
	{
		super.OnInit();
		
		RegisterPlayerStat(new TerjeAdmintoolSupport_PlayerStat_RadiationAccum("terjeRadiationAccum", "Rad-buffer", "set:TerjeRadiation_icon image:tr_rad_sickness", 0, TerjeRadiationConstants.RADIATION_PLAYER_ACCUMULATOR_SERVER_MAX));
		RegisterPlayerStat(new TerjeAdmintoolSupport_PlayerStat_RadiationSick("terjeRadiationSick", "Rad-sickness", "set:TerjeRadiation_icon image:tr_rad_sickness", 0, TerjeRadiationConstants.RADIATION_MAX_VALUE));
		RegisterPlayerStat(new TerjeAdmintoolSupport_PlayerStat_RadiationBody("terjeRadiationBody", "Rad-body", "set:TerjeRadiation_icon image:tr_rad_sickness", 0, TerjeRadiationConstants.RADIATION_PLAYER_BODY_SERVER_MAX));
	}

	override void OnHeal(PlayerBase player)
	{
		super.OnHeal(player);

		TerjePlayerStats stats = player.GetTerjeStats();
		if (stats)
		{
			stats.SetRadiationAccumulated(0);
			stats.SetRadiationValue(0);
			stats.SetRadiationBody(0);
		}
	}
}

class TerjeAdmintoolSupport_PlayerStat_RadiationBody : TerjeAdmintoolSupport_PlayerStat
{
	override float GetValue(PlayerBase player)
	{
		TerjePlayerStats stats = player.GetTerjeStats();
		if (stats)
		{
			return stats.GetRadiationBody();
		}
		else
		{
			return GetMin();
		}
	}

	override void SetValue(PlayerBase player, float value)
	{
		TerjePlayerStats stats = player.GetTerjeStats();
		if (stats)
		{
			stats.SetRadiationBody(value);
		}
	}
}

class TerjeAdmintoolSupport_PlayerStat_RadiationAccum : TerjeAdmintoolSupport_PlayerStat
{
	override float GetValue(PlayerBase player)
	{
		TerjePlayerStats stats = player.GetTerjeStats();
		if (stats)
		{
			return stats.GetRadiationAccumulated();
		}
		else
		{
			return GetMin();
		}
	}
	
	override void SetValue(PlayerBase player, float value)
	{
		TerjePlayerStats stats = player.GetTerjeStats();
		if (stats)
		{
			stats.SetRadiationAccumulated(value);
		}
	}
}

class TerjeAdmintoolSupport_PlayerStat_RadiationSick : TerjeAdmintoolSupport_PlayerStat
{
	override float GetValue(PlayerBase player)
	{
		TerjePlayerStats stats = player.GetTerjeStats();
		if (stats)
		{
			return stats.GetRadiationValue();
		}
		else
		{
			return GetMin();
		}
	}
	
	override void SetValue(PlayerBase player, float value)
	{
		TerjePlayerStats stats = player.GetTerjeStats();
		if (stats)
		{
			stats.SetRadiationValue(value);
		}
	}
}