#pragma newdecls required
#pragma semicolon 1

#if defined SRCCOOP_BLACKMESA
	#define RAY_T_OFFSET_ISRAY		0x44
	#define RAY_T_OFFSET_ISSWEPT	0x45
#else
	#define RAY_T_OFFSET_ISRAY		0x40
	#define RAY_T_OFFSET_ISSWEPT	0x41
#endif

methodmap Ray_t
{
	public static Ray_t FromAddress(const Address pAddress)
	{
		return view_as<Ray_t>(pAddress);
	}

	public Address GetAddress()
	{
		return view_as<Address>(this);
	}
	public void GetStart(float vec3Buffer[3])
	{
		LoadVec3FromAddress(this.GetAddress() + 0x00, vec3Buffer);
	}
	public void SetStart(const float vec3Start[3])
	{
		StoreVec3ToAddress(this.GetAddress() + 0x00, vec3Start);
	}
	public void GetDelta(float vec3Buffer[3])
	{
		LoadVec3FromAddress(this.GetAddress() + 0x10, vec3Buffer);
	}
	public void SetDelta(const float vec3Delta[3])
	{
		StoreVec3ToAddress(this.GetAddress() + 0x10, vec3Delta);
	}
	public void GetStartOffset(float vec3Buffer[3])
	{
		LoadVec3FromAddress(this.GetAddress() + 0x20, vec3Buffer);
	}
	public void SetStartOffset(const float vec3StartOffset[3])
	{
		StoreVec3ToAddress(this.GetAddress() + 0x20, vec3StartOffset);
	}
	public void GetExtents(float vec3Buffer[3])
	{
		LoadVec3FromAddress(this.GetAddress() + 0x30, vec3Buffer);
	}
	public void SetExtents(const float vec3Extents[3])
	{
		StoreVec3ToAddress(this.GetAddress() + 0x30, vec3Extents);
	}
	#if defined SRCCOOP_BLACKMESA
	public Address GetWorldAxisTransform()
	{
		return view_as<Address>(LoadFromAddress(this.GetAddress() + 0x40, NumberType_Int32));
	}
	public void SetWorldAxisTransform(const Address pTransform)
	{
		StoreToAddress(this.GetAddress() + 0x40, pTransform, NumberType_Int32);
	}
	#endif
	public bool IsRay()
	{
		return LoadFromAddress(this.GetAddress() + RAY_T_OFFSET_ISRAY, NumberType_Int8) != 0;
	}
	public void SetIsRay(const bool bIsRay)
	{
		StoreToAddress(this.GetAddress() + RAY_T_OFFSET_ISRAY, bIsRay, NumberType_Int8);
	}
	public bool IsSwept()
	{
		return LoadFromAddress(this.GetAddress() + RAY_T_OFFSET_ISSWEPT, NumberType_Int8) != 0;
	}
	public void SetIsSwept(const bool bIsSwept)
	{
		StoreToAddress(this.GetAddress() + RAY_T_OFFSET_ISSWEPT, bIsSwept, NumberType_Int8);
	}
	public void Init(const float vec3Start[3], const float vec3End[3])
	{
		float vec3Delta[3], vec3Zero[3];
		SubtractVectors(vec3End, vec3Start, vec3Delta);
		this.SetStart(vec3Start);
		this.SetDelta(vec3Delta);
		this.SetStartOffset(vec3Zero);
		this.SetExtents(vec3Zero);
		#if defined SRCCOOP_BLACKMESA
		this.SetWorldAxisTransform(Address_Null);
		#endif
		this.SetIsRay(true);
		this.SetIsSwept(GetVectorLength(vec3Delta, true) != 0.0);
	}
}

#undef RAY_T_OFFSET_ISRAY
#undef RAY_T_OFFSET_ISSWEPT
