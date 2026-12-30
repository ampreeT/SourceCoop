#pragma newdecls required
#pragma semicolon 1

#define CLIENTFILTER_ALL			0			// No filtering (connected clients)
#define CLIENTFILTER_BOTS			(1 << 0)	// Fake clients
#define CLIENTFILTER_NOBOTS			(1 << 1)	// Real players (no fake clients)
#define CLIENTFILTER_AUTHORIZED		(1 << 2)	// SteamID validated
#define CLIENTFILTER_NOTAUTHORIZED	(1 << 3)	// SteamID not validated
#define CLIENTFILTER_NOTINGAME		(1 << 4)	// Connecting / not in game yet
#define CLIENTFILTER_INGAME			(1 << 5)	// In game
#define CLIENTFILTER_ALIVE			(1 << 6)	// Alive
#define CLIENTFILTER_DEAD			(1 << 7)	// Dead
#define CLIENTFILTER_SPECTATORS		(1 << 8)	// On spectator team
#define CLIENTFILTER_NOSPECTATORS	(1 << 9)	// Not on spectator team
#define CLIENTFILTER_OBSERVERS		(1 << 10)	// In observer mode
#define CLIENTFILTER_NOOBSERVERS	(1 << 11)	// Not in observer mode
#define CLIENTFILTER_TARGETABLE		(1 << 12)	// Excludes FL_NOTARGET
#define CLIENTFILTER_DEFAULT		(CLIENTFILTER_INGAME | CLIENTFILTER_NOBOTS | CLIENTFILTER_ALIVE)

stock bool ClientMatchesFilter(int iClient, int iFlags)
{
	if (iClient < 1 || iClient > MaxClients || !IsClientConnected(iClient))
		return false;

	if (iFlags == CLIENTFILTER_ALL)
		return true;

	if ((iFlags & CLIENTFILTER_BOTS) && !IsFakeClient(iClient))
		return false;
	if ((iFlags & CLIENTFILTER_NOBOTS) && IsFakeClient(iClient))
		return false;
	if ((iFlags & CLIENTFILTER_AUTHORIZED) && !IsClientAuthorized(iClient))
		return false;
	if ((iFlags & CLIENTFILTER_NOTAUTHORIZED) && IsClientAuthorized(iClient))
		return false;
	if ((iFlags & CLIENTFILTER_NOTINGAME) && IsClientInGame(iClient))
		return false;

	// Flags below require the client to be in game.
	if (iFlags & (CLIENTFILTER_INGAME | CLIENTFILTER_ALIVE | CLIENTFILTER_DEAD | CLIENTFILTER_SPECTATORS | CLIENTFILTER_NOSPECTATORS | CLIENTFILTER_OBSERVERS | CLIENTFILTER_NOOBSERVERS | CLIENTFILTER_TARGETABLE))
	{
		if (!IsClientInGame(iClient))
			return false;

		if ((iFlags & CLIENTFILTER_ALIVE) && !IsPlayerAlive(iClient))
			return false;
		if ((iFlags & CLIENTFILTER_DEAD) && IsPlayerAlive(iClient))
			return false;
		if ((iFlags & CLIENTFILTER_SPECTATORS) && GetClientTeam(iClient) != TEAM_SPECTATOR)
			return false;
		if ((iFlags & CLIENTFILTER_NOSPECTATORS) && GetClientTeam(iClient) == TEAM_SPECTATOR)
			return false;
		if ((iFlags & CLIENTFILTER_OBSERVERS) && !IsClientObserver(iClient))
			return false;
		if ((iFlags & CLIENTFILTER_NOOBSERVERS) && IsClientObserver(iClient))
			return false;
		if ((iFlags & CLIENTFILTER_TARGETABLE) && (GetEntityFlags(iClient) & FL_NOTARGET))
			return false;
	}

	return true;
}

/**
 * Return nearest alive player if exists, otherwise return nearest player that passes requirements.
 */
stock CBasePlayer GetNearestPlayerPreferAlive(CBaseEntity pOriginEntity, bool bNoSpectators = false)
{
	int iFlags = CLIENTFILTER_INGAME | CLIENTFILTER_NOBOTS | (bNoSpectators ? CLIENTFILTER_NOSPECTATORS : 0);
	return GetNearestPlayer(pOriginEntity, iFlags, true);
}

stock CBasePlayer GetNearestPlayerPreferAliveEx(const float vecPos[3], bool bNoSpectators = false)
{
	int iFlags = CLIENTFILTER_INGAME | CLIENTFILTER_NOBOTS | (bNoSpectators ? CLIENTFILTER_NOSPECTATORS : 0);
	return GetNearestPlayerEx(vecPos, iFlags, true);
}

/**
 * Return nearest alive player.
 */
stock CBasePlayer GetNearestPlayerAlive(CBaseEntity pOriginEntity)
{
	return GetNearestPlayer(pOriginEntity, CLIENTFILTER_DEFAULT);
}

stock CBasePlayer GetNearestPlayerAliveEx(const float vecPos[3])
{
	return GetNearestPlayerEx(vecPos, CLIENTFILTER_DEFAULT);
}

/**
 * Return nearest player that matches iFlags.
 */
stock CBasePlayer GetNearestPlayer(CBaseEntity pOriginEntity, int iFlags = CLIENTFILTER_DEFAULT, bool bPreferAlive = false)
{
	float vecEntityPosition[3];
	pOriginEntity.GetAbsOrigin(vecEntityPosition);
	return GetNearestPlayerEx(vecEntityPosition, iFlags, bPreferAlive);
}

stock CBasePlayer GetNearestPlayerEx(const float vecPos[3], int iFlags = CLIENTFILTER_DEFAULT, bool bPreferAlive = false)
{
	CBasePlayer pBestPlayer = NULL_CBASEENTITY;
	float flBestDistance = FLT_MAX;
	bool bFoundAlive;

	for (int i = 1; i <= MaxClients; i++)
	{
		if (!ClientMatchesFilter(i, iFlags | CLIENTFILTER_INGAME))
			continue;

		if (bPreferAlive)
		{
			bool bAlive = IsPlayerAlive(i);
			if (bFoundAlive)
			{
				if (!bAlive)
					continue;
			}
			else if (bAlive)
			{
				bFoundAlive = true;
				flBestDistance = FLT_MAX;
			}
		}

		CBasePlayer pPlayer = CBasePlayer(i);
		float vecPlayerPosition[3];
		pPlayer.GetAbsOrigin(vecPlayerPosition);

		float flDistance = GetVectorDistance(vecPos, vecPlayerPosition, true);
		if (flDistance < flBestDistance)
		{
			pBestPlayer = pPlayer;
			flBestDistance = flDistance;
		}
	}
	return pBestPlayer;
}

/**
 * Return nearest player matching iFlags within flMaxDistance with a clear trace from vecTraceStart to their WorldSpaceCenter.
 */
stock CBasePlayer GetNearestVisiblePlayer(CBaseEntity pOriginEntity, const float vecTraceStart[3], float flMaxDistance = 0.0, int iTraceMask = MASK_SHOT, int iFlags = CLIENTFILTER_DEFAULT)
{
	float vecOrigin[3];
	pOriginEntity.GetAbsOrigin(vecOrigin);
	return GetNearestVisiblePlayerEx(vecOrigin, vecTraceStart, pOriginEntity.entindex, flMaxDistance, iTraceMask, iFlags);
}

stock CBasePlayer GetNearestVisiblePlayerEx(const float vecOrigin[3], const float vecTraceStart[3], int iIgnoreEnt = -1, float flMaxDistance = 0.0, int iTraceMask = MASK_SHOT, int iFlags = CLIENTFILTER_DEFAULT)
{
	CBasePlayer pBestPlayer = NULL_CBASEENTITY;
	float flBestDistSq = (flMaxDistance > 0.0) ? (flMaxDistance * flMaxDistance) : FLT_MAX;

	for (int i = 1; i <= MaxClients; i++)
	{
		if (!ClientMatchesFilter(i, iFlags | CLIENTFILTER_INGAME))
			continue;

		CBasePlayer pPlayer = CBasePlayer(i);
		float vecPlayerOrigin[3];
		pPlayer.GetAbsOrigin(vecPlayerOrigin);

		float flDistSq = GetVectorDistance(vecOrigin, vecPlayerOrigin, true);
		if (flDistSq >= flBestDistSq)
			continue;

		float vecCenter[3];
		pPlayer.WorldSpaceCenter(vecCenter);

		CTraceRay pTrace = new CTraceRay(vecTraceStart, vecCenter, iTraceMask, RayType_EndPoint, TraceEntityFilter_IgnoreData, iIgnoreEnt);
		bool bVisible = (pTrace.GetEntity() == pPlayer || pTrace.GetFraction() == 1.0);
		pTrace.Close();

		if (bVisible)
		{
			flBestDistSq = flDistSq;
			pBestPlayer = pPlayer;
		}
	}
	return pBestPlayer;
}

/**
 * Collects all players matching iFlags within flMaxDistance with a clear trace from vecTraceStart to their WorldSpaceCenter.
 */
stock int GetVisiblePlayers(CBaseEntity pOriginEntity, const float vecTraceStart[3], CBasePlayer[] pPlayers, int iMaxPlayers, float flMaxDistance = 0.0, int iTraceMask = MASK_SHOT, int iFlags = CLIENTFILTER_DEFAULT)
{
	float vecOrigin[3];
	pOriginEntity.GetAbsOrigin(vecOrigin);
	return GetVisiblePlayersEx(vecOrigin, vecTraceStart, pPlayers, iMaxPlayers, pOriginEntity.entindex, flMaxDistance, iTraceMask, iFlags);
}

stock int GetVisiblePlayersEx(const float vecOrigin[3], const float vecTraceStart[3], CBasePlayer[] pPlayers, int iMaxPlayers, int iIgnoreEnt = -1, float flMaxDistance = 0.0, int iTraceMask = MASK_SHOT, int iFlags = CLIENTFILTER_DEFAULT)
{
	int iCount = 0;
	float flMaxDistSq = (flMaxDistance > 0.0) ? (flMaxDistance * flMaxDistance) : FLT_MAX;

	for (int i = 1; i <= MaxClients && iCount < iMaxPlayers; i++)
	{
		if (!ClientMatchesFilter(i, iFlags | CLIENTFILTER_INGAME))
			continue;

		CBasePlayer pPlayer = CBasePlayer(i);
		float vecPlayerOrigin[3];
		pPlayer.GetAbsOrigin(vecPlayerOrigin);

		if (GetVectorDistance(vecOrigin, vecPlayerOrigin, true) >= flMaxDistSq)
			continue;

		float vecCenter[3];
		pPlayer.WorldSpaceCenter(vecCenter);

		CTraceRay pTrace = new CTraceRay(vecTraceStart, vecCenter, iTraceMask, RayType_EndPoint, TraceEntityFilter_IgnoreData, iIgnoreEnt);
		bool bVisible = (pTrace.GetEntity() == pPlayer || pTrace.GetFraction() == 1.0);
		pTrace.Close();

		if (bVisible)
		{
			pPlayers[iCount++] = pPlayer;
		}
	}
	return iCount;
}

stock int GetRealClientCount(bool bInGameOnly, bool bAliveOnly = false, bool bNoSpectators = false)
{
	int iFlags = CLIENTFILTER_NOBOTS;
	if (bInGameOnly) iFlags |= CLIENTFILTER_INGAME;
	if (bAliveOnly) iFlags |= CLIENTFILTER_ALIVE;
	if (bNoSpectators) iFlags |= CLIENTFILTER_NOSPECTATORS;

	int clients;
	for (int i = 1; i <= MaxClients; i++)
	{
		if (ClientMatchesFilter(i, iFlags))
		{
			clients++;
		}
	}
	return clients;
}

enum CanTeleportResult
{
	CAN_TP_NO,
	CAN_TP_YES,
	CAN_TP_MUSTDUCK		//🦆//
}

stock CanTeleportResult CanTeleportPlayer(CBasePlayer pPlayer, float vecOrigin[3], bool bExact = false, bool bDuckCheck = true, bool bOnlyVaried = false)
{
	#pragma unused pPlayer
	
	if (!bOnlyVaried)
	{
		bool bDidHit;

		TR_TraceHullFilter(vecOrigin, vecOrigin, view_as<float>(VEC_HULL_MIN), view_as<float>(VEC_HULL_MAX), MASK_PLAYERSOLID|CONTENTS_HITBOX, CanTeleportPlayer_TraceFilter);
		bDidHit = TR_DidHit();
		if (!bDidHit) return CAN_TP_YES;
		
		if (bDuckCheck)
		{
			TR_TraceHullFilter(vecOrigin, vecOrigin, view_as<float>(VEC_DUCK_HULL_MIN), view_as<float>(VEC_DUCK_HULL_MAX), MASK_PLAYERSOLID|CONTENTS_HITBOX, CanTeleportPlayer_TraceFilter);
			bDidHit = TR_DidHit();
			if (!bDidHit) return CAN_TP_MUSTDUCK;
		}
	}
	
	if (!bExact)
	{
		// try varying the positions in a radius
		static const float yaw[] = {0.0, 45.0, 90.0, 135.0, 180.0, 225.0, 270.0, 315.0};
		static const float distance[] = {25.0, 50.0};
		static const float zDistance[] = {0.0, 25.0, 50.0};
		
		for (int z = 0; z < sizeof(zDistance); z++)
		{
			for (int d = 0; d < sizeof(distance); d++)
			{
				for (int y = 0; y < sizeof(yaw); y++)
				{
					if (CanTeleportPlayer_Offset(vecOrigin, yaw[y], distance[d], zDistance[z]))
					{
						return CAN_TP_YES;
					}
				}
			}
		}
	}
	
	return CAN_TP_NO;
}

static stock bool CanTeleportPlayer_Offset(float vecOrigin[3], float yaw, float distance, float z)
{
	float newPos[3], angles[3];
	newPos = vecOrigin; angles[1] = yaw;
	
	GetAngleVectors(angles, angles, NULL_VECTOR, NULL_VECTOR);
	newPos[0] += angles[0] * distance;
	newPos[1] += angles[1] * distance;
	newPos[2] += z;
	
	//TE_SetupGlowSprite(newPos, PrecacheModel("sprites/orangeglow1.vmt"), 60.0, 0.1, 255); TE_SendToAll();
	
	TR_TraceHullFilter(newPos, newPos, view_as<float>(VEC_HULL_MIN), view_as<float>(VEC_HULL_MAX), MASK_PLAYERSOLID|CONTENTS_HITBOX, CanTeleportPlayer_TraceFilter);
	if (!TR_DidHit())
	{
		vecOrigin = newPos;
		return true;
	}

  	return false;
}

static stock bool CanTeleportPlayer_TraceFilter(int entity, int mask, any data)
{
	CBaseEntity pEntity = CBaseEntity(entity);
	if (pEntity.IsPlayer() || pEntity.IsPickupItem())
	{
		return false;
	}
	return true;
}

stock float PlayerDotProductToEntity(CBasePlayer pPlayer, CBaseEntity pEnt)
{
	float entOrigin[3];
	pEnt.GetAbsOrigin(entOrigin);
	return PlayerDotProductToPoint(pPlayer, entOrigin);
}

stock float PlayerDotProductToEntityCenter(CBasePlayer pPlayer, CBaseEntity pEnt)
{
	float vecCenter[3];
	pEnt.WorldSpaceCenter(vecCenter);
	return PlayerDotProductToPoint(pPlayer, vecCenter);
}

stock float PlayerDotProductToPoint(CBasePlayer pPlayer, const float vecPoint[3])
{
	float angles[3], origin[3], fwd[3], targetDir[3];
	pPlayer.GetEyeAngles(angles);
	GetAngleVectors(angles, fwd, NULL_VECTOR, NULL_VECTOR);

	pPlayer.GetEyePosition(origin);
	MakeVectorFromPoints(origin, vecPoint, targetDir);
	NormalizeVector(targetDir, targetDir);

	return GetVectorDotProduct(fwd, targetDir);
}

stock void SetClientGamerules(const char[] szGamerulesClass)
{
	int iTable = FindStringTable("GameRulesCreation");
	if (iTable == INVALID_STRING_TABLE)
	{
		ThrowError("Could not find string table GameRulesCreation !");
	}
	SetStringTableData(iTable, 0, szGamerulesClass, strlen(szGamerulesClass) + 1);
}

stock int GetClientGamerules(char[] szGamerulesClass, int iMaxLength)
{
	int iTable = FindStringTable("GameRulesCreation");
	if (iTable == INVALID_STRING_TABLE)
	{
		ThrowError("Could not find string table GameRulesCreation !");
	}
	return GetStringTableData(iTable, 0, szGamerulesClass, iMaxLength);
}