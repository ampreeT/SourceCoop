#pragma newdecls required
#pragma semicolon 1

static IEngineTrace g_EngineTrace;

methodmap IEngineTrace
{
	public static void InitClassdef(const GameData hGameConfig)
	{
		if (!(g_EngineTrace = view_as<IEngineTrace>(GetInterface(hGameConfig, "engine", "IEngineTrace"))))
			SetFailState("Could not get interface for %s", "IEngineTrace");
	}
	public static IEngineTrace Get()
	{
		return g_EngineTrace;
	}

	public Address GetAddress()
	{
		return view_as<Address>(this);
	}
}
