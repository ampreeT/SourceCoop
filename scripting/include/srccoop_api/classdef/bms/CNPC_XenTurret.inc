#pragma newdecls required
#pragma semicolon 1

enum CNPC_XenTurret_Cond
{
	COND_XENTURRET_PLAYER_ZONE_CHANGED = view_as<int>(LAST_SHARED_CONDITION),
}

enum CNPC_XenTurret_Schedule
{
	SCHED_XENTURRET_IDLE = 88,
	SCHED_XENTURRET_ALERT = 89,
	SCHED_XENTURRET_CHARGING = 90,
	SCHED_XENTURRET_FIRE = 91,
	SCHED_XENTURRET_CHARGE_AND_FIRE = 92,
}

enum CNPC_XenTurret_Task
{
	TASK_XENTURRET_CHARGE_START = 150,
	TASK_XENTURRET_CHARGE_END = 151,
	TASK_XENTURRET_ATTACK_START = 152,
	TASK_XENTURRET_ATTACK_END = 153,
}

methodmap CNPC_XenTurret < CAI_BaseNPC
{
	public CNPC_XenTurret(const int iEntIndex = -1)
	{
		return view_as<CNPC_XenTurret>(CAI_BaseNPC(iEntIndex));
	}

	public CBeam GetBeam()
	{
		return CBeam(GetEntPropEnt(this.entindex, Prop_Data, "m_hBeam"));
	}
	public void SetBeam(const CBeam pBeam)
	{
		SetEntPropEnt(this.entindex, Prop_Data, "m_hBeam", pBeam.entindex);
	}
	public float GetRangeOuter()
	{
		return GetEntPropFloat(this.entindex, Prop_Data, "m_fRangeOuter");
	}
	public void SetRangeOuter(const float flRangeOuter)
	{
		SetEntPropFloat(this.entindex, Prop_Data, "m_fRangeOuter", flRangeOuter);
	}
	public float GetRangeInner()
	{
		return GetEntPropFloat(this.entindex, Prop_Data, "m_fRangeInner");
	}
	public void SetRangeInner(const float flRangeInner)
	{
		SetEntPropFloat(this.entindex, Prop_Data, "m_fRangeInner", flRangeInner);
	}
	public int GetShield()
	{
		return GetEntProp(this.entindex, Prop_Data, "m_nShield");
	}
	public void SetShield(const int iShield)
	{
		SetEntProp(this.entindex, Prop_Data, "m_nShield", iShield);
	}
	public CSoundPatch GetFireSound()
	{
		static int iOffset = -1;
		if (iOffset == -1)
		{
			iOffset = FindDataMapInfo(this.entindex, "m_sndFire");
			if (iOffset == -1)
				return CSoundPatch.FromAddress(Address_Null);
		}
		Address pAddr = this.address;
		if (pAddr == Address_Null)
			return CSoundPatch.FromAddress(Address_Null);
		return CSoundPatch.FromAddress(view_as<Address>(LoadFromAddress(pAddr + iOffset, NumberType_Int32)));
	}
	public CSoundPatch GetChargeSound()
	{
		static int iOffset = -1;
		if (iOffset == -1)
		{
			iOffset = FindDataMapInfo(this.entindex, "m_sndCharge");
			if (iOffset == -1)
				return CSoundPatch.FromAddress(Address_Null);
		}
		Address pAddr = this.address;
		if (pAddr == Address_Null)
			return CSoundPatch.FromAddress(Address_Null);
		return CSoundPatch.FromAddress(view_as<Address>(LoadFromAddress(pAddr + iOffset, NumberType_Int32)));
	}
}
