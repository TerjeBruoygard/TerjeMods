class TerjePlayerModifierIrritatedEyes : TerjePlayerModifierBase
{
	private float m_irritatedeyesValuePrevious;
	private bool m_IsActive;
	private ref SymptomBase m_IrritatedEyesSymptom;
	
	private bool m_isEnabled = true;
	private float m_irritatedeyesTransferMod = 0.05;
	
	void TerjePlayerModifierIrritatedEyes()
	{
		GetTerjeSettingBool(TerjeSettingsCollection.MEDICINE_IRRITATEDEYES_ENABLED, m_isEnabled);
		if (!m_isEnabled) return;
		GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_IRRITATEDEYES_TRANSFER_AGENTS_MODIFIER, m_irritatedeyesTransferMod);
	}
	
	override void OnServerFixedTick(PlayerBase player, float deltaTime)
	{
		if (!player || !player.IsAlive())
			return;
		
		TerjePlayerStats stats = player.GetTerjeStats();
		if (!stats) return;
		
		if (!m_isEnabled)
		{
			stats.SetIrritatedEyesValue(0);
			return;
		}
		
		float irritatedeyesValue = stats.GetIrritatedEyesValue();
		HandleAgents(player, irritatedeyesValue, irritatedeyesValue);
		stats.SetIrritatedEyesValue(irritatedeyesValue);
		
		if (irritatedeyesValue > 0 && !m_IsActive)
		{
			StartIrritatedEyes(player);
		}
		else if (irritatedeyesValue <= 0 && m_IsActive)
		{
			StopIrritatedEyes(player);
		}
		
		if (!m_IsActive || !m_IrritatedEyesSymptom)
			return;
		
		if (irritatedeyesValue >= 1)
		{
			float threshold = Math.Remap(1, TerjeMedicineConstants.IRRITATEDEYES_MAX_VALUE, 0, 1, irritatedeyesValue);
			SetIrritatedEyesEffect(threshold);
		}
		else if (irritatedeyesValue < 1 && m_irritatedeyesValuePrevious >= 1)
		{
			SetIrritatedEyesEffect(0);
			stats.SetIrritatedEyesValue(0);
		}
		m_irritatedeyesValuePrevious = irritatedeyesValue;
	}
	
	void HandleAgents(PlayerBase player, float irritatedeyesValueIn, out float irritatedeyesValue)
	{
		irritatedeyesValue = irritatedeyesValueIn;
		
		int vanillaAgents = player.GetSingleAgentCount(eAgents.EYES_IRRITATION);
		if (vanillaAgents > 0)
		{
			irritatedeyesValue += (m_irritatedeyesTransferMod * (float)vanillaAgents);
			
			player.RemoveAgent(eAgents.EYES_IRRITATION);
		}
	}
	
	void StartIrritatedEyes(PlayerBase player)
	{
		m_IsActive = true;
		m_irritatedeyesValuePrevious = 0;
		
		m_IrritatedEyesSymptom = player.GetSymptomManager().QueueUpSecondarySymptomEx(SymptomIDs.SYMPTOM_IRRITATED_EYES);
		if (m_IrritatedEyesSymptom)
			SetIrritatedEyesEffect(0);
	}
	
	void StopIrritatedEyes(PlayerBase player)
	{
		if (m_IrritatedEyesSymptom)
			SetIrritatedEyesEffect(0);
		
		player.GetSymptomManager().RemoveSecondarySymptom(SymptomIDs.SYMPTOM_IRRITATED_EYES);
		m_IrritatedEyesSymptom = null;
		m_IsActive = false;
		m_irritatedeyesValuePrevious = 0;
	}
	
	void SetIrritatedEyesEffect(float intensity)
	{
		if (!m_IrritatedEyesSymptom)
			return;
		
		Param2<int, ref SymptomSyncData> symptomParams = new Param2<int, ref SymptomSyncData>(0, null);
		SymptomSyncData symptomData = new SymptomSyncData();
		
		symptomParams.param1 = SymptomIDs.SYMPTOM_IRRITATED_EYES;
		symptomData.m_FloatArray.Insert(intensity);
		symptomParams.param2 = symptomData;
		
		m_IrritatedEyesSymptom.SetParam(symptomParams);
	}
}
