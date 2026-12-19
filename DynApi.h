// DynApi.h : declarations for dynamically loaded API wrappers
//

#ifndef __DYN_API_H__
#define __DYN_API_H__

// Wrappers used by the import pointer shims in support\DynImp.obj.
// They resolve the real APIs at run time and provide fallbacks when
// a required export is not present in the installed system DLLs.
extern "C" DWORD WINAPI DynGetProcessVersion(DWORD ProcessId);
extern "C" DWORD WINAPI DynSHGetFileInfoA(LPCSTR pszPath, DWORD dwFileAttributes,
	SHFILEINFOA* psfi, UINT cbFileInfo, UINT uFlags);
extern "C" BOOL WINAPI DynShellExecuteExA(LPSHELLEXECUTEINFOA lpExecInfo);

#endif //__DYN_API_H__
