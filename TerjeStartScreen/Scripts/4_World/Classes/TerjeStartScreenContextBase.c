modded class TerjeStartScreenContextBase
{
	// Server only. False = not a choice the player's own menu allows: nothing is applied and the page is shown again.
	bool ValidateClientChoice(PlayerBase player)
	{
		return true;
	}
}
