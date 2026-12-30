#pragma newdecls required
#pragma semicolon 1

methodmap CBeam < CBaseEntity
{
	public CBeam(const int iEntIndex = -1)
	{
		return view_as<CBeam>(CBaseEntity(iEntIndex));
	}
	public static CBeam Create()
	{
		return CBeam(CreateEntityByName("beam"));
	}

	public int GetAttachmentCount()
	{
		return GetEntProp(this.entindex, Prop_Send, "m_nNumBeamEnts");
	}
	public void SetAttachmentCount(const int iAttachmentCount)
	{
		SetEntProp(this.entindex, Prop_Send, "m_nNumBeamEnts", iAttachmentCount);
	}
	public BeamType_t GetBeamType()
	{
		return view_as<BeamType_t>(GetEntProp(this.entindex, Prop_Send, "m_nBeamType"));
	}
	public int SetBeamType(const BeamType_t eBeamtype)
	{
		SetEntProp(this.entindex, Prop_Send, "m_nBeamType", eBeamtype);
	}
	public CBaseEntity GetAttachment(const int iIndex)
	{
		return CBaseEntity(GetEntPropEnt(this.entindex, Prop_Send, "m_hAttachEntity", iIndex));
	}
	public void SetAttachment(const int iIndex, CBaseEntity pEntity)
	{
		SetEntPropEnt(this.entindex, Prop_Send, "m_hAttachEntity", pEntity.entindex, iIndex);
	}
	public int GetAttachIndex(const int iIndex)
	{
		return GetEntProp(this.entindex, Prop_Send, "m_nAttachIndex", _, iIndex);
	}
	public void SetAttachIndex(const int iIndex, const int iAttachment)
	{
		SetEntProp(this.entindex, Prop_Send, "m_nAttachIndex", iAttachment, _, iIndex);
	}
	public int GetBeamFlags()
	{
		return GetEntProp(this.entindex, Prop_Send, "m_nBeamFlags");
	}
	public void SetBeamFlags(const int iFlags)
	{
		SetEntProp(this.entindex, Prop_Send, "m_nBeamFlags", iFlags);
	}
	public float GetWidth()
	{
		return GetEntPropFloat(this.entindex, Prop_Send, "m_fWidth");
	}
	public void SetWidth(const float flWidth)
	{
		SetEntPropFloat(this.entindex, Prop_Send, "m_fWidth", flWidth);
	}
	public float GetEndWidth()
	{
		return GetEntPropFloat(this.entindex, Prop_Send, "m_fEndWidth");
	}
	public void SetEndWidth(const float flEndWidth)
	{
		SetEntPropFloat(this.entindex, Prop_Send, "m_fEndWidth", flEndWidth);
	}
	public float GetFadeLength()
	{
		return GetEntPropFloat(this.entindex, Prop_Send, "m_fFadeLength");
	}
	public void SetFadeLength(const float flFadeLength)
	{
		SetEntPropFloat(this.entindex, Prop_Send, "m_fFadeLength", flFadeLength);
	}
	public int GetHaloIndex()
	{
		return GetEntProp(this.entindex, Prop_Send, "m_nHaloIndex");
	}
	public void SetHaloIndex(const int iHaloIndex)
	{
		SetEntProp(this.entindex, Prop_Send, "m_nHaloIndex", iHaloIndex);
	}
	public float GetHaloScale()
	{
		return GetEntPropFloat(this.entindex, Prop_Send, "m_fHaloScale");
	}
	public void SetHaloScale(const float flHaloScale)
	{
		SetEntPropFloat(this.entindex, Prop_Send, "m_fHaloScale", flHaloScale);
	}
	public float GetAmplitude()
	{
		return GetEntPropFloat(this.entindex, Prop_Send, "m_fAmplitude");
	}
	public void SetAmplitude(const float flAmplitude)
	{
		SetEntPropFloat(this.entindex, Prop_Send, "m_fAmplitude", flAmplitude);
	}
	public float GetStartFrame()
	{
		return GetEntPropFloat(this.entindex, Prop_Send, "m_fStartFrame");
	}
	public void SetStartFrame(const float flStartFrame)
	{
		SetEntPropFloat(this.entindex, Prop_Send, "m_fStartFrame", flStartFrame);
	}
	public float GetSpeed()
	{
		return GetEntPropFloat(this.entindex, Prop_Send, "m_fSpeed");
	}
	public void SetSpeed(const float flSpeed)
	{
		SetEntPropFloat(this.entindex, Prop_Send, "m_fSpeed", flSpeed);
	}
	public float GetFrameRate()
	{
		return GetEntPropFloat(this.entindex, Prop_Send, "m_flFrameRate");
	}
	public void SetFrameRate(const float flFrameRate)
	{
		SetEntPropFloat(this.entindex, Prop_Send, "m_flFrameRate", flFrameRate);
	}
	public float GetHDRColorScale()
	{
		return GetEntPropFloat(this.entindex, Prop_Send, "m_flHDRColorScale");
	}
	public void SetHDRColorScale(const float flScale)
	{
		SetEntPropFloat(this.entindex, Prop_Send, "m_flHDRColorScale", flScale);
	}
	public bool IsVisible()
	{
		return !(this.m_fEffects & EF_NODRAW);
	}
	public void SetVisible(const bool bVisible)
	{
		if (bVisible)
		{
			this.m_fEffects &= ~EF_NODRAW;
			this.edictFlags = (this.edictFlags & ~FL_EDICT_DONTSEND) | FL_EDICT_PVSCHECK;
		}
		else
		{
			this.m_fEffects |= EF_NODRAW;
			this.edictFlags = (this.edictFlags & ~(FL_EDICT_ALWAYS | FL_EDICT_PVSCHECK)) | FL_EDICT_DONTSEND;
		}
	}
	public void GetEndPos(float vec3Buffer[3])
	{
		GetEntPropVector(this.entindex, Prop_Send, "m_vecEndPos", vec3Buffer);
	}
	public void SetEndPos(const float vec3EndPos[3])
	{
		SetEntPropVector(this.entindex, Prop_Send, "m_vecEndPos", vec3EndPos);
	}
	public float GetFireTime()
	{
		return GetEntPropFloat(this.entindex, Prop_Data, "m_flFireTime");
	}
	public void SetFireTime(const float flFireTime)
	{
		SetEntPropFloat(this.entindex, Prop_Data, "m_flFireTime", flFireTime);
	}
	public float GetDamage()
	{
		return GetEntPropFloat(this.entindex, Prop_Data, "m_flDamage");
	}
	public void SetDamage(const float flDamage)
	{
		SetEntPropFloat(this.entindex, Prop_Data, "m_flDamage", flDamage);
	}
	public CBaseEntity GetEndEntity()
	{
		return CBaseEntity(GetEntPropEnt(this.entindex, Prop_Data, "m_hEndEntity"));
	}
	public void SetEndEntity(const CBaseEntity pEntity)
	{
		SetEntPropEnt(this.entindex, Prop_Data, "m_hEndEntity", pEntity.entindex);
	}
	public void RelinkBeam()
	{
		float vecOrigin[3], vecStart[3], vecEnd[3], vecMins[3], vecMaxs[3];
		this.GetAbsOrigin(vecOrigin);
		vecStart = vecOrigin;

		BeamType_t eBeamType = this.GetBeamType();
		if (eBeamType == BEAM_ENTS)
		{
			CBaseEntity pStartEnt = this.GetAttachment(0);
			if (pStartEnt != NULL_CBASEENTITY)
			{
				pStartEnt.GetAbsOrigin(vecStart);
			}
		}

		this.GetEndPos(vecEnd);
		if (eBeamType == BEAM_ENTS || eBeamType == BEAM_ENTPOINT)
		{
			CBaseEntity pEndEnt = this.GetEndEntity();
			if (pEndEnt != NULL_CBASEENTITY)
			{
				pEndEnt.GetAbsOrigin(vecEnd);
			}
		}

		for (int i = 0; i < 3; i++)
		{
			vecMins[i] = (vecStart[i] < vecEnd[i] ? vecStart[i] : vecEnd[i]) - vecOrigin[i];
			vecMaxs[i] = (vecStart[i] > vecEnd[i] ? vecStart[i] : vecEnd[i]) - vecOrigin[i];
		}
		this.SetCollisionBounds(vecMins, vecMaxs);
	}
	public CBeam Clone()
	{
		CBeam pClone = CBeam.Create();
		if (pClone == NULL_CBASEENTITY)
			return NULL_CBASEENTITY;

		char szModel[MAX_MODELNAME];
		this.GetModelName(szModel, sizeof(szModel));
		pClone.SetModelName(szModel);
		pClone.Spawn();
		pClone.SetModelIndex(this.GetModelIndex());

		pClone.SetRenderColor(this.GetRenderColor());
		pClone.SetRenderMode(this.GetRenderMode());
		pClone.SetRenderFx(this.GetRenderFx());

		pClone.SetBeamType(this.GetBeamType());
		pClone.SetBeamFlags(this.GetBeamFlags());
		pClone.SetAttachmentCount(this.GetAttachmentCount());
		pClone.SetAttachIndex(0, this.GetAttachIndex(0));
		pClone.SetWidth(this.GetWidth());
		pClone.SetEndWidth(this.GetEndWidth());
		pClone.SetFadeLength(this.GetFadeLength());
		pClone.SetHaloIndex(this.GetHaloIndex());
		pClone.SetHaloScale(this.GetHaloScale());
		pClone.SetAmplitude(this.GetAmplitude());
		pClone.SetStartFrame(this.GetStartFrame());
		pClone.SetSpeed(this.GetSpeed());
		pClone.SetFrameRate(this.GetFrameRate());
		pClone.SetHDRColorScale(this.GetHDRColorScale());

		float vecOrigin[3], vecEndPos[3];
		this.GetAbsOrigin(vecOrigin);
		this.GetEndPos(vecEndPos);
		pClone.Teleport(vecOrigin);
		pClone.SetEndPos(vecEndPos);
		pClone.RelinkBeam();

		return pClone;
	}
}
