#pragma newdecls required
#pragma semicolon 1

//------------------------------------------------------
// CNPC_XenTurret - npc_xenturret
//------------------------------------------------------
static int g_iXenTurretTraceRayHookId = INVALID_HOOK_ID;
static float g_vecXenTurretBeamTarget[3];
static bool g_bXenTurretPatchNextTrace;
static bool g_bXenTurretExtraBeamCall;
static CBasePlayer g_pXenTurretTargets[MAXPLAYERS];
static int g_iXenTurretTargetCount;

public void Hook_XenTurretSpawnPost(int iEntIndex)
{
	// Use our fixed model, which doesn't have the clientside particles which affected everyone's screens even when they shouldn't.
	static char szNewModel[] = "models/props_xen/xen_turret_mpfix.mdl";
	if (PrecacheModel(szNewModel))
	{
		SetEntityModel(iEntIndex, szNewModel);
	}
}

// Hides extra beams whenever SelectSchedule runs (matching native m_hBeam hiding) and prevents
// starting an attack session when no player is actually visible within m_fRangeInner.
public MRESReturn Hook_XenTurretSelectSchedulePost(int _this, DHookReturn hReturn)
{
	CNPC_XenTurret pTurret = CNPC_XenTurret(_this);
	HideXenTurretExtraBeams(pTurret);
	pTurret.GetFireSound().Stop();
	pTurret.GetChargeSound().Stop();

	if (view_as<CNPC_XenTurret_Schedule>(hReturn.Value) == SCHED_XENTURRET_CHARGE_AND_FIRE)
	{
		CBeam pBeam = pTurret.GetBeam();
		if (pBeam != NULL_CBASEENTITY)
		{
			float vecBeamStart[3];
			pBeam.GetAbsOrigin(vecBeamStart);
			CBasePlayer pAny[1];
			if (GetVisiblePlayers(pTurret, vecBeamStart, pAny, sizeof(pAny), pTurret.GetRangeInner(), _, CLIENTFILTER_DEFAULT | CLIENTFILTER_TARGETABLE) == 0)
			{
				hReturn.Value = view_as<int>(SCHED_XENTURRET_ALERT);
				return MRES_Override;
			}
		}
	}
	return MRES_Ignored;
}

// Intercepts CNPC_XenTurret::RunTask (TASK_XENTURRET_ATTACK_START) so the turret fires a beam
// at every visible player in m_fRangeInner (aiming at WorldSpaceCenter) and only stops on its
// own cooldown/duration or when all players leave visible range.
public MRESReturn Hook_XenTurretRunTask(int _this, DHookParam hParams)
{
	if (g_bXenTurretExtraBeamCall)
		return MRES_Ignored;

	Task_t pTask = DHookGetParam(hParams, 1);
	if (view_as<CNPC_XenTurret_Task>(pTask.GetTask()) != TASK_XENTURRET_ATTACK_START)
		return MRES_Ignored;

	CNPC_XenTurret pTurret = CNPC_XenTurret(_this);
	CBeam pMainBeam = pTurret.GetBeam();
	if (pMainBeam == NULL_CBASEENTITY)
		return MRES_Ignored;

	float vecBeamStart[3];
	pMainBeam.GetAbsOrigin(vecBeamStart);
	g_iXenTurretTargetCount = GetVisiblePlayers(pTurret, vecBeamStart, g_pXenTurretTargets, sizeof(g_pXenTurretTargets), pTurret.GetRangeInner(), _, CLIENTFILTER_DEFAULT | CLIENTFILTER_TARGETABLE);

	if (g_iXenTurretTargetCount == 0)
	{
		// All players are out of visible range; abort the attack session cleanly.
		// Using COND_TASK_FAILED because CAI_BaseNPC::OnLooked clears COND_LOST_PLAYER before MaintainSchedule checks it.
		pMainBeam.SetVisible(false);
		HideXenTurretExtraBeams(pTurret);
		pTurret.GetFireSound().Stop();
		pTurret.SetCondition(view_as<int>(COND_TASK_FAILED), true);
		return MRES_Supercede;
	}

	if (pMainBeam.GetEndEntity() != g_pXenTurretTargets[0])
	{
		pMainBeam.SetEndEntity(g_pXenTurretTargets[0]);
		pMainBeam.SetAttachment(1, g_pXenTurretTargets[0]);
	}

	g_pXenTurretTargets[0].WorldSpaceCenter(g_vecXenTurretBeamTarget);
	g_bXenTurretPatchNextTrace = true;
	g_iXenTurretTraceRayHookId = hkEngineTraceRay.HookRaw(Hook_Pre, IEngineTrace.Get().GetAddress(), Hook_XenTurretTraceRay);
	return MRES_Ignored;
}

public MRESReturn Hook_XenTurretRunTaskPost(int _this, DHookParam hParams)
{
	if (g_bXenTurretExtraBeamCall || g_iXenTurretTraceRayHookId == INVALID_HOOK_ID)
		return MRES_Ignored;

	CNPC_XenTurret pTurret = CNPC_XenTurret(_this);
	CBeam pMainBeam = pTurret.GetBeam();

	// If TraceRay did not fire during native RunTask, the attack duration ended via TaskComplete().
	if (g_bXenTurretPatchNextTrace || pMainBeam == NULL_CBASEENTITY)
	{
		HideXenTurretExtraBeams(pTurret);
		pTurret.GetFireSound().Stop();
	}
	else
	{
		Task_t pTask = DHookGetParam(hParams, 1);
		float flGameTime = GetGameTime();
		int iExtraUsed = 0;

		for (int i = 1; i < g_iXenTurretTargetCount; i++)
		{
			CBasePlayer pTarget = g_pXenTurretTargets[i];
			if (!pTarget.IsValid() || !pTarget.IsAlive())
				continue;

			CBeam pExtraBeam = GetOrCreateXenTurretExtraBeam(pTurret, pMainBeam, iExtraUsed);
			if (pExtraBeam == NULL_CBASEENTITY)
				break;

			if (!pExtraBeam.IsVisible())
			{
				pExtraBeam.SetVisible(true);
				pExtraBeam.SetFireTime(flGameTime);
			}
			if (pExtraBeam.GetEndEntity() != pTarget)
			{
				pExtraBeam.SetEndEntity(pTarget);
				pExtraBeam.SetAttachment(1, pTarget);
			}

			pTarget.WorldSpaceCenter(g_vecXenTurretBeamTarget);
			g_bXenTurretPatchNextTrace = true;

			pTurret.SetBeam(pExtraBeam);
			g_bXenTurretExtraBeamCall = true;
			pTurret.RunTask(pTask);
			g_bXenTurretExtraBeamCall = false;

			iExtraUsed++;
		}

		pTurret.SetBeam(pMainBeam);
		HideXenTurretExtraBeams(pTurret, iExtraUsed);
	}

	g_bXenTurretPatchNextTrace = false;
	g_iXenTurretTargetCount = 0;
	DynamicHook.RemoveHook(g_iXenTurretTraceRayHookId);
	g_iXenTurretTraceRayHookId = INVALID_HOOK_ID;
	return MRES_Ignored;
}

public MRESReturn Hook_XenTurretTraceRay(DHookParam hParams)
{
	if (!g_bXenTurretPatchNextTrace)
		return MRES_Ignored;

	g_bXenTurretPatchNextTrace = false;

	Ray_t pRay = Ray_t.FromAddress(hParams.GetAddress(1));
	float vecStart[3];
	pRay.GetStart(vecStart);
	pRay.Init(vecStart, g_vecXenTurretBeamTarget);
	return MRES_Ignored;
}

public MRESReturn Hook_XenTurretEventKilledPost(int _this, DHookParam hParams)
{
	KillXenTurretExtraBeams(CNPC_XenTurret(_this));
	return MRES_Ignored;
}

public MRESReturn Hook_XenTurretUpdateOnRemove(int _this)
{
	KillXenTurretExtraBeams(CNPC_XenTurret(_this));
	return MRES_Ignored;
}

static CBeam GetOrCreateXenTurretExtraBeam(CNPC_XenTurret pTurret, CBeam pTemplate, int iIndex)
{
	ArrayList hBeams = pTurret.GetUserData("m_hExtraBeams", 0);
	if (hBeams == null)
	{
		hBeams = new ArrayList();
		pTurret.SetUserData("m_hExtraBeams", hBeams);
	}

	if (iIndex < hBeams.Length)
	{
		CBeam pBeam = hBeams.Get(iIndex);
		if (pBeam.IsValid())
			return pBeam;
	}

	g_bTempDontHookEnts = true;
	CBeam pNewBeam = pTemplate.Clone();
	g_bTempDontHookEnts = false;
	if (pNewBeam == NULL_CBASEENTITY)
		return NULL_CBASEENTITY;

	pNewBeam.SetVisible(false);

	if (iIndex < hBeams.Length)
	{
		hBeams.Set(iIndex, pNewBeam);
	}
	else
	{
		hBeams.Push(pNewBeam);
	}
	return pNewBeam;
}

static void HideXenTurretExtraBeams(CNPC_XenTurret pTurret, int iStartIndex = 0)
{
	ArrayList hBeams = pTurret.GetUserData("m_hExtraBeams", 0);
	if (hBeams == null)
		return;

	for (int i = iStartIndex; i < hBeams.Length; i++)
	{
		CBeam pBeam = hBeams.Get(i);
		if (pBeam.IsValid() && pBeam.IsVisible())
		{
			pBeam.SetVisible(false);
		}
	}
}

static void KillXenTurretExtraBeams(CNPC_XenTurret pTurret)
{
	ArrayList hBeams = pTurret.GetUserData("m_hExtraBeams", 0);
	if (hBeams == null)
		return;

	for (int i = 0; i < hBeams.Length; i++)
	{
		CBeam pBeam = hBeams.Get(i);
		if (pBeam.IsValid())
		{
			pBeam.Kill();
		}
	}
	delete hBeams;
	pTurret.SetUserData("m_hExtraBeams", 0);
}
