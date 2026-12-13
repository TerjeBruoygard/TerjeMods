class TerjePlayerModifierHeatStroke : TerjePlayerModifierBase
{
	// Original heatstroke thresholds, based on thermal bias.
	private static const float HEATSTROKE_STAGE1_THRESHOLD = 0.0;
	private static const float HEATSTROKE_STAGE2_THRESHOLD = 0.4;
	private static const float HEATSTROKE_STAGE3_THRESHOLD = 0.6;
	private static const float HEATSTROKE_STAGE4_THRESHOLD = 0.85;
	private static const float HEATSTROKE_STAGE2_DEACTIVATION_BUFFER = 0.02;
	
	// Water and energy drain.
	private static const float WATER_DRAIN_FROM_FEVER_ST1 = 0.35;
	private static const float WATER_DRAIN_FROM_FEVER_ST2 = 0.5;
	private static const float WATER_DRAIN_FROM_FEVER_ST3 = 0.75;
	private static const int WATER_DRAIN_FROM_VOMIT = 70;
	private static const int ENERGY_DRAIN_FROM_VOMIT = 55;
	
	// Vomiting.
	private static const float VOMIT_OCCURRENCES_MIN = 1.0;
	private static const float VOMIT_OCCURRENCES_MAX = 2.0;
	
	// Unconsciousness.
	private static const float UNCONSCIOUSNESS_LENGTH_MIN = 5.0;
	private static const float UNCONSCIOUSNESS_LENGTH_MAX = 10.0;
	private static const float UNCONSCIOUSNESS_EVENT_INTERVAL_MIN = 60.0;
	private static const float UNCONSCIOUSNESS_EVENT_INTERVAL_MAX = 120.0;
	private static const float SHOCK_ACTIVATION_THRESHOLD_MIN = 90.0;
	
	// Health damage per second at the corresponding thermal-bias severity.
	private static const float HEALTH_DAMAGE_MIN = 0.01;
	private static const float HEALTH_DAMAGE_MAX = 0.15;
	
	private float m_VomitExhaustionTimer;
	private bool m_VomitExhaustionActive;
	
	private bool m_CanFaintEffectFadeIn;
	private bool m_CanFaintEffectFadeOut;
	private bool m_FaintEffectActive;
	private float m_FaintEffectTimer;
	private float m_UnconsciousnessActiveTimer;
	private float m_UnconsciousnessInactiveTimer;
	private float m_NextUnconsciousnessEvent;
	private ref SymptomBase m_FaintSymptom;
	
	private int m_lastSicknessLevel = -1;
	
	override void OnServerFixedTick(PlayerBase player, float deltaTime)
	{
		if (!player || !player.IsAlive())
			return;
		
		TerjePlayerStats stats = player.GetTerjeStats();
		if (!stats) return;
		
		if (GetTerjeSettingBool(TerjeSettingsCollection.MEDICINE_HEATSTROKE_ENABLED) == false)
		{
			stats.SetHeatStrokeValue(0);
			return;
		}
		
		float thermalBias = Math.Clamp(player.GetThermalBiasHandler().Get(), 0.0, 1.0);
		float heatStrokeValue = stats.GetHeatStrokeValue();
		
		TERJE_GetHeatStrokeStage(thermalBias, heatStrokeValue, heatStrokeValue, deltaTime);
		
		stats.SetHeatStrokeValue(heatStrokeValue);
		int heatStrokeLevel = (int)heatStrokeValue;
		
		TERJE_HeatStrokeStart(heatStrokeLevel, player);
		TERJE_HeatStrokeSymptoms(heatStrokeLevel, thermalBias, player, deltaTime);
	}
	
	// Convert the original thermal-bias thresholds into four severity stages.
	void TERJE_GetHeatStrokeStage(float thermalBias, float sicknessValueIn, out float sicknessValue, float deltaTime)
	{
		sicknessValue = sicknessValueIn;
		
		float heatStrokeIncPerSec = 0;
		float heatStrokeDecPerSec = 0;
		GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_HEATSTROKE_INC_PER_SEC, heatStrokeIncPerSec)
		GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_HEATSTROKE_DEC_PER_SEC, heatStrokeDecPerSec)
		
		float tempModifier = heatStrokeDecPerSec * -1;
		if (thermalBias > HEATSTROKE_STAGE4_THRESHOLD && sicknessValue <= 4.5)
		{
			tempModifier = heatStrokeIncPerSec;
		}
		else if (thermalBias > HEATSTROKE_STAGE3_THRESHOLD && sicknessValue <= 3.5)
		{
			tempModifier = heatStrokeIncPerSec;
		}
		else if (thermalBias > HEATSTROKE_STAGE2_THRESHOLD && sicknessValue <= 2.5)
		{
			tempModifier = heatStrokeIncPerSec;
		}
		// Preserve the original stage-2 deactivation buffer (0.02).
		else if (m_lastSicknessLevel >= 2 && thermalBias >= (HEATSTROKE_STAGE2_THRESHOLD - HEATSTROKE_STAGE2_DEACTIVATION_BUFFER) && sicknessValue <= 2.5)
		{
			tempModifier = heatStrokeIncPerSec;
		}
		else if (thermalBias > HEATSTROKE_STAGE1_THRESHOLD && sicknessValue <= 1.5)
		{
			tempModifier = heatStrokeIncPerSec;
		}
		
		sicknessValue += (tempModifier * deltaTime);
		sicknessValue = Math.Clamp(sicknessValue, 0, 5);
	}
	
	void TERJE_HeatStrokeStart(int sicknessLevel, PlayerBase player)
	{
		if (m_lastSicknessLevel < 0) m_lastSicknessLevel = 0;
		if (sicknessLevel == m_lastSicknessLevel) return;
		
		// Stage 2 activation/deactivation effects.
		if (m_lastSicknessLevel < 2 && sicknessLevel >= 2)
		{
			player.GetSymptomManager().QueueUpSecondarySymptom(SymptomIDs.SYMPTOM_FEVERBLUR);
			player.GetStaminaHandler().ActivateRecoveryModifier(EStaminaMultiplierTypes.DISEASE_PNEUMONIA);
			player.GetStaminaHandler().ActivateDepletionModifier(EStaminaMultiplierTypes.DISEASE_PNEUMONIA);
		}
		else if (m_lastSicknessLevel >= 2 && sicknessLevel < 2)
		{
			player.GetSymptomManager().RemoveSecondarySymptom(SymptomIDs.SYMPTOM_FEVERBLUR);
			player.GetStaminaHandler().DeactivateRecoveryModifier(EStaminaMultiplierTypes.DISEASE_PNEUMONIA);
			player.GetStaminaHandler().DeactivateDepletionModifier(EStaminaMultiplierTypes.DISEASE_PNEUMONIA);
		}
		
		// Stage 3 has its own temporary exhaustion state.
		if (m_lastSicknessLevel >= 3 && sicknessLevel < 3)
		{
			TERJE_StopVomitExhaustion(player);
		}
		
		// Stage 4 fainting effect setup and cleanup.
		if (m_lastSicknessLevel < 4 && sicknessLevel >= 4)
		{
			TERJE_StartCriticalHeatStroke(player);
		}
		else if (m_lastSicknessLevel >= 4 && sicknessLevel < 4)
		{
			TERJE_StopCriticalHeatStroke(player);
		}
		
		m_lastSicknessLevel = sicknessLevel;
	}
	
	void TERJE_HeatStrokeSymptoms(int heatStrokeStage, float thermalBias, PlayerBase player, float deltaTime)
	{
		PlayerStat<float> waterStat = player.GetStatWater();
		PlayerStat<float> energyStat = player.GetStatEnergy();
		
		// Stage 1: initial dehydration.
		if (heatStrokeStage == 1)
			waterStat.Add(-WATER_DRAIN_FROM_FEVER_ST1 * deltaTime);
		
		// Stage 2: stronger dehydration and hot flashes.
		if (heatStrokeStage == 2)
		{
			float hotSymptomChance = Math.Lerp(2.0, 10.0, thermalBias);
			hotSymptomChance = (hotSymptomChance / 500.0) * deltaTime;
			
			if (Math.RandomFloat01() < hotSymptomChance)
				player.GetSymptomManager().QueueUpPrimarySymptom(SymptomIDs.SYMPTOM_HOT);
			
			waterStat.Add(-WATER_DRAIN_FROM_FEVER_ST2 * deltaTime);
		}
		
		// Stage 3: severe dehydration and vomiting.
		if (heatStrokeStage == 3)
		{
			waterStat.Add(-WATER_DRAIN_FROM_FEVER_ST3 * deltaTime);
			TERJE_ProcessVomiting(thermalBias, player, waterStat, energyStat, deltaTime);
			TERJE_ProcessVomitExhaustion(thermalBias, player, deltaTime);
		}
		
		// Stage 4: critical health damage, fainting and unconsciousness.
		if (heatStrokeStage == 4)
			TERJE_ProcessCriticalHeatStroke(thermalBias, player, deltaTime);
	}
	
	void TERJE_ProcessVomiting(float thermalBias, PlayerBase player, PlayerStat<float> waterStat, PlayerStat<float> energyStat, float deltaTime)
	{
		float thermalBiasRemapped = Math.Remap(HEATSTROKE_STAGE3_THRESHOLD, 1.0, 0.0, 1.0, thermalBias);
		float vomitChance = Math.Lerp(VOMIT_OCCURRENCES_MIN, VOMIT_OCCURRENCES_MAX, thermalBiasRemapped);
		vomitChance = (vomitChance / 900.0) * deltaTime;
		
		if (Math.RandomFloat01() >= vomitChance)
			return;
		
		SymptomBase symptom = player.GetSymptomManager().QueueUpPrimarySymptom(SymptomIDs.SYMPTOM_VOMIT);
		if (!symptom)
			return;
		
		CachedObjectsParams.PARAM1_FLOAT.param1 = 10.0;
		symptom.SetParam(CachedObjectsParams.PARAM1_FLOAT);
		
		if (waterStat.Get() > WATER_DRAIN_FROM_VOMIT)
			waterStat.Add(-WATER_DRAIN_FROM_VOMIT);
		
		if (energyStat.Get() > ENERGY_DRAIN_FROM_VOMIT)
			energyStat.Add(-ENERGY_DRAIN_FROM_VOMIT);
		
		player.GetStaminaHandler().ActivateRecoveryModifier(EStaminaMultiplierTypes.VOMIT_EXHAUSTION);
		player.GetStaminaHandler().ActivateDepletionModifier(EStaminaMultiplierTypes.VOMIT_EXHAUSTION);
		
		m_VomitExhaustionActive = true;
		m_VomitExhaustionTimer = 0.0;
	}
	
	void TERJE_ProcessVomitExhaustion(float thermalBias, PlayerBase player, float deltaTime)
	{
		if (!m_VomitExhaustionActive)
			return;
		
		m_VomitExhaustionTimer += deltaTime;
		
		float thermalBiasRemapped = Math.Remap(HEATSTROKE_STAGE3_THRESHOLD, 1.0, 0.0, 1.0, thermalBias);
		if (m_VomitExhaustionTimer >= 30.0 * thermalBiasRemapped)
			TERJE_StopVomitExhaustion(player);
	}
	
	void TERJE_StopVomitExhaustion(PlayerBase player)
	{
		if (!m_VomitExhaustionActive)
			return;
		
		player.GetStaminaHandler().DeactivateRecoveryModifier(EStaminaMultiplierTypes.VOMIT_EXHAUSTION);
		player.GetStaminaHandler().DeactivateDepletionModifier(EStaminaMultiplierTypes.VOMIT_EXHAUSTION);
		m_VomitExhaustionActive = false;
		m_VomitExhaustionTimer = 0.0;
	}
	
	void TERJE_StartCriticalHeatStroke(PlayerBase player)
	{
		m_CanFaintEffectFadeIn = true;
		m_CanFaintEffectFadeOut = false;
		m_FaintEffectActive = false;
		m_FaintEffectTimer = 0.0;
		m_UnconsciousnessActiveTimer = 0.0;
		m_UnconsciousnessInactiveTimer = 0.0;
		m_NextUnconsciousnessEvent = Math.RandomFloatInclusive(UNCONSCIOUSNESS_EVENT_INTERVAL_MIN, UNCONSCIOUSNESS_EVENT_INTERVAL_MAX);
		
		m_FaintSymptom = player.GetSymptomManager().QueueUpSecondarySymptomEx(SymptomIDs.SYMPTOM_FAINT);
		if (m_FaintSymptom)
		{
			Param2<int, ref SymptomSyncData> faintParams = new Param2<int, ref SymptomSyncData>(0, null);
			SymptomSyncData faintData = new SymptomSyncData();
			
			faintParams.param1 = SymptomIDs.SYMPTOM_FAINT;
			faintData.m_FloatArray.Insert(0.0);
			faintData.m_FloatArray.Insert(0.0);
			faintData.m_FloatArray.Insert(0.0);
			faintData.m_IntArray.Insert(1);
			faintParams.param2 = faintData;
			
			m_FaintSymptom.SetParam(faintParams);
		}
	}
	
	void TERJE_StopCriticalHeatStroke(PlayerBase player)
	{
		player.GetSymptomManager().RemoveSecondarySymptom(SymptomIDs.SYMPTOM_FAINT);
		m_FaintSymptom = null;
		m_FaintEffectActive = false;
		m_CanFaintEffectFadeIn = false;
		m_CanFaintEffectFadeOut = false;
	}
	
	void TERJE_ProcessCriticalHeatStroke(float thermalBias, PlayerBase player, float deltaTime)
	{
		Param2<int, ref SymptomSyncData> faintParams = new Param2<int, ref SymptomSyncData>(0, null);
		SymptomSyncData faintData = new SymptomSyncData();
		
		if (!player.IsUnconscious())
		{
			m_FaintEffectTimer += deltaTime;
			
			float healthDamage = Math.Remap(HEATSTROKE_STAGE4_THRESHOLD, 1.0, HEALTH_DAMAGE_MIN, HEALTH_DAMAGE_MAX, thermalBias);
			player.AddHealth("", "", -healthDamage * deltaTime);
			
			float vignette = Math.Remap(HEATSTROKE_STAGE4_THRESHOLD, 1.0, 1.0, 2.0, thermalBias);
			float fadeOut = Math.Remap(HEATSTROKE_STAGE4_THRESHOLD, 1.0, 3.0, 5.0, thermalBias);
			float interval = Math.Remap(1.0, HEATSTROKE_STAGE4_THRESHOLD, 2.0, 10.0, thermalBias) + fadeOut;
			
			if (m_FaintSymptom && m_FaintEffectTimer > interval && m_CanFaintEffectFadeIn)
			{
				TERJE_SetFaintEffect(vignette, fadeOut, interval, 1);
				m_FaintEffectTimer = 0.0;
				m_FaintEffectActive = true;
				m_CanFaintEffectFadeIn = false;
				m_CanFaintEffectFadeOut = true;
			}
			else if (m_FaintSymptom && m_FaintEffectTimer > interval && m_CanFaintEffectFadeOut)
			{
				TERJE_SetFaintEffect(vignette, fadeOut, interval, 1);
				m_FaintEffectTimer = 0.0;
				m_CanFaintEffectFadeIn = true;
				m_CanFaintEffectFadeOut = false;
			}
		}
		else if (m_FaintEffectActive && m_FaintSymptom)
		{
			m_FaintEffectActive = false;
			
			float vignetteInactive = Math.Remap(HEATSTROKE_STAGE4_THRESHOLD, 1.0, 1.0, 2.0, thermalBias);
			float fadeOutInactive = Math.Remap(HEATSTROKE_STAGE4_THRESHOLD, 1.0, 3.0, 5.0, thermalBias);
			float intervalInactive = Math.Remap(1.0, HEATSTROKE_STAGE4_THRESHOLD, 2.0, 10.0, thermalBias) + fadeOutInactive;
			TERJE_SetFaintEffect(vignetteInactive, fadeOutInactive, intervalInactive, 2);
		}
		
		m_UnconsciousnessActiveTimer += deltaTime;
		m_UnconsciousnessInactiveTimer += deltaTime;
		
		bool canTriggerUnconsciousness = !m_CanFaintEffectFadeOut && player.GetHealth("", "Shock") > SHOCK_ACTIVATION_THRESHOLD_MIN;
		if ((thermalBias > HEATSTROKE_STAGE3_THRESHOLD + 0.15 && canTriggerUnconsciousness) || player.IsUnconscious())
		{
			float unconsciousnessLength = Math.RandomFloatInclusive(UNCONSCIOUSNESS_LENGTH_MIN, UNCONSCIOUSNESS_LENGTH_MAX);
			
			if (m_UnconsciousnessInactiveTimer >= m_NextUnconsciousnessEvent && !player.IsUnconscious())
			{
				player.RequestUnconsciousness(true);
				player.SetHealth("", "Shock", 25.0);
				m_UnconsciousnessInactiveTimer = 0.0;
				m_UnconsciousnessActiveTimer = 0.0;
				m_NextUnconsciousnessEvent = Math.RandomFloatInclusive(UNCONSCIOUSNESS_EVENT_INTERVAL_MIN, UNCONSCIOUSNESS_EVENT_INTERVAL_MAX);
			}
			else if (m_UnconsciousnessActiveTimer > unconsciousnessLength && player.IsUnconscious())
			{
				player.RequestUnconsciousness(false);
				m_UnconsciousnessInactiveTimer = 0.0;
				m_UnconsciousnessActiveTimer = 0.0;
			}
		}
	}
	
	void TERJE_SetFaintEffect(float vignette, float fadeOut, float interval, int effectState)
	{
		if (!m_FaintSymptom)
			return;
		
		Param2<int, ref SymptomSyncData> faintParams = new Param2<int, ref SymptomSyncData>(0, null);
		SymptomSyncData faintData = new SymptomSyncData();
		
		faintParams.param1 = SymptomIDs.SYMPTOM_FAINT;
		faintData.m_FloatArray.Insert(vignette);
		faintData.m_FloatArray.Insert(fadeOut);
		faintData.m_FloatArray.Insert(interval);
		faintData.m_IntArray.Insert(effectState);
		faintParams.param2 = faintData;
		
		m_FaintSymptom.SetParam(faintParams);
	}
}
