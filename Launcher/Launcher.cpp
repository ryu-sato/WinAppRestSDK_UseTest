// Launcher.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include <windows.h>

typedef int(*_DLL_display)(void);

int _tmain(int argc, _TCHAR* argv[])
{
	TCHAR lpBuffer[256] = _T("D:\\usr\\DevApp\\VisualStudio\\RestSDK_UseTest\\Debug\\RestSDK_UseTest.dll");
	HMODULE hModule = LoadLibrary(lpBuffer);
	if (NULL == hModule)
	{
		return 1;
	}

	_DLL_display func_display = (_DLL_display)GetProcAddress(hModule, "display");
	if (func_display == NULL)
	{
		return 2;
	}

	func_display();

	FreeLibrary(hModule);
	return 0;
}