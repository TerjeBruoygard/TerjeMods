modded class TerjePlayerModifierBase
{
	override float GetPlayerImmunity(PlayerBase player)
	{
		float immunity = super.GetPlayerImmunity(player);
		if (player.GetTerjeStats())
		{
			immunity += player.GetTerjeStats().GetInternalImmunity();
		}
		if (player.GetTerjeSkills())
		{
			float immunityMod;
			if (player.GetTerjeSkills().GetSkillModifierValue("immunity", "resdiseasesmod", immunityMod))
			{
				immunity += immunityMod;
			}
		}
		
		return Math.Clamp(immunity, 0, 1);
	}
}
