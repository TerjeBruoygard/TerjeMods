enum TerjeMedicineWoundsMask
{
	TERJE_MED_WOUNDS_MASK_STUB = 0,
	TERJE_MED_WOUNDS_MASK_BULLET,
	TERJE_MED_WOUNDS_MASK_VISCERA,
	TERJE_MED_WOUNDS_MASK_SUTURE,
	TERJE_MED_WOUNDS_MASK_SUTURE_DIRTY,
	TERJE_MED_WOUNDS_MASK_DIRTYBANDAGE,
	TERJE_MED_WOUNDS_MASK_STUB_SURGERY
}

modded class PlayerBase
{
	private int m_terjeMedWoundsMask = 0;
	protected float m_terjeInfluenzaExposure = 0;
	protected float m_terjeInfluenzaExposureCooldown = 0;
	
	override void Init()
	{
		super.Init();
		RegisterNetSyncVariableInt("m_terjeMedWoundsMask");
	}
	
	override void OnTerjeRegisterModifiers(array<ref TerjePlayerModifierBase> modifiers)
	{
		super.OnTerjeRegisterModifiers(modifiers);
		
		modifiers.Insert(new TerjePlayerModifierPsionicScriptableAreas());
		modifiers.Insert(new TerjePlayerModifierSleeping());
		modifiers.Insert(new TerjePlayerModifierMind());
		modifiers.Insert(new TerjePlayerModifierHand());
		modifiers.Insert(new TerjePlayerModifierPain());
		modifiers.Insert(new TerjePlayerModifierSepsis());
		modifiers.Insert(new TerjePlayerModifierZVirus());
		modifiers.Insert(new TerjePlayerModifierPoison());
		modifiers.Insert(new TerjePlayerModifierInfluenza());
		modifiers.Insert(new TerjePlayerModifierHeatStroke());
		modifiers.Insert(new TerjePlayerModifierIrritatedEyes());
		modifiers.Insert(new TerjePlayerModifierSilicosis());
		modifiers.Insert(new TerjePlayerModifierOverdose());
		modifiers.Insert(new TerjePlayerModifierContusion());
		modifiers.Insert(new TerjePlayerModifierHemostatic());
		modifiers.Insert(new TerjePlayerModifierBloodRegen());
		modifiers.Insert(new TerjePlayerModifierHematomas());
		modifiers.Insert(new TerjePlayerModifierAdrenalin());
		modifiers.Insert(new TerjePlayerModifierDisinfected());
		modifiers.Insert(new TerjePlayerModifierComa());
		modifiers.Insert(new TerjePlayerModifierWounds());
		modifiers.Insert(new TerjePlayerModifierBiohazard());
		modifiers.Insert(new TerjePlayerModifierRabies());
		modifiers.Insert(new TerjePlayerModifierImmunity());
		modifiers.Insert(new TerjePlayerModifierHealthGain());
	}
	
	override bool HasTerjeHealings()
	{
		if (super.HasTerjeHealings())
		{
			return true;
		}
		
		TerjePlayerStats stats = GetTerjeStats();
		if (!stats) return false;
		
		if (stats.GetAntipoisonLevel())    return true;
		if (stats.GetSalve())              return true;
		if (stats.GetHealthExtraRegen())   return true;
		if (stats.GetPainkillerLevel())    return true;
		if (stats.GetHemostatic())         return true;
		if (stats.GetBloodRegen())         return true;
		if (stats.GetAntidepresantLevel()) return true;
		if (stats.GetAntibioticLevel())    return true;
		if (stats.GetAntisepsis())         return true;
		if (stats.GetZAntidot())           return true;
		if (stats.GetAdrenalin())          return true;
		if (stats.GetContusionHeal())      return true;
		if (stats.GetAntibiohazardLevel()) return true;
		if (stats.GetInfluenzaVacine())    return true;
		if (stats.GetZVirusVacine())       return true;
		if (stats.GetRabiesVacine())       return true;
		if (stats.GetRabiesCureLevel())    return true;
		if (stats.GetImmunityGain())       return true;
		
		return false;
	}
	
	override bool HasTerjeDisease()
	{
		if (super.HasTerjeDisease())
		{
			return true;
		}
		
		TerjePlayerStats stats = GetTerjeStats();
		if (!stats) return false;
		
		if (stats.GetZVirusLevel())     return true;
		if (stats.GetSepsisLevel())     return true;
		if (stats.GetRabiesLevel())     return true;
		if (stats.GetInfluenzaLevel())  return true;
		if (stats.GetHeatStrokeLevel()) return true;
		if (stats.GetIrritatedEyesLevel()) return true;
		if (stats.GetSilicosisLevel()) return true;
		if (stats.GetPoisonLevel())     return true;
		if (stats.GetBiohazardLevel())  return true;
		
		return false;
	}
	
	override bool IsBleeding()
	{
		return super.IsBleeding() || HasTerjeStubWounds() || HasTerjeSutures();
	}
	
	override float GetHealthRegenSpeed()
	{
		float healthRegenCommonModifier = GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_HEALTH_REGEN_COMMON_MODIFIER);
		if (HasTerjeSicknesOrInjures())
		{
			healthRegenCommonModifier = 0; // Do not heal when heavy injured
		}
		else if (GetTerjeSkills())
		{
			float perkQhealingMod;
			if (GetTerjeSkills().GetPerkValue("immunity", "qhealing", perkQhealingMod))
			{
				healthRegenCommonModifier *= 1.0 + perkQhealingMod;
			}
		}
		
		return super.GetHealthRegenSpeed() * healthRegenCommonModifier;
	}
	
	bool HasTerjeBleedingSelf()
	{
		return super.IsBleeding() || HasTerjeStubWoundsSelf() || HasTerjeSuturesSelf();
	}
	
	bool HasTerjeDirtyBandages()
	{
		return TerjeBitmaskHelper.GetBit(m_terjeMedWoundsMask, TerjeMedicineWoundsMask.TERJE_MED_WOUNDS_MASK_DIRTYBANDAGE);
	}
	
	bool HasTerjeDirtyBandagesSelf()
	{
		return (GetTerjeStats().GetBandagesDirty() > 0) || (GetTerjeStats().GetSuturesBandagedDirty() > 0);
	}
	
	bool HasTerjeSutures()
	{
		return TerjeBitmaskHelper.GetBit(m_terjeMedWoundsMask, TerjeMedicineWoundsMask.TERJE_MED_WOUNDS_MASK_SUTURE);
	}
	
	bool HasTerjeSuturesSelf()
	{
		return GetTerjeStats().GetSuturesTotal() > 0;
	}
	
	bool HasTerjeSuturesDirty()
	{
		return TerjeBitmaskHelper.GetBit(m_terjeMedWoundsMask, TerjeMedicineWoundsMask.TERJE_MED_WOUNDS_MASK_SUTURE_DIRTY);
	}
	
	bool HasTerjeSuturesDirtySelf()
	{
		return GetTerjeStats().GetSuturesDirty() > 0;
	}
	
	bool HasTerjeStubWounds()
	{
		return TerjeBitmaskHelper.GetBit(m_terjeMedWoundsMask, TerjeMedicineWoundsMask.TERJE_MED_WOUNDS_MASK_STUB);
	}
	
	bool HasTerjeStubWoundsSelf()
	{
		return GetTerjeStats().GetStubWounds() > 0;
	}
	
	bool HasTerjeBulletWounds()
	{
		return TerjeBitmaskHelper.GetBit(m_terjeMedWoundsMask, TerjeMedicineWoundsMask.TERJE_MED_WOUNDS_MASK_BULLET);
	}
	
	bool HasTerjeBulletWoundsSelf()
	{
		return GetTerjeStats().GetBulletWounds() > 0;
	}
	
	bool HasTerjeViscera()
	{
		return TerjeBitmaskHelper.GetBit(m_terjeMedWoundsMask, TerjeMedicineWoundsMask.TERJE_MED_WOUNDS_MASK_VISCERA);
	}
	
	bool HasTerjeVisceraSelf()
	{
		return GetTerjeStats().GetViscera();
	}
	
	bool HasTerjeStubReadyToSurgery()
	{
		return TerjeBitmaskHelper.GetBit(m_terjeMedWoundsMask, TerjeMedicineWoundsMask.TERJE_MED_WOUNDS_MASK_STUB_SURGERY);
	}
	
	bool HasTerjeStubReadyToSurgerySelf()
	{
		return (GetTerjeStats().GetBandagesTotal() > 0) || (GetTerjeStats().GetStubWounds() > 0);
	}
	
	override bool HasTerjeSicknesOrInjures()
	{
		if (super.HasTerjeSicknesOrInjures())
		{
			return true;
		}
		
		TerjePlayerStats stats = GetTerjeStats();
		if (!stats) return false;
		
		if (stats.GetHematomasCount() >= TerjeMedicineConstants.HEMATOMAS_BAD_COUNT) 
		{
			return true;
		}
		if (stats.GetViscera())                return true;
		if (stats.GetBulletWounds() > 3)       return true;
		if (stats.GetStubWounds() > 3)         return true;
		if (stats.GetPainLevel() > 1)          return true;
		if (stats.GetSepsisLevel() > 1)        return true;
		if (stats.GetZVirusLevel() > 1)        return true;
		if (stats.GetInfluenzaLevel() > 2)     return true;
		if (stats.GetHeatStrokeLevel() > 2)    return true;
		if (stats.GetIrritatedEyesLevel() > 1) return true;
		if (stats.GetSilicosisLevel() > 2)     return true;
		if (stats.GetOverdoseLevel() > 2)      return true;
		if (stats.GetMindLevel() > 3)          return true;
		
		return false;
	}
	
	bool IsStayingInBlock()
	{
		if (m_MeleeFightLogic)
		{
			return m_MeleeFightLogic.IsInBlock();
		}
		
		return false;
	}
	
	bool IsFaceBlocked(bool mouthOnly)
	{
		ref ItemBase itemCheck = GetItemOnSlot("Mask");
		if (itemCheck)
		{
			if (mouthOnly)
			{
				bool skipMaskCondition = false;
				string itemMaskType = itemCheck.GetType();
				if (itemMaskType.IndexOf("Balaclava3Holes_") == 0)
				{
					skipMaskCondition = true;
				}
				
				if (!skipMaskCondition)
				{
					return true;
				}
			}
			else
			{
				return true;
			}
		}
		
		itemCheck = GetItemOnSlot("Headgear");
		if (itemCheck)
		{
			string configPathNoMask = "CfgVehicles " + itemCheck.GetType() +  " noMask";
			if (GetTerjeGameConfig().ConfigIsExisting(configPathNoMask))
			{
				if (GetTerjeGameConfig().ConfigGetInt(configPathNoMask) == 1)
				{
					return true;
				}
			}
		}
		
		return false;
	}
	
	void UpdateTerjeWoundsBitmask()
	{
		if (g_Game.IsDedicatedServer())
		{
			int bitmask = m_terjeMedWoundsMask;
			bitmask = TerjeBitmaskHelper.SetBit(bitmask, TerjeMedicineWoundsMask.TERJE_MED_WOUNDS_MASK_STUB, HasTerjeStubWoundsSelf());
			bitmask = TerjeBitmaskHelper.SetBit(bitmask, TerjeMedicineWoundsMask.TERJE_MED_WOUNDS_MASK_BULLET, HasTerjeBulletWoundsSelf());
			bitmask = TerjeBitmaskHelper.SetBit(bitmask, TerjeMedicineWoundsMask.TERJE_MED_WOUNDS_MASK_VISCERA, HasTerjeVisceraSelf());
			bitmask = TerjeBitmaskHelper.SetBit(bitmask, TerjeMedicineWoundsMask.TERJE_MED_WOUNDS_MASK_SUTURE, HasTerjeSuturesSelf());
			bitmask = TerjeBitmaskHelper.SetBit(bitmask, TerjeMedicineWoundsMask.TERJE_MED_WOUNDS_MASK_SUTURE_DIRTY, HasTerjeSuturesDirtySelf());
			bitmask = TerjeBitmaskHelper.SetBit(bitmask, TerjeMedicineWoundsMask.TERJE_MED_WOUNDS_MASK_DIRTYBANDAGE, HasTerjeDirtyBandagesSelf());
			bitmask = TerjeBitmaskHelper.SetBit(bitmask, TerjeMedicineWoundsMask.TERJE_MED_WOUNDS_MASK_STUB_SURGERY, HasTerjeStubReadyToSurgerySelf());
			
			if (m_terjeMedWoundsMask != bitmask)
			{
				m_terjeMedWoundsMask = bitmask;
				SetSynchDirty();
			}
		}
	}
	
	override void OnCallTerjeVomitSymptom(SymptomBase symptom, float duration, float drainForce)
	{
		super.OnCallTerjeVomitSymptom(symptom, duration, drainForce);
		
		if (g_Game && g_Game.IsDedicatedServer() && GetTerjeStats())
		{
			float poisonValue = GetTerjeStats().GetPoisonValue();
			if (poisonValue > 2)
			{
				float poisonDecrement = GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_POISON_VOMIT_AGENTS_LOSE);
				GetTerjeStats().SetPoisonValue(GetTerjeStats().GetPoisonValue() - (poisonDecrement * drainForce));
			}
		}
	}
	
	override void EEKilled(Object killer)
	{
		super.EEKilled(killer);
		
		EntityAI entityKiller = EntityAI.Cast(killer);
		if (entityKiller)
		{
			PlayerBase killerPlayer = PlayerBase.Cast(entityKiller.GetHierarchyRootPlayer());
			if (killerPlayer && killerPlayer.GetTerjeStats() != null)
			{
				float safeDist;
				float mindDegValue;
				float mindDegTime;
				if (this.GetIdentity())
				{
					safeDist = GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_PLAYER_KILLING_MIND_DEG_SAFEDIST);
					mindDegValue = GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_PLAYER_KILLING_MIND_DEG_VALUE);
					mindDegTime = GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_PLAYER_KILLING_MIND_DEG_TIME);
				}
				else
				{
					safeDist = GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_AI_KILLING_MIND_DEG_SAFEDIST);
					mindDegValue = GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_AI_KILLING_MIND_DEG_VALUE);
					mindDegTime = GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_AI_KILLING_MIND_DEG_TIME);
				}
				
				if (vector.Distance(killerPlayer.GetWorldPosition(), this.GetWorldPosition()) < safeDist)
				{
					killerPlayer.GetTerjeStats().AddMindDegradation(mindDegValue, mindDegTime);
				}
			}
		}
	}
	
	override void SetActionsRemoteTarget(out TInputActionMap InputActionMap)
	{
		AddAction(ActionStethoscopeInspect, InputActionMap);
		AddAction(ActionTerjeBodyDrag, InputActionMap);
		super.SetActionsRemoteTarget(InputActionMap);
	}
	
	override bool Consume(PlayerConsumeData data)
	{
		// Read before the bite: vanilla moves the item's agents into the stomach inside super.Consume.
		bool influenzaOnItem = false;
		if (g_Game && g_Game.IsDedicatedServer() && data && data.m_Source)
		{
			influenzaOnItem = (data.m_Source.GetAgents() & eAgents.INFLUENZA) != 0;
		}

		if (super.Consume(data))
		{	
			if (g_Game && g_Game.IsDedicatedServer())
			{
				if (HasBloodyHands() && !GetItemOnSlot("Gloves"))
				{
					if (TerjeEvent(GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_POISON_DIRTY_HANDS_CONSUME_CHANCE)))
					{
						InsertAgent(eAgents.FOOD_POISON, data.m_Amount * GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_POISON_DIRTY_HANDS_CONSUME_AMOUNT));
					}
				}
				if (data && data.m_Source)
				{
					OnTerjeInfluenzaConsume(data.m_Source, influenzaOnItem);
				}
			}
			
			return true;
		}
		
		return false;
	}
	
	// Influenza contagion. The agent pool cannot carry it: TerjePlayerModifierInfluenza converts and removes
	// the vanilla agents every tick, so vanilla's spreading (cough, sneeze, eating after someone) finds nothing.
	// Here the illness itself decides: a player with influenza level 1 or more is contagious.
	bool IsTerjeInfluenzaContagious()
	{
		return GetTerjeStats() && GetTerjeStats().GetInfluenzaValue() >= 1.0;
	}

	// A chance to catch influenza from someone else. TerjePlayerModifierInfluenza rolls it on its next tick,
	// with the same immunity, cold resistance perk and vaccine rules as catching it from the cold.
	void AddTerjeInfluenzaExposure(float chance)
	{
		if (chance <= 0 || !g_Game)
		{
			return;
		}

		float now = g_Game.GetTime() * 0.001;
		if (now < m_terjeInfluenzaExposureCooldown)
		{
			return;
		}

		m_terjeInfluenzaExposureCooldown = now + GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_INFLUENZA_CONTAGION_COOLDOWN);
		m_terjeInfluenzaExposure = Math.Max(m_terjeInfluenzaExposure, chance);
	}

	float TakeTerjeInfluenzaExposure()
	{
		float result = m_terjeInfluenzaExposure;
		m_terjeInfluenzaExposure = 0;
		return result;
	}

	// Eating or drinking after an infected player is a chance to catch it; an infected player leaves it on what
	// they eat or drink from (it fades, see ItemBase).
	protected void OnTerjeInfluenzaConsume(ItemBase item, bool influenzaOnItem)
	{
		if (!GetTerjeSettingBool(TerjeSettingsCollection.MEDICINE_INFLUENZA_CONTAGION_ENABLED))
		{
			return;
		}

		if (influenzaOnItem)
		{
			AddTerjeInfluenzaExposure(GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_INFLUENZA_CONTAGION_FOOD_CHANCE));
		}

		if (IsTerjeInfluenzaContagious() && item.GetQuantity() > 0)
		{
			item.InsertAgent(eAgents.INFLUENZA, 1);
		}
	}

	// Vanilla calls this on the server when a cough, sneeze or laugh plays. Vanilla's own part passes the
	// agents of the pool (empty here); this rolls for every player in range of an infected one.
	override void SpreadAgentsEx(float distance = 3, float chance = 0.25)
	{
		super.SpreadAgentsEx(distance, chance);

		if (!CanTerjeSpreadInfluenzaByAir())
		{
			return;
		}

		array<Man> players = new array<Man>;
		g_Game.GetPlayers(players);
		foreach (Man man : players)
		{
			SpreadTerjeInfluenzaByAir(PlayerBase.Cast(man), distance);
		}
	}

	bool CanTerjeSpreadInfluenzaByAir()
	{
		if (!g_Game || !g_Game.IsDedicatedServer() || !IsAlive() || !IsTerjeInfluenzaContagious())
		{
			return false;
		}

		if (!GetTerjeSettingBool(TerjeSettingsCollection.MEDICINE_INFLUENZA_CONTAGION_ENABLED))
		{
			return false;
		}

		return GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_INFLUENZA_CONTAGION_AIR_CHANCE) > 0;
	}

	// One player in range of this player's cough or sneeze.
	void SpreadTerjeInfluenzaByAir(PlayerBase target, float distance)
	{
		if (!target || target == this || !target.IsAlive())
		{
			return;
		}

		if (vector.DistanceSq(GetWorldPosition(), target.GetWorldPosition()) >= distance * distance)
		{
			return;
		}

		// Vanilla's AGT_AIRBOURNE_BIOLOGICAL formula: masks on both sides.
		float protection = 1.0 - ((1.0 - GetTerjeAirborneProtection(target)) * (1.0 - GetTerjeAirborneProtection(this)));
		float airChance = GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_INFLUENZA_CONTAGION_AIR_CHANCE);
		target.AddTerjeInfluenzaExposure(airChance * Math.Clamp(1.0 - protection, 0, 1));
	}

	// Biological protection of the mask and headgear, read the way vanilla does for airborne agents.
	static float GetTerjeAirborneProtection(Man man)
	{
		if (!man)
		{
			return 0;
		}

#ifdef DAYZ_1_29
		float protection = PluginTransmissionAgents.GetProtectionLevelEx(DEF_BIOLOGICAL, InventorySlots.MASK, man);
#else
		float mask = PluginTransmissionAgents.GetProtectionLevelCachedEquipment(DEF_BIOLOGICAL, ECachedEquipmentItemCategory.MASK, man);
		float headgear = PluginTransmissionAgents.GetProtectionLevelCachedEquipment(DEF_BIOLOGICAL, ECachedEquipmentItemCategory.EYEWEAR | ECachedEquipmentItemCategory.MASK, man);
		float protection = Math.Max(mask, headgear);
#endif
		return Math.Clamp(protection, 0, 1);
	}
 	
	override void OnTerjeRPC(PlayerIdentity sender, string id, ParamsReadContext ctx)
	{
		super.OnTerjeRPC(sender, id, ctx);

		if (id == "tm.mind.weaponfire")
		{
			if (g_Game.IsDedicatedServer())
			{
				// Only the player's own client, in the state in which it asks for this (MissionGameplay.c)
				if (!sender || !GetIdentity() || sender.GetId() != GetIdentity().GetId())
				{
					return;
				}
				
				if (!GetTerjeSettingBool(TerjeSettingsCollection.MEDICINE_MIND_USE_RANDOM_GESTURES))
				{
					return;
				}
				
				if (!GetTerjeStats() || GetTerjeStats().GetMindLevel() < 4)
				{
					return;
				}
				
				Weapon_Base weapon;
				if (Weapon_Base.CastTo(weapon, GetItemInHands()))
				{
					if (!weapon.IsJammed() && !weapon.IsDamageDestroyed() && weapon.CanFire())
					{
						weapon.ProcessWeaponEvent(new WeaponEventTrigger);
					}
				}
			}
			return;
		}
		else if (id == "tm.body.drag")
		{
			// Server -> client only, the server moves the body itself
			if (g_Game.IsDedicatedServer())
			{
				return;
			}
			
			Param2<vector, vector> dragPayload;
			if (!ctx.Read(dragPayload))
				return;
			
			g_Game.GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(this.OnTerjeBodyDragProgress);
			OnTerjeBodyDragProgress(dragPayload.param1, dragPayload.param2, g_Game.GetTime());
		}
	}
	
	void OnTerjeBodyDragProgress(vector from, vector to, int startTime)
	{
		if (GetTerjeMaintenanceMode())
		{
			return;
		}
		
		if (!IsAlive())
		{
			ResetDeathCooldown();
			DisableSimulation(false);
		}
		
		if (g_Game)
		{
			if (g_Game.IsDedicatedServer())
			{
				SetPosition(to);
			}
			else
			{
				float progress = ((float)(g_Game.GetTime() - startTime)) * 0.002;
				SetPosition(vector.Lerp(from, to, Math.Clamp(progress, 0, 1)));
				if (progress < 1.0)
				{
					g_Game.GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(this.OnTerjeBodyDragProgress, 15, false, from, to, startTime);
				}
			}
		}
	}
}
