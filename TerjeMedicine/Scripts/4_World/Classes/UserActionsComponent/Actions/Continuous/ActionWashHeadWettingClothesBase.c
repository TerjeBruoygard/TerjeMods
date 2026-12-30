modded class ActionWashHeadWettingClothesBase
{
	private float m_irritatedeyesDecrement = 0.5;
	
	void ActionWashHeadWettingClothesBase()
	{
		GetTerjeSettingFloat(TerjeSettingsCollection.MEDICINE_IRRITATEDEYES_DECREMENT, m_irritatedeyesDecrement);
	}
	
	protected float TerjeGetEyeIrritationReduction(float progress = 1)
	{
		return m_irritatedeyesDecrement * progress;
	}
	
	override void OnFinishProgressServer(ActionData action_data)
	{
		super.OnFinishProgressServer(action_data);
		
		TerjePlayerStats stats = action_data.m_Player.GetTerjeStats();
		if (!stats) return;
		
		float irritatedeyesValue = stats.GetIrritatedEyesValue();
		if (irritatedeyesValue > 0)
		{
			stats.SetIrritatedEyesValue(irritatedeyesValue - TerjeGetEyeIrritationReduction());
		}
	}
	
	override void OnEndServer(ActionData action_data)
	{
		TerjePlayerStats stats = action_data.m_Player.GetTerjeStats();
		if (stats)
		{
			float irritatedeyesValue = stats.GetIrritatedEyesValue();
			if (irritatedeyesValue > 0)
			{
				float progress = action_data.m_ActionComponent.GetProgress();
				if (progress > 0)
				{
					stats.SetIrritatedEyesValue(irritatedeyesValue - TerjeGetEyeIrritationReduction(progress));
				}
			}
		}
		super.OnEndServer(action_data);
	}
}
