// Who may change another player's perks.
// The server used to accept the perk requests (~ts_perk_apply, ~ts_perk_reset, ~ts_perk_dec) from
// any client for any player. Now a player may only apply/reset their own perks, and taking a stage
// back (~ts_perk_dec: a refund with no XP loss) is for admins only.
// An admin tool add-on registers a check here at mission start (TerjeCompatibilityCOT does).
// With nothing registered, nobody counts as a perk admin.
class TerjeSkillsPerkAdminCheck
{
	bool IsPerkAdmin(PlayerIdentity sender)
	{
		return false;
	}
}

class TerjeSkillsPerkAdmins
{
	private static ref array<ref TerjeSkillsPerkAdminCheck> s_TerjePerkAdminChecks;
	
	static void Register(TerjeSkillsPerkAdminCheck check)
	{
		if (!check)
		{
			return;
		}
		
		if (!s_TerjePerkAdminChecks)
		{
			s_TerjePerkAdminChecks = new array<ref TerjeSkillsPerkAdminCheck>;
		}
		
		s_TerjePerkAdminChecks.Insert(check);
	}
	
	static bool IsPerkAdmin(PlayerIdentity sender)
	{
		if (!sender || !s_TerjePerkAdminChecks)
		{
			return false;
		}
		
		foreach (TerjeSkillsPerkAdminCheck check : s_TerjePerkAdminChecks)
		{
			if (check && check.IsPerkAdmin(sender))
			{
				return true;
			}
		}
		
		return false;
	}
}
