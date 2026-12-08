#include <windows.h>
#include <tchar.h>
#include <stdio.h>
#include <initguid.h>
#include "../ServerIndZadanne/IFN_07.h"
#include <locale.h>

int main(int argc, char* argv[])
{
	setlocale(LC_ALL, "Russian");
	printf("Initializing COM \n");
	if (FAILED(CoInitialize(NULL)))
	{
		printf("Unable to initialize COM \n");
		return -1;
	}
	HRESULT hr;
	CLSID clsid = CLSID_СIFN_07;
	IFN_07* pMath;

	// Получить компонент CMath
	hr = CoCreateInstance(clsid, NULL, CLSCTX_INPROC,
		IID_IFN_07, (void**)&pMath);


	if (FAILED(hr))
	{
		printf("Unable to get CLSID from ProgID. HR = %X \n", hr);
		return -1;
	}

	IClassFactory* pCF;
	// Получить фабрику класса для CMath
	hr = CoCreateInstance(clsid, NULL, CLSCTX_INPROC,
		IID_IFN_07, (void**)&pMath);
	if (FAILED(hr))
	{
		printf("Failed to GetClassObject server instance. HR = %X \n", hr);
		return -1;
	}
	
	if (FAILED(hr))
	{
		printf("Failed to create server instance. HR =%X \n", hr);
		return -1;
	}
	
	float result1;
	double result2;
	pMath->Fun71(20, 7, &result1);
	printf("20 / 7 is %f \n", result1);
	pMath->Fun72(200, 123, &result2);
	printf("200 * 123 / 3.14 is %lf \n", result2);

	IVer* pExtra = NULL;
	hr = pMath->QueryInterface(IID_IVer, (void**)&pExtra); // Запыт новага фільтра	

	if (SUCCEEDED(hr) && pExtra != NULL) {
		wchar_t* authorName = NULL;

		// Перадаем прозвішча (першы параметр)
		pExtra->GetAuthor((wchar_t*)L"Каханоўская К.Ю.", &authorName);

		if (authorName) {
			
			wprintf(L"%s\n", authorName);

			// Вызваляем памяць
			CoTaskMemFree(authorName);
		}
		pExtra->Release();
	}
		
	printf("Releasing instance \n");
	pMath->Release();
	printf("Shuting down COM\n");
	CoUninitialize();
	return 0;
}