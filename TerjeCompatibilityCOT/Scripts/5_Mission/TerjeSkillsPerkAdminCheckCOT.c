#ifdef TERJE_SKILLS_MOD
// COT admins may change other players' perks from the "Terje Perks" tab
// (left click = add a stage, right click = take one back). TerjeSkills refuses those requests
// from anyone else. Same permission as the Terje stat sliders on that panel.
// Registered in MissionServer.OnInit.
class TerjeSkillsPerkAdminCheckCOT : TerjeSkillsPerkAdminCheck
{
	override bool IsPerkAdmin(PlayerIdentity sender)
	{
		if (!sender)
		{
			return false;
		}

		JMPlayerInstance instance;
		if (GetPermissionsManager().HasPermission("Admin.Player.Set.Health", sender, instance))
		{
			return true;
		}

		return false;
	}
}
#endif
