class TerjePlayerModifierSilicosis : TerjePlayerModifierBase
{
	private static const int HEAVY_BREATH_TRESHOLD_MIN = 1.0;//200;
	private static const int STAMINA_LIMIT_THRESHOLD = 2.0;//600;
	private static const int HEALTH_THRESHOLD = 3.0;//700;
	private static const int UNCONSCIOUSNESS_THRESHOLD = 4.0;//800;
	private static const int SILICOSIS_MAX = 5.0;//1000;

	private static const float UNCONSCIOUSNESS_LENGTH_MIN = 5;
	private static const float UNCONSCIOUSNESS_LENGTH_MAX = 10;
	private static const float UNCONSCIOUSNESS_EVENT_INTERVAL_MIN = 60;
	private static const float UNCONSCIOUSNESS_EVENT_INTERVAL_MAX = 120;

	private static const float HEALTH_LOSS = 2;

	private static const float HEAVY_BREATH_INTERVAL_MIN = 3;
	private static const float HEAVY_BREATH_INTERVAL_MAX = 25;

	private bool m_IsActive;
	private bool m_CanFaintEffectFadeIn;
	private bool m_CanFaintEffectFadeOut;
	private bool m_FaintEffectActive;
	private bool m_StaminaLimitation;

	private float m_FaintEffectTimer;
	private float m_UnconsciousnessActiveTimer;
	private float m_UnconsciousnessInactiveTimer;
	private float m_NextUnconsciousnessEvent;
	private float m_HeavyBreathTimer;
	private float m_silicosisValuePrevious;

	private ref SymptomBase m_FaintSymptom;

	private bool m_isEnabled = true;
	private float m_silicosisTransferMod = 0.005;

	void TerjePlayerModifierSilicosis()
	{
		GetTerjeSettingBool(TerjeSettingsCollection.MEDICINE_SILICOSIS_ENABLED, m_isEnabled);
		if (!m_isEnabled) return;
		GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_SILICOSIS_TRANSFER_AGENTS_MODIFIER, m_silicosisTransferMod);
	}
	
	override void OnServerFixedTick(PlayerBase player, float deltaTime)
	{
		if (!player || !player.IsAlive())
			return;
		
		TerjePlayerStats stats = player.GetTerjeStats();
		if (!stats) return;
		
		if (!m_isEnabled)
		{
			stats.SetSilicosisValue(0);
			return;
		}
		
		float silicosisValue = stats.GetSilicosisValue();
		HandleAgents(player, silicosisValue, silicosisValue);
		stats.SetSilicosisValue(silicosisValue);
		
		if (silicosisValue > 0 && !m_IsActive)
			StartSilicosis(player);
		else if (silicosisValue <= 0 && m_IsActive)
			StopSilicosis(player);

		if (!m_IsActive)
			return;

		ProcessHeavyBreathing(player, silicosisValue, deltaTime);
		ProcessStaminaLimitation(player, silicosisValue);
		ProcessSilicosisSymptoms(player, silicosisValue, deltaTime);

		m_silicosisValuePrevious = silicosisValue;
	}

	void HandleAgents(PlayerBase player, float silicosisValueIn, out float silicosisValue)
	{
		silicosisValue = silicosisValueIn;
		
		int vanillaAgents = player.GetSingleAgentCount(eAgents.SILICOSIS);
		if (vanillaAgents > 0)
		{
			silicosisValue += (m_silicosisTransferMod * (float)vanillaAgents);
			
			player.RemoveAgent(eAgents.SILICOSIS);
		}
	}
	
	void StartSilicosis(PlayerBase player)
	{
		m_IsActive = true;
		m_CanFaintEffectFadeIn = true;
		m_CanFaintEffectFadeOut = false;
		m_FaintEffectActive = false;

		m_FaintEffectTimer = 0;
		m_UnconsciousnessActiveTimer = 0;
		m_UnconsciousnessInactiveTimer = 0;
		m_HeavyBreathTimer = 0;
		m_silicosisValuePrevious = 0;

		m_NextUnconsciousnessEvent = Math.RandomFloatInclusive(UNCONSCIOUSNESS_EVENT_INTERVAL_MIN, UNCONSCIOUSNESS_EVENT_INTERVAL_MAX);

		m_FaintSymptom = player.GetSymptomManager().QueueUpSecondarySymptomEx(SymptomIDs.SYMPTOM_FAINT);
		if (m_FaintSymptom)
			SetFaintEffect(0, 0, 0, 1);
	}

	void StopSilicosis(PlayerBase player)
	{
		if (m_StaminaLimitation)
		{
			player.GetStaminaHandler().DeactivateRecoveryModifier(EStaminaMultiplierTypes.DISEASE_PNEUMONIA);
			player.GetStaminaHandler().DeactivateDepletionModifier(EStaminaMultiplierTypes.DISEASE_PNEUMONIA);
			m_StaminaLimitation = false;
		}

		player.GetSymptomManager().RemoveSecondarySymptom(SymptomIDs.SYMPTOM_FAINT);
		m_FaintSymptom = null;

		m_IsActive = false;
		m_CanFaintEffectFadeIn = false;
		m_CanFaintEffectFadeOut = false;
		m_FaintEffectActive = false;
		m_FaintEffectTimer = 0;
		m_UnconsciousnessActiveTimer = 0;
		m_UnconsciousnessInactiveTimer = 0;
		m_HeavyBreathTimer = 0;
		m_silicosisValuePrevious = 0;
	}

	void ProcessHeavyBreathing(PlayerBase player, float silicosisValue, float deltaTime)
	{
		if (silicosisValue >= HEAVY_BREATH_TRESHOLD_MIN)
		{
			float heavyBreathIntensity = Math.Remap(HEAVY_BREATH_TRESHOLD_MIN, SILICOSIS_MAX, 0.1, 1, silicosisValue);
			float heavyBreathInterval = Math.Lerp(HEAVY_BREATH_INTERVAL_MAX, HEAVY_BREATH_INTERVAL_MIN, heavyBreathIntensity);
	
			if (heavyBreathIntensity > 0)
				m_HeavyBreathTimer += deltaTime;
			else
				m_HeavyBreathTimer = 0;
	
			if (m_HeavyBreathTimer < heavyBreathInterval)
				return;
	
			m_HeavyBreathTimer = 0;
			if (Math.RandomFloat01() <= heavyBreathIntensity)
				player.RequestSoundEventEx(EPlayerSoundEventID.HEAVY_BREATHING, true, EPlayerSoundEventParam.HIGHEST_PRIORITY);
		}
	}

	void ProcessStaminaLimitation(PlayerBase player, float silicosisValue)
	{
		if (silicosisValue >= STAMINA_LIMIT_THRESHOLD && !m_StaminaLimitation)
		{
			player.GetStaminaHandler().ActivateRecoveryModifier(EStaminaMultiplierTypes.DISEASE_PNEUMONIA);
			player.GetStaminaHandler().ActivateDepletionModifier(EStaminaMultiplierTypes.DISEASE_PNEUMONIA);
			m_StaminaLimitation = true;
		}
		else if (silicosisValue < STAMINA_LIMIT_THRESHOLD && m_StaminaLimitation)
		{
			player.GetStaminaHandler().DeactivateRecoveryModifier(EStaminaMultiplierTypes.DISEASE_PNEUMONIA);
			player.GetStaminaHandler().DeactivateDepletionModifier(EStaminaMultiplierTypes.DISEASE_PNEUMONIA);
			m_StaminaLimitation = false;
		}
	}

	void ProcessSilicosisSymptoms(PlayerBase player, float silicosisValue, float deltaTime)
	{
		if (!player.IsUnconscious())
		{
			m_FaintEffectTimer += deltaTime;

			float agentsCountDiff = silicosisValue - m_silicosisValuePrevious;
			if (silicosisValue >= HEALTH_THRESHOLD && agentsCountDiff > 0)
			{
				float healthLoss = HEALTH_LOSS * Math.Remap(HEALTH_THRESHOLD, UNCONSCIOUSNESS_THRESHOLD, 0, 1, silicosisValue);
				player.AddHealth(-healthLoss);
			}

			float vignette = Math.Remap(UNCONSCIOUSNESS_THRESHOLD, SILICOSIS_MAX, 0, 2, silicosisValue);
			float fadeOut = Math.Remap(UNCONSCIOUSNESS_THRESHOLD, SILICOSIS_MAX, 0, 5, silicosisValue);
			float interval = Math.Remap(SILICOSIS_MAX, UNCONSCIOUSNESS_THRESHOLD, 0, 10, silicosisValue) + fadeOut;

			if (m_FaintSymptom && m_FaintEffectTimer > interval && m_CanFaintEffectFadeIn)
			{
				SetFaintEffect(vignette, fadeOut, interval, 1);
				m_FaintEffectTimer = 0;
				m_FaintEffectActive = true;
				m_CanFaintEffectFadeIn = false;
				m_CanFaintEffectFadeOut = true;
			}
			else if (m_FaintSymptom && m_FaintEffectTimer > interval && m_CanFaintEffectFadeOut)
			{
				SetFaintEffect(vignette, fadeOut, interval, 0);
				m_FaintEffectTimer = 0;
				m_CanFaintEffectFadeIn = true;
				m_CanFaintEffectFadeOut = false;
			}
		}
		else if (m_FaintEffectActive && m_FaintSymptom)
		{
			m_FaintEffectActive = false;

			float vignetteInactive = Math.Remap(UNCONSCIOUSNESS_THRESHOLD, SILICOSIS_MAX, 0, 2, silicosisValue);
			float fadeOutInactive = Math.Remap(UNCONSCIOUSNESS_THRESHOLD, SILICOSIS_MAX, 0, 5, silicosisValue);
			float intervalInactive = Math.Remap(SILICOSIS_MAX, UNCONSCIOUSNESS_THRESHOLD, 0, 10, silicosisValue) + fadeOutInactive;
			SetFaintEffect(vignetteInactive, fadeOutInactive, intervalInactive, 2);
		}

		ProcessUnconsciousness(player, silicosisValue, deltaTime);
	}

	void ProcessUnconsciousness(PlayerBase player, float silicosisValue, float deltaTime)
	{
		if (silicosisValue > UNCONSCIOUSNESS_THRESHOLD)
		{
			m_UnconsciousnessActiveTimer += deltaTime;
			m_UnconsciousnessInactiveTimer += deltaTime;
		}

		bool canTriggerUnconsciousness = !m_CanFaintEffectFadeOut;
		if ((silicosisValue > UNCONSCIOUSNESS_THRESHOLD && canTriggerUnconsciousness) || player.IsUnconscious())
		{
			float unconsciousnessLength = Math.RandomFloatInclusive(UNCONSCIOUSNESS_LENGTH_MIN, UNCONSCIOUSNESS_LENGTH_MAX);

			if (m_UnconsciousnessInactiveTimer >= m_NextUnconsciousnessEvent && !player.IsUnconscious())
			{
				player.RequestUnconsciousness(true);
				player.SetHealth("", "Shock", 25);
				m_UnconsciousnessInactiveTimer = 0;
				m_UnconsciousnessActiveTimer = 0;
				m_NextUnconsciousnessEvent = Math.RandomFloatInclusive(UNCONSCIOUSNESS_EVENT_INTERVAL_MIN, UNCONSCIOUSNESS_EVENT_INTERVAL_MAX);
			}
			else if (m_UnconsciousnessActiveTimer > unconsciousnessLength && player.IsUnconscious())
			{
				player.RequestUnconsciousness(false);
				m_UnconsciousnessInactiveTimer = 0;
				m_UnconsciousnessActiveTimer = 0;
			}
		}
	}

	void SetFaintEffect(float vignette, float fadeOut, float interval, int effectState)
	{
		if (!m_FaintSymptom)
			return;

		Param2<int, ref SymptomSyncData> symptomParams = new Param2<int, ref SymptomSyncData>(0, null);
		SymptomSyncData symptomData = new SymptomSyncData();

		symptomParams.param1 = SymptomIDs.SYMPTOM_FAINT;
		symptomData.m_FloatArray.Insert(vignette);
		symptomData.m_FloatArray.Insert(fadeOut);
		symptomData.m_FloatArray.Insert(interval);
		symptomData.m_IntArray.Insert(effectState);
		symptomParams.param2 = symptomData;

		m_FaintSymptom.SetParam(symptomParams);
	}
}
