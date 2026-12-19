// DynApi.cpp : dynamic loading wrappers for APIs that may be missing
//

#include "stdafx.h"
#include "DynApi.h"

#include <string.h>

#ifndef SEE_MASK_NOCLOSEPROCESS
#define SEE_MASK_NOCLOSEPROCESS 0x00000040
#endif

typedef DWORD (WINAPI *PFN_GetProcessVersion)(DWORD);
typedef DWORD (WINAPI *PFN_SHGetFileInfoA)(LPCSTR, DWORD, SHFILEINFOA*, UINT, UINT);
typedef BOOL (WINAPI *PFN_ShellExecuteExA)(LPSHELLEXECUTEINFOA);

static PFN_GetProcessVersion s_pfnGetProcessVersion = NULL;
static PFN_SHGetFileInfoA s_pfnSHGetFileInfoA = NULL;
static PFN_ShellExecuteExA s_pfnShellExecuteExA = NULL;
static BOOL s_bTriedGetProcessVersion = FALSE;
static BOOL s_bTriedSHGetFileInfoA = FALSE;
static BOOL s_bTriedShellExecuteExA = FALSE;

static HMODULE GetLoadedModule(LPCSTR pszName)
{
	HMODULE hModule = GetModuleHandleA(pszName);
	if (!hModule)
		hModule = LoadLibraryA(pszName);
	return hModule;
}

static PFN_GetProcessVersion ResolveGetProcessVersion()
{
	if (!s_bTriedGetProcessVersion)
	{
		s_bTriedGetProcessVersion = TRUE;
		HMODULE hModule = GetLoadedModule("kernel32.dll");
		if (hModule)
			s_pfnGetProcessVersion =
				(PFN_GetProcessVersion)GetProcAddress(hModule, "GetProcessVersion");
	}
	return s_pfnGetProcessVersion;
}

static PFN_SHGetFileInfoA ResolveSHGetFileInfoA()
{
	if (!s_bTriedSHGetFileInfoA)
	{
		s_bTriedSHGetFileInfoA = TRUE;
		HMODULE hModule = GetLoadedModule("shell32.dll");
		if (hModule)
			s_pfnSHGetFileInfoA =
				(PFN_SHGetFileInfoA)GetProcAddress(hModule, "SHGetFileInfoA");
	}
	return s_pfnSHGetFileInfoA;
}

static PFN_ShellExecuteExA ResolveShellExecuteExA()
{
	if (!s_bTriedShellExecuteExA)
	{
		s_bTriedShellExecuteExA = TRUE;
		HMODULE hModule = GetLoadedModule("shell32.dll");
		if (hModule)
			s_pfnShellExecuteExA =
				(PFN_ShellExecuteExA)GetProcAddress(hModule, "ShellExecuteExA");
	}
	return s_pfnShellExecuteExA;
}

extern "C" DWORD WINAPI DynGetProcessVersion(DWORD ProcessId)
{
	PFN_GetProcessVersion pfn = ResolveGetProcessVersion();
	if (pfn)
		return pfn(ProcessId);

	// Fallback: derive the version from GetVersion().  If that is not
	// usable either, report Windows 4.0 (the original target platform).
	DWORD dwVersion = GetVersion();
	DWORD dwMajor = dwVersion & 0xFF;
	DWORD dwMinor = (dwVersion >> 8) & 0xFF;
	if (dwMajor == 0)
		return 0x00040000;
	return (dwMajor << 16) | dwMinor;
}

extern "C" DWORD WINAPI DynSHGetFileInfoA(LPCSTR pszPath, DWORD dwFileAttributes,
	SHFILEINFOA* psfi, UINT cbFileInfo, UINT uFlags)
{
	PFN_SHGetFileInfoA pfn = ResolveSHGetFileInfoA();
	if (pfn)
		return pfn(pszPath, dwFileAttributes, psfi, cbFileInfo, uFlags);

	// Fallback: provide the basic information that can be obtained without
	// the shell helper functions.
	DWORD dwResult = 0;
	if (psfi && cbFileInfo >= sizeof(SHFILEINFOA))
	{
		memset(psfi, 0, sizeof(SHFILEINFOA));
		psfi->iIcon = -1;
		if (uFlags & SHGFI_DISPLAYNAME)
		{
			const char* pszName = pszPath ? pszPath : "";
			const char* pszSlash = strrchr(pszName, '\\');
			if (pszSlash && pszSlash[1])
				pszName = pszSlash + 1;
			lstrcpynA(psfi->szDisplayName, pszName, sizeof(psfi->szDisplayName));
			dwResult |= SHGFI_DISPLAYNAME;
		}
		if (uFlags & SHGFI_TYPENAME)
		{
			lstrcpynA(psfi->szTypeName, "File", sizeof(psfi->szTypeName));
			dwResult |= SHGFI_TYPENAME;
		}
		if (uFlags & SHGFI_ATTRIBUTES)
		{
			DWORD dwAttributes = dwFileAttributes;
			if (!(uFlags & SHGFI_USEFILEATTRIBUTES) || dwAttributes == 0xFFFFFFFF)
			{
				if (pszPath)
					dwAttributes = GetFileAttributesA(pszPath);
				else
					dwAttributes = 0xFFFFFFFF;
			}
			psfi->dwAttributes = dwAttributes;
			if (dwAttributes != 0xFFFFFFFF || !pszPath)
				dwResult |= SHGFI_ATTRIBUTES;
		}
	}
	return dwResult;
}

extern "C" BOOL WINAPI DynShellExecuteExA(LPSHELLEXECUTEINFOA lpExecInfo)
{
	PFN_ShellExecuteExA pfn = ResolveShellExecuteExA();
	if (pfn)
		return pfn(lpExecInfo);

	// Fallback: use ShellExecuteA when the extended entry point is missing.
	if (!lpExecInfo || !lpExecInfo->lpFile)
		return FALSE;
	LPCSTR pszVerb = lpExecInfo->lpVerb ? lpExecInfo->lpVerb : "open";
	int nShow = lpExecInfo->nShow ? lpExecInfo->nShow : SW_SHOWNORMAL;
	HINSTANCE hInst = ShellExecuteA(lpExecInfo->hwnd, pszVerb,
		lpExecInfo->lpFile, lpExecInfo->lpParameters,
		lpExecInfo->lpDirectory, nShow);
	lpExecInfo->hInstApp = hInst;
	if ((UINT)hInst > 32)
	{
		if (lpExecInfo->fMask & SEE_MASK_NOCLOSEPROCESS)
			lpExecInfo->hProcess = NULL;
		return TRUE;
	}
	return FALSE;
}
