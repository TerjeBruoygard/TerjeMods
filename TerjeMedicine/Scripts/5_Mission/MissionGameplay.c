modded class MissionGameplay
{
	private float m_terjeScriptableAreaRecalculate;
	
	override void OnMissionStart()
	{
		super.OnMissionStart();
		m_terjeScriptableAreaRecalculate = 0;
		PPERequesterBank.GetRequester(PPERequesterBank.REQ_TERJEMED_CONCUSSION).Start();
		PPERequesterBank.GetRequester(PPERequesterBank.REQ_TERJEMED_OVERDOSE).Start();
		PPERequesterBank.GetRequester(PPERequesterBank.REQ_TERJEMED_PAIN).Start();
		PPERequesterBank.GetRequester(PPERequesterBank.REQ_TERJEMED_SLEEPING).Start();
		PPERequesterBank.GetRequester(PPERequesterBank.REQ_TERJEMED_PSYONIC).Start();
		
		// Fix PPEffect to 1
		GameOptions gameOptions = new GameOptions();
		if (gameOptions)
		{
			gameOptions.Initialize();
			ListOptionsAccess ppOption = ListOptionsAccess.Cast( gameOptions.GetOptionByType( OptionAccessType.AT_POSTPROCESS_EFFECTS ) );
			if (ppOption && ppOption.GetIndex() == 0)
			{
				ppOption.SetIndex( 1 );
				gameOptions.Apply();
			}
		}
	}
	
	override void OnMissionFinish()
	{
		super.OnMissionFinish();
		
		PPERequesterBank.GetRequester(PPERequesterBank.REQ_TERJEMED_CONCUSSION).Stop();
		PPERequesterBank.GetRequester(PPERequesterBank.REQ_TERJEMED_OVERDOSE).Stop();
		PPERequesterBank.GetRequester(PPERequesterBank.REQ_TERJEMED_PAIN).Stop();
		PPERequesterBank.GetRequester(PPERequesterBank.REQ_TERJEMED_SLEEPING).Stop();
		PPERequesterBank.GetRequester(PPERequesterBank.REQ_TERJEMED_PSYONIC).Stop();
	}
	
	override void OnUpdateTerjeCustomBadges(PlayerBase player, bool detailedDiseaseHudBadges, bool detailedHealingHudBadges)
	{
		super.OnUpdateTerjeCustomBadges(player, detailedDiseaseHudBadges, detailedHealingHudBadges);
		
		TerjePlayerStats stats = player.GetTerjeStats();
		if (!stats) return;
		
		// Notifiers
		if (m_Hud.TERJE_NOTIFIER_SLEEPING != -1)
		{
			m_Hud.DisplayNotifier(m_Hud.TERJE_NOTIFIER_SLEEPING, stats.GetSleepingTendency(), stats.GetSleepingLevel());
		}
		
		if (m_Hud.TERJE_NOTIFIER_MIND != -1)
		{
			m_Hud.DisplayNotifier(m_Hud.TERJE_NOTIFIER_MIND, stats.GetMindTendency(), stats.GetMindLevel());
		}
		
		if (m_Hud.TERJE_NOTIFIER_HAND != -1)
		{
			m_Hud.DisplayNotifier(m_Hud.TERJE_NOTIFIER_HAND, 0, stats.GetHandLevel());
		}
		
		// Badges (Deseases)
		m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_HEMATOMA, stats.GetHematomasCount());
		m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_BULLETWOUND, stats.GetBulletWounds());
		m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_STUBWOUND, stats.GetStubWounds());
		m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_CONTUSION, (int)stats.GetContusion());
		m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_VISCERA, (int)stats.GetViscera());
		
		if (detailedDiseaseHudBadges)
		{
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_PAIN, stats.GetPainLevel());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_OVERDOSE, stats.GetOverdoseLevel());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_ZVIRUS, stats.GetZVirusLevel());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_SEPSIS, stats.GetSepsisLevel());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_INFLUENZA, stats.GetInfluenzaLevel());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_HEATSTROKE, stats.GetHeatStrokeLevel());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_IRRITATEDEYES, stats.GetIrritatedEyesLevel());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_SILICOSIS, stats.GetSilicosisLevel());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_POISON, stats.GetPoisonLevel());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_BIOHAZARD, stats.GetBiohazardLevel());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_RABIES, stats.GetRabiesLevel());
		}
		
		// Badges (Medicine)
		if (!GetTerjeSettingBool(TerjeSettingsCollection.MEDICINE_ENABLE_DETAILED_SANITARY_DISPLAY))
		{
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_DISINFECTED, (int)stats.GetDisinfected());
		}
		m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_BANDAGED_CLEAN, stats.GetBandagesClean() + stats.GetSuturesBandagedClean());
		m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_BANDAGED_DIRTY, stats.GetBandagesDirty() + stats.GetSuturesBandagedDirty());
		m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_SUTURES_CLEAN, stats.GetSuturesClean());
		m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_SUTURES_DIRTY, stats.GetSuturesDirty());
		
		if (detailedHealingHudBadges)
		{
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_ANTIPOISON, stats.GetAntipoisonLevel());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_SALVE, (int)stats.GetSalve());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_PAINKILLER, stats.GetPainkillerLevel());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_HEMOSTATIC, (int)stats.GetHemostatic());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_BLOODREGEN, (int)stats.GetBloodRegen());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_ANTIDEPRESANT, stats.GetAntidepresantLevel());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_ANTIBIOTIC, stats.GetAntibioticLevel());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_ANTISEPSIS, (int)stats.GetAntisepsis());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_Z_ANTIDOT, (int)stats.GetZAntidot());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_ADRENALIN, (int)stats.GetAdrenalin());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_CONTUSSIONHEAL, (int)stats.GetContusionHeal());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_ANTIBIOHAZARD, stats.GetAntibiohazardLevel());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_VACINA_A, (int)stats.GetInfluenzaVacine());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_VACINA_B, (int)stats.GetZVirusVacine());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_VACINA_C, (int)stats.GetRabiesVacine());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_RABIES_CURE, (int)stats.GetRabiesCureLevel());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_GAIN_IMMUNITY, (int)stats.GetImmunityGain());
			m_Hud.DisplayBadge(m_Hud.TERJE_BADGE_GAIN_HEALTH, (int)stats.GetHealthExtraRegen());
		}
	}
	
	override void OnUpdateTerjeCustomGUI(PlayerBase player, float deltaTime)
	{
		super.OnUpdateTerjeCustomGUI(player, deltaTime);
		
		TerjePlayerStats stats = player.GetTerjeStats();
		if (!stats) return;
		
		float overdosedEffectMod = GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_OVERDOSE_VISUAL_EFFECTS);
		float overdosedEffectVal = Math.Clamp(((float)stats.GetOverdoseLevel() - 0.5) * 0.1, 0, 0.3);
		PPERequester_TerjeMedOverdose.Cast(PPERequesterBank.GetRequester(PPERequesterBank.REQ_TERJEMED_OVERDOSE)).SetOverdosedEffect(overdosedEffectVal, overdosedEffectMod);
		
		float painEffectMod = GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_PAIN_VISUAL_EFFECTS);
		float painEffectVal = Math.Clamp((float)stats.GetPainLevel() * 0.1, 0, 0.3);
		PPERequester_TerjeMedPain.Cast(PPERequesterBank.GetRequester(PPERequesterBank.REQ_TERJEMED_PAIN)).SetPainEffect(painEffectVal, painEffectMod);
		
		float concussionEffectMod = GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_CONTUSION_VISUAL_EFFECTS);
		float concussionEffectVal = Math.Clamp(((int)stats.GetContusion()) * 0.1, 0, 0.1);
		PPERequester_TerjeMedConcussion.Cast(PPERequesterBank.GetRequester(PPERequesterBank.REQ_TERJEMED_CONCUSSION)).SetConcussionEffect(concussionEffectVal, concussionEffectMod);
		
		int sleepingLevel = stats.GetSleepingLevel() - 4;
		int sleepingState = stats.GetSleepingState();
		float sleepingValue = Math.Max(Math.Clamp(sleepingLevel, 0, 0.6), Math.Clamp(sleepingState, 0, 0.98));
		PPERequester_TerjeMedSleeping.Cast(PPERequesterBank.GetRequester(PPERequesterBank.REQ_TERJEMED_SLEEPING)).SetSleepingEffect(sleepingValue);
		
		m_terjeScriptableAreaRecalculate = m_terjeScriptableAreaRecalculate - deltaTime;
		if (m_terjeScriptableAreaRecalculate < 0)
		{
			m_terjeScriptableAreaRecalculate = 1.0 / 30.0;
			float psionicEffectVal = GetTerjeScriptableAreas().CalculateTerjeEffectValue(player, "psionic");
			float psionicProtection = 1.0 - GetTerjeScriptableAreas().CalculatePlayerBodyProtection(player, "psionic", psionicEffectVal);
			float psionicEffectMod = GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_PSIONIC_AREAS_VISUAL_EFFECT);
			PPERequester_TerjeMedPsyonic.Cast(PPERequesterBank.GetRequester(PPERequesterBank.REQ_TERJEMED_PSYONIC)).SetPsyonicEffect(psionicEffectVal * psionicProtection, psionicEffectMod);
		}
		
		int mindStateLevel = stats.GetMindLevel();
		if (mindStateLevel >= 4)
		{
			float randomCheck = 0.05;
			if (mindStateLevel >= 5)
			{
				randomCheck = 0.25;
			}
			
			if (TerjeEvent(randomCheck * deltaTime) && GetTerjeSettingBool(TerjeSettingsCollection.MEDICINE_MIND_USE_RANDOM_GESTURES))
			{
				int action = Math.RandomInt(0, 8);
				if (action == 0)
				{
					if (Weapon_Base.Cast(player.GetItemInHands()))
					{
						player.TerjeRPCSingleParam("tm.mind.weaponfire", null, true);
					}
				}
				else if (action == 1)
				{
					if (player.GetEmoteManager().CanPlayEmote(EmoteConstants.ID_EMOTE_SUICIDE))
					{
						player.GetEmoteManager().CreateEmoteCBFromMenu(EmoteConstants.ID_EMOTE_SUICIDE);
					}
				}
				else if (!player.GetEmoteManager().IsEmotePlaying())
				{
					int emotesCount = player.GetEmoteManager().GetTotalEmotesCount();
					int emoteId = Math.RandomInt(0, emotesCount);
					int emoteKey = player.GetEmoteManager().GetEmoteKeyById(emoteId);
					if (player.GetEmoteManager().CanPlayEmote(emoteKey))
					{
						player.GetEmoteManager().CreateEmoteCBFromMenu(emoteKey);
					}
				}
			}
		}
		
		PPERequesterBank.GetRequester(PPERequesterBank.REQ_TERJEMED_CONCUSSION).SetRequesterUpdating(true);
		PPERequesterBank.GetRequester(PPERequesterBank.REQ_TERJEMED_OVERDOSE).SetRequesterUpdating(true);
		PPERequesterBank.GetRequester(PPERequesterBank.REQ_TERJEMED_PAIN).SetRequesterUpdating(true);
		PPERequesterBank.GetRequester(PPERequesterBank.REQ_TERJEMED_SLEEPING).SetRequesterUpdating(true);
		PPERequesterBank.GetRequester(PPERequesterBank.REQ_TERJEMED_PSYONIC).SetRequesterUpdating(true);
	}
}
