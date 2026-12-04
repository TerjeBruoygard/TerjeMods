modded class PlayerBase
{
	private int m_terjeRadiationSynch = 0;
	private int m_terjeAbsoluteRadProtection = -1;
	
	override void Init()
	{
		super.Init();
		RegisterNetSyncVariableInt("m_terjeRadiationSynch", 0, TerjeRadiationConstants.RADIATION_PLAYER_ACCUMULATOR_SYNCH_MAX);
	}
	
	override void OnTerjeRegisterModifiers(array<ref TerjePlayerModifierBase> modifiers)
	{
		super.OnTerjeRegisterModifiers(modifiers);
		
		modifiers.Insert(new TerjePlayerModifierRadioactiveScriptableAreas());
		modifiers.Insert(new TerjePlayerModifierRadiation());
	}
	
	override bool HasTerjeHealings()
	{
		if (super.HasTerjeHealings())
		{
			return true;
		}
		if (GetTerjeStats() != null)
		{
			if (GetTerjeStats().GetAntiradLevel()) return true;
		}
		
		return false;
	}
	
	override bool HasTerjeDisease()
	{
		if (super.HasTerjeDisease())
		{
			return true;
		}
		if (GetTerjeStats() != null)
		{
			if (GetTerjeStats().GetRadiationLevel()) return true;
		}
		
		return false;
	}
	
	override bool AddTerjeRadiation(float rAmount)
	{
		return AddTerjeRadiationAdvanced(rAmount, -1, false);
	}
	
	override bool AddTerjeRadiationAdvanced(float rAmount, float environmentRadiation, bool ignoreProtection)
	{
		if (g_Game.IsDedicatedServer() && IsAlive() && GetTerjeStats() != null)
		{
			if (m_terjeAbsoluteRadProtection == -1)
			{
				PluginTerjeScriptableAreas plugin = GetTerjeScriptableAreas();
				if (plugin && plugin.HasAbsoluteCustomProtectionOfType(this, "radiation"))
				{
					m_terjeAbsoluteRadProtection = 1;
				}
				else
				{
					m_terjeAbsoluteRadProtection = 0;
				}
			}
			
			if (m_terjeAbsoluteRadProtection == 1)
			{
				return false;
			}
			
			if (rAmount > 0 && !ignoreProtection)
			{
				rAmount *= (1.0 - Math.Clamp(GetTerjeRadiationProtection(environmentRadiation), 0, 1));
			}
			
			if (rAmount != 0)
			{
				GetTerjeStats().SetRadiationAccumulated(GetTerjeStats().GetRadiationAccumulated() + rAmount);
				if (rAmount < 0)
				{
					// Cleaning (decontamination shower, washing) removes the radioactive contamination from the body as well.
					GetTerjeStats().SetRadiationBody(GetTerjeStats().GetRadiationBody() + rAmount);
				}
			}

			return true;
		}
		
		return super.AddTerjeRadiationAdvanced(rAmount, environmentRadiation, ignoreProtection);
	}
	
	override float GetTerjeRadiation()
	{
		if (IsAlive() && GetTerjeStats() != null)
		{
			if (g_Game.IsDedicatedServer())
			{
				return GetTerjeStats().GetRadiationAccumulated();
			}
			else
			{
				return m_terjeRadiationSynch * TerjeRadiationConstants.RADIATION_PLAYER_ACCUMULATOR_SYNCH_DIVIDER;
			}
		}
		
		return super.GetTerjeRadiation();
	}

	float GetTerjeRadiationBody()
	{
		// Radioactive contamination accumulated on the player body. On the client it is folded
		// into the synchronized radiation value, so it is only read separately on the server.
		if (g_Game.IsDedicatedServer() && IsAlive() && GetTerjeStats() != null)
		{
			return GetTerjeStats().GetRadiationBody();
		}

		return 0;
	}

	override float GetTerjeRadiationAdvanced(bool body, bool itemInHands, bool equipment)
	{
		float result = 0;
		if (body)
		{
			result = Math.Max(result, GetTerjeRadiation());
			result = Math.Max(result, GetTerjeRadiationBody());
		}
		
		if (itemInHands)
		{
			ItemBase inHands = GetItemInHands();
			if (inHands)
			{
				result = Math.Max(result, inHands.GetTerjeRadiation());
			}
		}
		
		if (equipment)
		{
			ItemBase attachment;
			int attCount = GetInventory().AttachmentCount();
			for ( int attIdx = 0; attIdx < attCount; attIdx++ )
			{
				if (ItemBase.CastTo(attachment, GetInventory().GetAttachmentFromIndex( attIdx )) && attachment)
				{
					result = Math.Max(result, attachment.GetTerjeRadiation());
				}
			}
		}
		
		return result;
	}
	
	override float GetTerjeRadiationProtection(float environmentRadiation)
	{
		float protection = GetTerjeScriptableAreas().CalculatePlayerBodyProtection(this, "radiation", environmentRadiation);
		if (GetTerjeSkills())
		{
			float perkRadresMod;
			if (GetTerjeSkills().GetPerkValue("immunity", "radres", perkRadresMod))
			{
				protection += (1.0 - protection) * perkRadresMod;
			}
		}
		
		return Math.Clamp(protection, 0, 1);
	}

	override bool HasTerjeSicknesOrInjures()
	{
		if (super.HasTerjeSicknesOrInjures())
		{
			return true;
		}
		
		if (GetTerjeStats() != null)
		{
			if (GetTerjeStats().GetRadiationLevel() > 0) 
			{
				return true;
			}
		}
		
		return false;
	}

	void UpdateTerjeRadiationAccumulated()
	{
		if (g_Game.IsDedicatedServer() && IsAlive() && GetTerjeStats() != null)
		{
			int newValue = (int)Math.Round(Math.Max(GetTerjeStats().GetRadiationAccumulated(), GetTerjeStats().GetRadiationBody()) / TerjeRadiationConstants.RADIATION_PLAYER_ACCUMULATOR_SYNCH_DIVIDER);
			if (m_terjeRadiationSynch != newValue)
			{
				m_terjeRadiationSynch = newValue;
				SetSynchDirty();
			}
		}
	}
	
	override void SetActions(out TInputActionMap InputActionMap)
	{
		super.SetActions(InputActionMap);
		AddAction(ActionTurnOnTerjeRadTentStatic, InputActionMap);
		AddAction(ActionTurnOffTerjeRadTentStatic, InputActionMap);
	}
}
