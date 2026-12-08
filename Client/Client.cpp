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
	IFN_07* pMath = NULL;

	// Атрымліваем экзэмпляр COM-кампанента
	hr = CoCreateInstance(clsid, NULL, CLSCTX_INPROC_SERVER,
		IID_IFN_07, (void**)&pMath);

	if (FAILED(hr) || pMath == NULL)
	{
		printf("Failed to create server instance. HR = 0x%08X \n", hr);
		CoUninitialize();
		return -1;
	}

	float result1 = 0.0f;
	double result2 = 0.0;
	pMath->Fun71(20, 7, &result1);
	printf("20 / 7 is %f \n", result1);

	pMath->Fun72(200, 123, &result2);
	printf("200 * 123 / 3.14 is %lf \n", result2);

	// Запыт дадатковага інтэрфейсу IVer праз QueryInterface
	IVer* pExtra = NULL;
	hr = pMath->QueryInterface(IID_IVer, (void**)&pExtra);

	if (SUCCEEDED(hr) && pExtra != NULL)
	{
		wchar_t* authorName = NULL;
		pExtra->GetAuthor((wchar_t*)L"Каханоўская К.Ю.", &authorName);

		if (authorName != NULL)
		{
			wprintf(L"%s\n", authorName);
			CoTaskMemFree(authorName); // Вызваляем памяць, выдзеленую серверам
		}
		pExtra->Release();
	}

	printf("Releasing instance \n");
	pMath->Release();
	printf("Shutting down COM\n");
	CoUninitialize();
	return 0;
}
