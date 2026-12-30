#pragma newdecls required
#pragma semicolon 1

methodmap CSoundPatch
{
	public static CSoundPatch FromAddress(const Address pAddress)
	{
		return view_as<CSoundPatch>(pAddress);
	}

	public Address GetAddress()
	{
		return view_as<Address>(this);
	}
	public float GetShutdownTime()
	{
		return LoadFromAddress(this.GetAddress() + 0x24, NumberType_Int32);
	}
	public void SetShutdownTime(const float flTime)
	{
		StoreToAddress(this.GetAddress() + 0x24, flTime, NumberType_Int32);
	}
	public int GetSoundName(char[] szBuffer, const int iMaxLength)
	{
		Address pName = view_as<Address>(LoadFromAddress(this.GetAddress() + 0x2C, NumberType_Int32));
		return LoadStringFromAddress(pName, szBuffer, iMaxLength);
	}
	public int GetChannel()
	{
		return LoadFromAddress(this.GetAddress() + 0x38, NumberType_Int32);
	}
	public bool IsPlaying()
	{
		return LoadFromAddress(this.GetAddress() + 0x44, NumberType_Int32) != 0;
	}
	public void Stop()
	{
		if (this.GetAddress() != Address_Null && this.IsPlaying())
		{
			// Triggers CSoundPatch::Update() shutdown on the next frame (StopSound + active list removal).
			this.SetShutdownTime(0.0001);
		}
	}
}
