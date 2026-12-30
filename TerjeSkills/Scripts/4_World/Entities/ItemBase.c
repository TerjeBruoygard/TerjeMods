modded class ItemBase
{
	private float m_terjeSkillsDamageModifier = 1.0;
	
	override void EEHitBy(TotalDamageResult damageResult, int damageType, EntityAI source, int component, string dmgZone, string ammo, vector modelPos, float speedCoef)
	{
		if (g_Game && g_Game.IsDedicatedServer() && IsClothing())
		{
			float perkValue;
			float actualHP = GetHealth("", "Health");
			if (actualHP > 0)
			{
				PlayerBase ownerPlayer = PlayerBase.Cast(this.GetHierarchyRootPlayer());
				if (ownerPlayer && ownerPlayer.IsAlive() && ownerPlayer.GetTerjeSkills() != null && ownerPlayer.GetTerjeSkills().GetPerkValue("surv", "durequip", perkValue))
				{
					m_terjeSkillsDamageModifier = Math.Clamp(1.0 + perkValue, 0, 1);
					
					float actualDmg = damageResult.GetDamage("", "Health");
					if (actualDmg == actualDmg) //protection against NaN
					{
						actualDmg *= Math.Clamp(Math.AbsFloat(perkValue), 0, 1);
						if (actualDmg > 0)
						{
							AddHealth("", "Health", actualDmg);
						}
					}
				}
			}
		}
		
		super.EEHitBy(damageResult, damageType, source, component, dmgZone, ammo, modelPos, speedCoef);
		m_terjeSkillsDamageModifier = 1.0;
	}
	
	override bool DamageItemInCargo(float damage)
	{
		return super.DamageItemInCargo(damage * m_terjeSkillsDamageModifier);
	}
	
	override bool DamageItemAttachments(float damage)
	{
		return super.DamageItemAttachments(damage * m_terjeSkillsDamageModifier);
	}
}