class TerjePlayerModifierRadioactiveScriptableAreas : TerjePlayerModifierBase
{
	override float GetTimeout()
	{
		return 2.5;
	}
	
	override void OnServerFixedTick(PlayerBase player, float deltaTime)
	{
		super.OnServerFixedTick(player, deltaTime);
		
		if (!player.GetAllowDamage()) return;
		
		PluginTerjeScriptableAreas plugin = GetTerjeScriptableAreas();
		if (!plugin) return;
		
		// Calculate radiation zones
		float playerRadiation = player.GetTerjeRadiation();
		float environmentRadiation = plugin.CalculateTerjeEffectValue(player, "rad");
		float rainRadiation = plugin.GetEnvironmentRainRadioactivity();
		if (rainRadiation > environmentRadiation)
		{
			EntityAI root = player.GetHierarchyRoot();
			if (!root)
			{
				root = player;
			}
			
			if (root && !MiscGameplayFunctions.IsUnderRoof(root))
			{
				environmentRadiation = rainRadiation;
			}
		}

		// Ambient radiation from zones and radioactive rain, before the boost from nearby radioactive
		// entities: only the ambient part contaminates the player body.
		float ambientRadiation = environmentRadiation;

		float nearestRadiationRadius = GetTerjeSettingFloat(TerjeSettingsCollection.RADIATION_NEAREST_TRANSFER_RADIUS);
		if (nearestRadiationRadius > 0)
		{
			float nearestRadiationThreshold = GetTerjeSettingFloat(TerjeSettingsCollection.RADIATION_NEAREST_TRANSFER_THRESHOLD);
			float nearestRadiationValue = plugin.CalculateTerjeRadiationFromNearestEntities(player, nearestRadiationRadius, true);
			if (nearestRadiationValue * nearestRadiationThreshold > environmentRadiation)
			{
				environmentRadiation = nearestRadiationValue * nearestRadiationThreshold;
			}
		}
		
		if (environmentRadiation > 0)
		{
			float radioactiveGlobalModifier = GetTerjeSettingFloat(TerjeSettingsCollection.RADIATION_AREAS_POWER_MOD);
			float rAmount = environmentRadiation * radioactiveGlobalModifier;
			float maxAccumulatedRadLimit = rAmount * GetTerjeSettingFloat(TerjeSettingsCollection.RADIATION_ZONE_POWER_TO_RAD_LIMIT);
			if (playerRadiation < maxAccumulatedRadLimit)
			{
				float rIncrement = Math.Clamp(rAmount * deltaTime, 0, maxAccumulatedRadLimit - playerRadiation);
				player.AddTerjeRadiationAdvanced(rIncrement, environmentRadiation, false);
			}
			
			ConsumeGasMaskFilterQuantity(player, environmentRadiation, deltaTime);
		}

		if (GetTerjeSettingBool(TerjeSettingsCollection.RADIATION_DO_PLAYERS_ACCUMULATE))
		{
			ProcessTerjeBodyContamination(player, ambientRadiation, deltaTime);
		}

		if (GetTerjeSettingBool(TerjeSettingsCollection.RADIATION_TRANSFER_WITH_PARENT))
		{
			float transferThreshold = GetTerjeSettingFloat(TerjeSettingsCollection.RADIATION_TRANSFER_THRESHOLD);
			float transferAmount = GetTerjeSettingFloat(TerjeSettingsCollection.RADIATION_TRANSFER_PER_SECOND) * deltaTime;
			
			ItemBase attachment;
			playerRadiation = player.GetTerjeRadiation();
			int attCount = player.GetInventory().AttachmentCount();
			for ( int attIdx = 0; attIdx < attCount; attIdx++ )
			{
				if (ItemBase.CastTo(attachment, player.GetInventory().GetAttachmentFromIndex( attIdx )) && attachment)
				{
					TransferRadiationWithEntity(player, attachment, playerRadiation, transferThreshold, transferAmount);
				}
			}
			
			ItemBase inHands = player.GetItemInHands();
			if (inHands != null) TransferRadiationWithEntity(player, inHands, playerRadiation, transferThreshold, transferAmount);
			
			EntityAI parent = EntityAI.Cast(player.GetParent());
			if (parent != null) TransferRadiationWithEntity(player, parent, playerRadiation, transferThreshold, transferAmount);
		}
	}
	
	// The player body accumulates radioactive contamination from the environment the same way items do.
	// It is not reduced by antirad meds and keeps irradiating the player after leaving the zone,
	// until it is washed off (decontamination shower or washing action) or decays naturally.
	void ProcessTerjeBodyContamination(PlayerBase player, float ambientRadiation, float deltaTime)
	{
		TerjePlayerStats stats = player.GetTerjeStats();
		if (!stats) return;

		float bodyRadiation = stats.GetRadiationBody();
		if (ambientRadiation > 0)
		{
			float areasPowerMod = GetTerjeSettingFloat(TerjeSettingsCollection.RADIATION_AREAS_POWER_MOD);
			float bodyPowerMod = GetTerjeSettingFloat(TerjeSettingsCollection.RADIATION_PLAYERS_ACCUMULATE_POWER_MOD);
			float bodyProtection = Math.Clamp(player.GetTerjeRadiationProtection(ambientRadiation), 0, 1);
			float bodyAmount = ambientRadiation * areasPowerMod * bodyPowerMod * (1.0 - bodyProtection);
			float maxBodyRadLimit = ambientRadiation * areasPowerMod * GetTerjeSettingFloat(TerjeSettingsCollection.RADIATION_ZONE_POWER_TO_RAD_LIMIT);
			if (bodyAmount > 0 && bodyRadiation < maxBodyRadLimit)
			{
				bodyRadiation += Math.Clamp(bodyAmount * deltaTime, 0, maxBodyRadLimit - bodyRadiation);
			}
		}

		bodyRadiation -= GetTerjeSettingFloat(TerjeSettingsCollection.RADIATION_PLAYERS_LOSE_PER_SEC) * deltaTime;
		if (bodyRadiation < 0)
		{
			bodyRadiation = 0;
		}

		stats.SetRadiationBody(bodyRadiation);

		// The contaminated body irradiates the player the same way a contaminated worn item does.
		// Worn protection is ignored here: the contamination is on the body itself.
		if (bodyRadiation > 0)
		{
			float bodyTransferThreshold = GetTerjeSettingFloat(TerjeSettingsCollection.RADIATION_TRANSFER_THRESHOLD);
			float playerAccumulated = player.GetTerjeRadiation();
			if (bodyRadiation * bodyTransferThreshold > playerAccumulated)
			{
				float bodyTransferAmount = Math.Clamp(GetTerjeSettingFloat(TerjeSettingsCollection.RADIATION_TRANSFER_PER_SECOND) * deltaTime, 0, (bodyRadiation * bodyTransferThreshold) - playerAccumulated);
				player.AddTerjeRadiationAdvanced(bodyTransferAmount, bodyRadiation, true);
			}
		}
	}

	void TransferRadiationWithEntity(PlayerBase player, EntityAI entity, float playerRadiation, float transferThreshold, float transferAmount)
	{
		if (!player) return;
		if (!entity) return;
		
		PluginTerjeScriptableAreas plugin = GetTerjeScriptableAreas();
		if (!plugin) return;
		
		float maxTransferAmount;
		float finalTransferAmount;
		float entityRadiation = plugin.GetTerjeRadiationFromEntity(entity);
		if (playerRadiation * transferThreshold > entityRadiation)
		{
			maxTransferAmount = Math.Max(0, (playerRadiation * transferThreshold) - entityRadiation);
			finalTransferAmount = Math.Clamp(transferAmount, 0, maxTransferAmount);
			plugin.AddTerjeRadiationToEntity(entity, finalTransferAmount);
		}
		else if (entityRadiation * transferThreshold > playerRadiation)
		{
			maxTransferAmount = Math.Max(0, (entityRadiation * transferThreshold) - playerRadiation);
			finalTransferAmount = Math.Clamp(transferAmount, 0, maxTransferAmount);
			player.AddTerjeRadiationAdvanced(finalTransferAmount, entityRadiation, false);
		}
	}
	
	void ConsumeGasMaskFilterQuantity(PlayerBase player, float radiation, float deltaTime)
	{
		MaskBase mask = MaskBase.Cast(player.GetInventory().FindAttachment(InventorySlots.MASK));
		if (mask && !mask.IsDamageDestroyed())
		{
			float consumeQuantity = GetTerjeSettingFloat(TerjeSettingsCollection.RADIATION_ZONE_FILTER_CONSUMPTION);
			if (consumeQuantity > 0)
			{
				mask.ConsumeQuantity(consumeQuantity * deltaTime, player);
			}
		}
	}
}