class ActionDisinfectBandagedWoundSelf: ActionDisinfectBase
{
	void ActionDisinfectBandagedWoundSelf()
	{
		m_CallbackClass = ActionDisinfectSelfCB;
		m_SpecialtyWeight = UASoftSkillsWeight.PRECISE_LOW;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_STITCHUPSELF;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "#STR_TERJEMED_DISINFECTBANDAGE";
	}
	
	override void CreateConditionComponents()  
	{	
		m_ConditionItem = new CCINonRuined;
		m_ConditionTarget = new CCTSelf;
	}

	override bool HasTarget()
	{
		return false;
	}
	
	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item )
	{
		return player.HasTerjeDirtyBandagesSelf();
	}
	

	override void OnFinishProgressServer( ActionData action_data )
	{
		PlayerBase target = PlayerBase.Cast(action_data.m_Player);
		if (action_data.m_MainItem && target)
		{
			TerjePlayerStats stats = target.GetTerjeStats();
			if (stats)
			{
				if (stats.GetBandagesDirty() > 0)
				{
					stats.SetBandagesDirty(stats.GetBandagesDirty() - 1);
					stats.SetBandagesClean(stats.GetBandagesClean() + 1);
				}
				else if (stats.GetSuturesBandagedDirty() > 0)
				{
					stats.SetSuturesBandagedDirty(stats.GetSuturesBandagedDirty() - 1);
					stats.SetSuturesBandagedClean(stats.GetSuturesBandagedClean() + 1);
				}
			}
		}
		
		Apply(action_data);
	}
}

class ActionDisinfectBandagedWoundTarget: ActionDisinfectBase
{	
	void ActionDisinfectBandagedWoundTarget()
	{
		m_CallbackClass = ActionDisinfectSelfCB;
		m_SpecialtyWeight = UASoftSkillsWeight.PRECISE_LOW;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_INTERACT;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "#STR_TERJEMED_DISINFECTBANDAGE";
	}
	
	override void CreateConditionComponents()  
	{	
		m_ConditionItem = new CCINonRuined;
		m_ConditionTarget = new CCTMan(UAMaxDistances.DEFAULT);
	}
	
	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item )
	{
		if (target)
		{
			PlayerBase target_player = PlayerBase.Cast(target.GetObject());
			if (target_player)
			{
				return target_player.HasTerjeDirtyBandages();
			}
			
		}
		return false;
	}

	override void OnFinishProgressServer( ActionData action_data )
	{	
		PlayerBase target = PlayerBase.Cast(action_data.m_Target.GetObject());
		
		if ( target )
		{
			if (CanReceiveAction(action_data.m_Target))
			{
				TerjePlayerStats stats = target.GetTerjeStats();
				if (stats)
				{
					if (stats.GetBandagesDirty() > 0)
					{
						stats.SetBandagesDirty(stats.GetBandagesDirty() - 1);
						stats.SetBandagesClean(stats.GetBandagesClean() + 1);
					}
					else if (stats.GetSuturesBandagedDirty() > 0)
					{
						stats.SetSuturesBandagedDirty(stats.GetSuturesBandagedDirty() - 1);
						stats.SetSuturesBandagedClean(stats.GetSuturesBandagedClean() + 1);
					}
				}
				
				Apply(action_data);
			}
		}
	}
}