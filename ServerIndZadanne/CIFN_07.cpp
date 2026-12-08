#include <windows.h> 
#include "CIFN_07.h"
#include <corecrt_wstdio.h>

CIFN_07::CIFN_07()
{
	m_lRef = 0; 
	// Увеличить значение внешнего счетчика объектов 
	InterlockedIncrement( &g_lObjs ); 
}

CIFN_07::~CIFN_07()
{ 
	// Уменьшить значение внешнего счетчика объектов 
	InterlockedDecrement( &g_lObjs ); 
}

STDMETHODIMP CIFN_07::QueryInterface(REFIID riid, void** ppv) 
{ 
	*ppv = 0; 
if (riid == IID_IUnknown || riid == IID_IFN_07)
*ppv = (IFN_07*)this;
else if (riid == IID_IVer)
*ppv = (IVer*)this; // Выдаем "фільтр" для другога інтэрфейсу
if (*ppv) 
{ 
	AddRef(); 
	return(S_OK); 
} 
return (E_NOINTERFACE); 
} 

STDMETHODIMP_(ULONG) CIFN_07::AddRef()
{ 
	return InterlockedIncrement(&m_lRef); 
} 

STDMETHODIMP_(ULONG) CIFN_07::Release()
{ 
	if (InterlockedDecrement(&m_lRef) == 0) 
	{ 
		delete this; 
		return 0; 
	} 
	return m_lRef; 
}

STDMETHODIMP CIFN_07::Fun71(int a, int b, float* res)
{
	// 1. Праверка паказальніка
	if (res == NULL) return E_POINTER;

	// 2. Праверка на дзяленне на нуль
	if (b == 0) return E_INVALIDARG;

	// 3. Прывядзенне тыпаў: (float)a / b
	*res = (float)a / b;

	return S_OK;
}

STDMETHODIMP CIFN_07::Fun72(int a, int b, double* res)
{
	// 1. Праверка паказальніка
	if (res == NULL) return E_POINTER;
	
	*res = (double)a * b / 3.14;

	return S_OK;
}


STDMETHODIMP CIFN_07::Fun73(double in, double* out) 
{
	if (!out) return E_POINTER;

	*out = in * in;

	return S_OK;
}

MathClassFactory::MathClassFactory() 
{ 
	m_lRef = 0; 
} 
MathClassFactory::~MathClassFactory() 
{

}

STDMETHODIMP MathClassFactory::QueryInterface(REFIID riid, void** ppv) 
{ *ppv = 0; 
if (riid == IID_IUnknown || riid == IID_IClassFactory) 
*ppv = this; 
if (*ppv) 
{ 
	AddRef(); 
	return S_OK; 
} 
return(E_NOINTERFACE); 
}

STDMETHODIMP_(ULONG) MathClassFactory::AddRef() 
{ 
	return InterlockedIncrement(&m_lRef); 
} 

STDMETHODIMP_(ULONG) MathClassFactory::Release() {
	if (InterlockedDecrement(&m_lRef) == 0) 
	{ 
		delete this; 
		return 0; 
	} 
	return m_lRef;
}

STDMETHODIMP MathClassFactory::CreateInstance(LPUNKNOWN pUnkOuter, REFIID riid, void** ppvObj) 
{ 
	CIFN_07* pCIFN_07;
	HRESULT hr; 
	*ppvObj = 0; 
	pCIFN_07 = new CIFN_07;
	if (pCIFN_07 == 0)
	return(E_OUTOFMEMORY); 
	hr = pCIFN_07->QueryInterface(riid, ppvObj);
	if (FAILED(hr)) 
	delete pCIFN_07;
	return hr; 
}

STDMETHODIMP MathClassFactory::LockServer(BOOL fLock) 
{ 
	if (fLock) 
	InterlockedIncrement(&g_lLocks); 
	else InterlockedDecrement(&g_lLocks); 
	return S_OK; 
}

STDMETHODIMP CIFN_07::GetAuthor(wchar_t* name, wchar_t** author) {
	if (author == NULL || name == NULL) return E_POINTER;

	// 1. Вылучаем памяць 
	wchar_t* result = (wchar_t*)CoTaskMemAlloc(128 * sizeof(wchar_t));
	if (result == NULL) return E_OUTOFMEMORY;

	// 2. Бярэм 'name' ад кліента і дадаем сваю групу
	// %ls — гэта фармат для Unicode радкоў
	swprintf_s(result, 128, L"Аўтар: %ls, група: 50321", name);

	// 3. Аддаем адрас гатовага радка кліенту
	*author = result;
	return S_OK;
}

