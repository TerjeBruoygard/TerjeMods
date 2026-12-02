class TerjePlayerConditionSubtract : TerjePlayerConditionBase
{
	override bool Validate(PlayerBase player, TerjeXmlObject condition)
	{
		return true;
	}
	
	override void Apply(PlayerBase player, TerjeXmlObject condition)
	{
		string name;
		string value;
		string attrValue;
		if (player && condition && condition.FindAttribute("name", name) && condition.FindAttribute("value", value))
		{
			int min = int.MIN;
			if (condition.FindAttribute("min", attrValue))
			{
				min = attrValue.ToInt();
			}
			
			int max = int.MAX;
			if (condition.FindAttribute("max", attrValue))
			{
				max = attrValue.ToInt();
			}
			
			if (condition.EqualAttribute("persist", "1"))
			{
				if (player.GetTerjeProfile() != null)
				{
					player.GetTerjeProfile().SetUserVariableInt(name, TerjeMathHelper.ClampInt((player.GetTerjeProfile().GetUserVariableInt(name)) - (EvaluateValueParameter(player, value)), min, max));
				}
			}
			else
			{
				TerjePlayerStats stats = player.GetTerjeStats();
				if (stats)
				{
					stats.SetUserVariableInt(name, TerjeMathHelper.ClampInt((stats.GetUserVariableInt(name)) - (EvaluateValueParameter(player, value)), min, max));
				}
			}
		}
	}
}