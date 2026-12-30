class TerjeStartScreenContextSkills : TerjeStartScreenContextBase
{
	int m_inputPoints;
	
	ref map<string, int> m_outputPoints = new map<string, int>;
	
	override string GetPageName()
	{
		return "skills";
	}
	
	override bool Serialize(Serializer ctx)
	{
		if (!super.Serialize(ctx))
			return false;
		
		if (!ctx.Write(m_inputPoints))
			return false;
		
		int count = m_outputPoints.Count();
		if (!ctx.Write(count))
			return false;
		
		foreach (string key, int value : m_outputPoints)
		{
			if (!ctx.Write(key))
				return false;
			
			if (!ctx.Write(value))
				return false;
		}
		
		return true;
	}
	
	override bool Deserialize(Serializer ctx)
	{
		if (!super.Deserialize(ctx))
			return false;
		
		// The server keeps its own points
		int inputPoints;
		if (!ctx.Read(inputPoints))
			return false;
		
		if (!GetGame().IsDedicatedServer())
		{
			m_inputPoints = inputPoints;
		}
		
		int count;
		if (!ctx.Read(count))
			return false;
		
		m_outputPoints.Clear();
		for (int i = 0; i < count; i++)
		{
			string key;
			if (!ctx.Read(key))
				return false;
			
			int value;
			if (!ctx.Read(value))
				return false;
			
			m_outputPoints.Set(key, value);
		}
		
		return true;
	}
	
	override void Build(PlayerBase player)
	{
		super.Build(player);
		
		m_inputPoints = GetTerjeSettingInt(TerjeSettingsCollection.STARTSCREEN_SKILLS_PAGE_POINTS);
	}
	
	// The points limit was only in the client's menu, so a modified client could start with every
	// skill at max level. Same limits as the menu (TerjeStartScreenPageSkills.OnSkillItemChanged): 1 point per level.
	override bool ValidateClientChoice(PlayerBase player)
	{
		int total = 0;
		foreach (string skillId, int level : m_outputPoints)
		{
			TerjeSkillCfg skillCfg;
			if (!GetTerjeSkillsRegistry().FindSkill(skillId, skillCfg))
			{
				return false;
			}
			
			if ((level < 0) || (level > skillCfg.GetMaxLevel()))
			{
				return false;
			}
			
			total = total + level;
		}
		
		return total <= m_inputPoints;
	}
	
	override void Apply(PlayerBase player)
	{
		super.Apply(player);
		
		if (player && (player.GetTerjeSkills() != null) && (player.GetTerjeProfile() != null))
		{
			array<ref TerjeSkillCfg> skills();
			GetTerjeSkillsRegistry().GetSkills(skills);
			foreach (ref TerjeSkillCfg skill : skills)
			{
				int level;
				if (!m_outputPoints.Find(skill.GetId(), level))
				{
					level = 0;
				}
				
				player.GetTerjeSkills().SetSkillLevel(skill.GetId(), level, false);
			}
			
			player.GetTerjeProfile().SetSkillsSelectedFlag(2);
		}
	}
}