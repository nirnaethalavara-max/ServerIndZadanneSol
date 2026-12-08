#include <windows.h> 
#include <initguid.h> 
#include "CIFN_07.h" 
#include "Registry.h"

long g_lObjs = 0; 
long g_lLocks = 0;

static HMODULE g_hModule = NULL; // DLL module handle
// Friendly name of component
const wchar_t g_szFriendlyName[] = L"TCP_Lab1 ÑIFN_07 Component 50321";
// Version-independent ProgID
const wchar_t g_szVerIndProgID[] = L"ÑIFN_07.ÑIFN_07Component";
// ProgID
const wchar_t g_szProgID[] = L"ÑIFN_07.ÑIFN_07Component.1";

STDAPI DllGetClassObject(REFCLSID rclsid, REFIID riid, void** ppv) {
	HRESULT hr; 
	MathClassFactory* pCF; 
	pCF = 0; // Make sure the CLSID is for our Expression component 
	if ( rclsid != CLSID_ÑIFN_07)
		return( E_FAIL ); 
	pCF = new MathClassFactory; 
	if ( pCF == 0 ) 
		return( E_OUTOFMEMORY ); 
	hr = pCF->QueryInterface( riid, ppv ); 
	// Check for failure of QueryInterface 
	if ( FAILED( hr ) ) 
	{ 
		delete pCF; 
		pCF = 0; 
	} 
	return hr; 
}

STDAPI DllCanUnloadNow(void)
{
	if (g_lObjs || g_lLocks)
		return(S_FALSE);
	else return(S_OK);
}

STDAPI DllRegisterServer()
{
	return RegisterServer(g_hModule,
		CLSID_ÑIFN_07,
		g_szFriendlyName,
		g_szVerIndProgID,
		g_szProgID);
}

STDAPI DllUnregisterServer()
{
	return UnregisterServer(CLSID_ÑIFN_07,
		g_szVerIndProgID,
		g_szProgID);
}

BOOL APIENTRY DllMain(HANDLE hModule, DWORD dwReason, void* lpReserved)
{
	if (dwReason == DLL_PROCESS_ATTACH)
	{
		g_hModule = (HMODULE)hModule;
	}
	return TRUE;
}