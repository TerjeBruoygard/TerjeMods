class TerjeStartScreenContextName : TerjeStartScreenContextBase
{
	int m_inputLengthMin;
	int m_inputLengthMax;
	string m_inputAllowedCharacters;
	bool m_inputLastNameEnabled;
	
	string m_outputFirstName;
	string m_outputLastName;
	
	override string GetPageName()
	{
		return "name";
	}
	
	override bool Serialize(Serializer ctx)
	{
		if (!super.Serialize(ctx))
			return false;
		
		if (!ctx.Write(m_inputLengthMin))
			return false;
		
		if (!ctx.Write(m_inputLengthMax))
			return false;
		
		if (!ctx.Write(m_inputAllowedCharacters))
			return false;
		
		if (!ctx.Write(m_inputLastNameEnabled))
			return false;
		
		if (!ctx.Write(m_outputFirstName))
			return false;
		
		if (!ctx.Write(m_outputLastName))
			return false;
		
		return true;
	}
	
	override bool Deserialize(Serializer ctx)
	{
		if (!super.Deserialize(ctx))
			return false;
		
		// The server keeps its own limits
		int inputLengthMin;
		if (!ctx.Read(inputLengthMin))
			return false;
		
		int inputLengthMax;
		if (!ctx.Read(inputLengthMax))
			return false;
		
		string inputAllowedCharacters;
		if (!ctx.Read(inputAllowedCharacters))
			return false;
		
		bool inputLastNameEnabled;
		if (!ctx.Read(inputLastNameEnabled))
			return false;
		
		if (!GetGame().IsDedicatedServer())
		{
			m_inputLengthMin = inputLengthMin;
			m_inputLengthMax = inputLengthMax;
			m_inputAllowedCharacters = inputAllowedCharacters;
			m_inputLastNameEnabled = inputLastNameEnabled;
		}
		
		if (!ctx.Read(m_outputFirstName))
			return false;
		
		if (!ctx.Read(m_outputLastName))
			return false;
		
		return true;
	}
	
	override void Build(PlayerBase player)
	{
		super.Build(player);
		
		m_inputAllowedCharacters = GetPluginTerjeStartScreen().GetGeneralXmlValue("NamePageFilter", "ABCDEFGHIJKLMNOPQRSTUVWXYZ");
		m_inputLengthMin = GetTerjeSettingInt(TerjeSettingsCollection.STARTSCREEN_NAME_PAGE_LENGTH_MIN);
		m_inputLengthMax = GetTerjeSettingInt(TerjeSettingsCollection.STARTSCREEN_NAME_PAGE_LENGTH_MAX);
		m_inputLastNameEnabled = GetTerjeSettingBool(TerjeSettingsCollection.STARTSCREEN_LAST_NAME_ENABLED);
	}
	
	// Length, characters and taken names were only checked in the client's menu
	// (TerjeStartScreenPageName.VerifyNameString + startscreen.name.verify)
	override bool ValidateClientChoice(PlayerBase player)
	{
		if (!CheckName(m_outputFirstName))
		{
			return false;
		}
		
		string fullName = m_outputFirstName;
		if (m_inputLastNameEnabled)
		{
			if (!CheckName(m_outputLastName))
			{
				return false;
			}
			
			fullName = fullName + " " + m_outputLastName;
		}
		else if (m_outputLastName != string.Empty)
		{
			return false;
		}
		
		if (GetTerjeSettingBool(TerjeSettingsCollection.STARTSCREEN_UNIQ_NAME_CHECKS) && GetPluginTerjeStartScreen().HasCharacterWithName(fullName))
		{
			string ownerId;
			GetPluginTerjeStartScreen().FindCharacterByName(fullName, ownerId);
			if ((!player) || (!player.GetIdentity()) || (ownerId != player.GetIdentity().GetId()))
			{
				return false;
			}
		}
		
		return true;
	}
	
	// Same rules as the menu, and the name is written the way the menu writes it (first letter upper case, the rest lower
	// case), so another spelling can not get around the taken names.
	protected bool CheckName(inout string name)
	{
		int length = name.LengthUtf8();
		if ((length < m_inputLengthMin) || (length > m_inputLengthMax))
		{
			return false;
		}
		
		string filter = m_inputAllowedCharacters;
		filter.ToUpper();
		
		string result = string.Empty;
		for (int i = 0; i < length; i++)
		{
			string symbol = name.SubstringUtf8(i, 1);
			symbol.ToUpper();
			if (filter.IndexOf(symbol) == -1)
			{
				return false;
			}
			
			if (i > 0)
			{
				symbol.ToLower();
			}
			
			result += symbol;
		}
		
		name = result;
		return true;
	}
	
	override void Apply(PlayerBase player)
	{
		super.Apply(player);
		
		if (player && player.GetTerjeProfile() != null)
		{
			player.GetTerjeProfile().SetFirstName(m_outputFirstName);
			player.GetTerjeProfile().SetLastName(m_outputLastName);
			if (player.GetIdentity())
			{
				GetPluginTerjeStartScreen().CreateCharacterNameIndex(player.GetTerjeCharacterName(), player.GetIdentity().GetId());
			}
		}
	}
}
