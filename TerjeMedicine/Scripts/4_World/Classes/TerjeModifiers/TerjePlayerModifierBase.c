modded class TerjePlayerModifierBase
{
	override float GetPlayerImmunity(PlayerBase player)
	{
		float immunity = player.GetTerjeStats().GetInternalImmunity();
		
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
