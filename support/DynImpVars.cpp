// DynImpVars.cpp : source for the import-pointer shim object.
//
// The compiled object (DynImp.obj) has its symbol names rewritten to the
// linker's __imp__ names for the three optional APIs.  That lets the static
// MFC library and our code call the wrappers in DynApi.cpp without placing
// static imports for those APIs in the final executable.

#include <windows.h>
#include <shellapi.h>

extern "C" {
DWORD __stdcall DynGetProcessVersion(DWORD ProcessId);
DWORD __stdcall DynSHGetFileInfoA(LPCSTR pszPath, DWORD dwFileAttributes,
	SHFILEINFOA* psfi, UINT cbFileInfo, UINT uFlags);
BOOL __stdcall DynShellExecuteExA(LPSHELLEXECUTEINFOA lpExecInfo);
}

extern "C" {
void* g_dynapi_imp_GetProcessVersion = (void*)&DynGetProcessVersion;
void* g_dynapi_imp_SHGetFileInfoA = (void*)&DynSHGetFileInfoA;
void* g_dynapi_imp_ShellExecuteExA = (void*)&DynShellExecuteExA;
}
