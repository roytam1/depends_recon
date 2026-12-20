// DocDepends.cpp : implementation of the CDocDepends class
//

#include "stdafx.h"
#include "depends_recon.h"
#include "DocDepends.h"
#include "TreeViewModules.h"
#include "ListViewModules.h"
#include "ListViewFunction.h"
#include "DlgViewer.h"
#include "MainFrm.h"
#include "DynApi.h"

#include <stdarg.h>
#include <shellapi.h>
#include <winver.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDocDepends

IMPLEMENT_DYNCREATE(CDocDepends, CDocument)

BEGIN_MESSAGE_MAP(CDocDepends, CDocument)
	//{{AFX_MSG_MAP(CDocDepends)
	ON_UPDATE_COMMAND_UI(ID_VIEW_FULLPATH, OnUpdateViewFullPath)
	ON_COMMAND(ID_VIEW_FULLPATH, OnViewFullPath)
	ON_COMMAND(ID_VIEW_EXPAND_ALL, OnExpandAll)
	ON_COMMAND(ID_VIEW_REFRESH, OnRefresh)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDocDepends construction/destruction

CDocDepends::CDocDepends()
{
	m_hFile = NULL;
	m_lpBase = NULL;
	m_pFileHeader = NULL;
	m_pOptionalHeader = NULL;
	m_pSectionHeaders = NULL;
	m_bPE64 = FALSE;
	m_bMemoryError = FALSE;
	m_bCircular = FALSE;
	m_bMachineMismatch = FALSE;
	m_machine = -1;
	m_pRootModule = NULL;
	m_pTreeView = NULL;
	m_pModulesView = NULL;
	m_pImportsView = NULL;
	m_pExportsView = NULL;
	m_bViewFullPath = FALSE;
	m_pCurrentModule = NULL;
	m_nMaxOrdinalDigits = 0;
	m_nMaxHintDigits = 0;
	m_nImportCount = 0;
	m_nExportCount = 0;
	m_anColumnWidth[0] = 0;
	m_anColumnWidth[1] = 0;
	m_anColumnWidth[2] = 0;
	m_anColumnWidth[3] = 0;
	theApp.m_pDocDepends = this;
}

CDocDepends::~CDocDepends()
{
	if (theApp.m_pDocDepends == this)
		theApp.m_pDocDepends = NULL;
}

void CDocDepends::DeleteContents()
{
	if (m_pRootModule)
	{
		FreeModuleList(m_pRootModule);
		m_pRootModule = NULL;
	}
	m_bPE64 = FALSE;
	m_bMemoryError = FALSE;
	m_bCircular = FALSE;
	m_bMachineMismatch = FALSE;
	m_machine = -1;
}

BOOL CDocDepends::OnOpenDocument(LPCTSTR lpszPathName)
{
	CString strFileName(lpszPathName);
	int nPos = strFileName.ReverseFind('\\');
	CString strPath = strFileName.Left(nPos + 1);
	SetCurrentDirectory(strPath);

	m_pRootModule = CreateModule(lpszPathName, 0);
	if (m_pRootModule)
		ProcessModule(m_pRootModule);
	else
		m_bMemoryError = TRUE;
	if (!m_bMemoryError && m_pRootModule)
		PrepareTreeDisplayNames();

	if (m_bMemoryError)
	{
		CString strName;
		if (m_pRootModule)
			strName = m_pRootModule->pData->szPath;
		else
			strName = lpszPathName;
		DeleteContents();
		CString strMsg = "Not enough memory to process \"";
		strMsg += strName;
		strMsg += "\"!";
		if (g_pMainFrame)
			g_pMainFrame->MessageBox(strMsg, "Dependency Walker Error", MB_ICONHAND);
		return FALSE;
	}
	if (m_bCircular)
	{
		CString strMsg = "\"";
		strMsg += m_pRootModule->pData->szPath;
		strMsg += "\" will fail to load due to circular dependencies.";
		if (g_pMainFrame)
			g_pMainFrame->MessageBox(strMsg, "Dependency Walker Module Error", MB_ICONHAND);
	}
	if (m_bMachineMismatch)
	{
		CString strMsg = "\"";
		strMsg += m_pRootModule->pData->szPath;
		strMsg += "\" will fail to load due to a mismatched machine type with one or more of the dependent modules.";
		if (g_pMainFrame)
			g_pMainFrame->MessageBox(strMsg, "Dependency Walker Module Error", MB_ICONHAND);
	}
	return TRUE;
}

void CDocDepends::OnUpdateViewFullPath(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_bViewFullPath);
}

void CDocDepends::OnViewFullPath()
{
	m_bViewFullPath = !m_bViewFullPath;
	if (m_pTreeView)
		m_pTreeView->RefreshItems();
	if (m_pModulesView)
		m_pModulesView->OnViewFullPathChanged();
}

void CDocDepends::OnExpandAll()
{
	if (m_pTreeView)
		m_pTreeView->ExpandAll();
}

void CDocDepends::OnRefresh()
{
	BeginWaitCursor();
	if (m_pTreeView)
		m_pTreeView->DeleteTreeItems();
	if (m_pModulesView)
		m_pModulesView->GetListCtrl().DeleteAllItems();
	if (m_pImportsView)
		m_pImportsView->GetListCtrl().DeleteAllItems();
	if (m_pExportsView)
		m_pExportsView->GetListCtrl().DeleteAllItems();
	if (m_pImportsView)
	{
		m_pImportsView->SetModule(NULL);
		m_pImportsView->SetColumnWidths();
	}
	CString strPath;
	if (m_pRootModule)
		strPath = m_pRootModule->pData->szPath;
	DeleteContents();
	OnOpenDocument(strPath);
	if (m_pTreeView)
		m_pTreeView->PopulateTree();
	if (m_pModulesView)
		m_pModulesView->PopulateModules();
	if (m_pTreeView)
		m_pTreeView->SetFocus();
	EndWaitCursor();
}

/////////////////////////////////////////////////////////////////////////////
// CDocDepends diagnostics

#ifdef _DEBUG
void CDocDepends::AssertValid() const
{
	CDocument::AssertValid();
}

void CDocDepends::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// Helper routines

static IMAGE_SECTION_HEADER* FindSectionStatic(CDocDepends* pDoc, DWORD dwRVA)
{
	int nCount = pDoc->m_pFileHeader->NumberOfSections;
	for (int i = 0; i < nCount; ++i)
	{
		IMAGE_SECTION_HEADER* pSec = &pDoc->m_pSectionHeaders[i];
		if (dwRVA >= pSec->VirtualAddress &&
			dwRVA < pSec->VirtualAddress + pSec->SizeOfRawData)
			return pSec;
	}
	return NULL;
}

IMAGE_SECTION_HEADER* CDocDepends::FindSection(DWORD dwRVA)
{
	return FindSectionStatic(this, dwRVA);
}

IMAGE_DATA_DIRECTORY* CDocDepends::GetDataDirectory(int nIndex)
{
	if (m_bPE64)
		return &((IMAGE_OPTIONAL_HEADER64*)m_pOptionalHeader)->DataDirectory[nIndex];
	return &m_pOptionalHeader->DataDirectory[nIndex];
}

static LPCSTR GetModuleBaseName(LPCSTR lpszPath)
{
	if (!lpszPath)
		return "";
	LPCSTR pSlash = strrchr(lpszPath, '\\');
	LPCSTR pSlash2 = strrchr(lpszPath, '/');
	if (pSlash2 && (!pSlash || pSlash2 > pSlash))
		pSlash = pSlash2;
	return pSlash ? pSlash + 1 : lpszPath;
}

static BOOL IsWow64System()
{
	static int s_bWow64 = -1;
	if (s_bWow64 == -1)
	{
		BOOL bWow64 = FALSE;
		if (DynIsWow64Process(GetCurrentProcess(), &bWow64))
		{
			s_bWow64 = bWow64 ? 1 : 0;
		}
		else
		{
			char szWow64Dir[MAX_PATH];
			s_bWow64 = DynGetSystemWow64DirectoryA(szWow64Dir,
				sizeof(szWow64Dir)) ? 1 : 0;
		}
	}
	return s_bWow64 == 1;
}

class CWowlFsRedirection
{
public:
	CWowlFsRedirection(BOOL bDisable);
	~CWowlFsRedirection();
private:
	BOOL m_bDisabled;
	PVOID m_pOldValue;
};

CWowlFsRedirection::CWowlFsRedirection(BOOL bDisable)
{
	m_bDisabled = FALSE;
	m_pOldValue = NULL;
	if (bDisable && IsWow64System())
	{
		if (DynWow64DisableWow64FsRedirection(&m_pOldValue))
			m_bDisabled = TRUE;
	}
}

CWowlFsRedirection::~CWowlFsRedirection()
{
	if (m_bDisabled)
		DynWow64RevertWow64FsRedirection(m_pOldValue);
}

static BOOL BeginWow64Redirection(BOOL bDisable, PVOID* pOldValue)
{
	*pOldValue = NULL;
	if (!bDisable || !IsWow64System())
		return FALSE;
	if (!DynWow64DisableWow64FsRedirection(pOldValue))
	{
		*pOldValue = NULL;
		return FALSE;
	}
	return TRUE;
}

static void EndWow64Redirection(BOOL bDisabled, PVOID OldValue)
{
	if (bDisabled)
		DynWow64RevertWow64FsRedirection(OldValue);
}

static char* CreateModuleDisplayName(LPCSTR lpszName,
	LPCSTR lpszOriginalName)
{
	if (!lpszName)
		lpszName = "";
	if (!lpszOriginalName || !lpszOriginalName[0])
	{
		char* psz = new char[strlen(lpszName) + 1];
		if (psz)
			strcpy(psz, lpszName);
		return psz;
	}
	char* psz = new char[strlen(lpszName) + strlen(lpszOriginalName) + 4];
	if (psz)
	{
		strcpy(psz, lpszName);
		strcat(psz, " (");
		char* pszAlias = psz + strlen(psz);
		strcpy(pszAlias, lpszOriginalName);
		strupr(pszAlias);
		strcat(pszAlias, ")");
	}
	return psz;
}

Module* CDocDepends::CreateModule(LPCSTR lpszFileName, int nDepth)
{
	CHAR szBuffer[0x4000];
	CHAR* pszFilePart = NULL;
	szBuffer[0] = 0;

	BOOL bDisableRedirection = (nDepth == 0) || (m_bPE64 != FALSE);
	{
		CWowlFsRedirection redir(bDisableRedirection);
		SearchPathA(NULL, lpszFileName, NULL, sizeof(szBuffer), szBuffer, &pszFilePart);
		if (!szBuffer[0])
		{
			strcpy(szBuffer, lpszFileName);
			char* p = strrchr(szBuffer, '\\');
			if (!p || !p[1])
				pszFilePart = szBuffer;
			else
				pszFilePart = p + 1;
		}
		if (bDisableRedirection && nDepth != 0 && szBuffer[0])
		{
			CHAR szLower[0x4000];
			strcpy(szLower, szBuffer);
			strlwr(szLower);
			if (strstr(szLower, "\\syswow64\\") ||
				strstr(szLower, "\\winsxs\\x86_"))
			{
				char szSystemDir[MAX_PATH];
				if (GetSystemDirectoryA(szSystemDir, sizeof(szSystemDir)))
				{
					char szCandidate[0x4000];
					sprintf(szCandidate, "%s\\%s", szSystemDir,
						GetModuleBaseName(lpszFileName));
					if (GetFileAttributesA(szCandidate) != 0xFFFFFFFF)
					{
						strcpy(szBuffer, szCandidate);
						char* p = strrchr(szBuffer, '\\');
						pszFilePart = p ? p + 1 : szBuffer;
					}
				}
			}
		}
	}
	if (pszFilePart < szBuffer)
		pszFilePart = szBuffer;

	LPCSTR lpszRequestedName = GetModuleBaseName(lpszFileName);
	LPCSTR lpszResolvedName = GetModuleBaseName(szBuffer);
	LPCSTR lpszOriginalName = NULL;
	if (lpszRequestedName[0] &&
		stricmp(lpszRequestedName, lpszResolvedName) != 0)
		lpszOriginalName = lpszRequestedName;

	Module* pModule = (Module*)new char[sizeof(Module)];
	if (!pModule)
		return NULL;
	memset(pModule, 0, sizeof(Module));
	pModule->depth = nDepth;
	pModule->bPE64 = bDisableRedirection;
	pModule->pResolved = FindModule(m_pRootModule, szBuffer);
	if (!pModule->pResolved)
	{
		ModuleData* pData = (ModuleData*)new char[sizeof(ModuleData) + strlen(szBuffer)];
		pModule->pData = pData;
		if (!pData)
		{
			delete pModule;
			return NULL;
		}
		memset(pData, 0, 0x54);
		strcpy(pData->szPath, szBuffer);
		pData->pszFileName = pData->szPath + (pszFilePart - szBuffer);
		strlwr(pData->szPath);
		strupr(pData->pszFileName);
	}
	else
	{
		pModule->pData = pModule->pResolved->pData;
	}
	pModule->pszDisplayFileName = CreateModuleDisplayName(
		pModule->pData->pszFileName, lpszOriginalName);
	pModule->pszDisplayFilePath = CreateModuleDisplayName(
		pModule->pData->szPath, lpszOriginalName);
	return pModule;
}

static char* BuildTreeDisplayName(LPCSTR lpszBase, LPCSTR lpszArchitecture,
	BOOL bDelayLoad)
{
	if (!lpszBase)
		lpszBase = "";
	CString str(lpszBase);
	if (lpszArchitecture && lpszArchitecture[0])
	{
		str += " (";
		str += lpszArchitecture;
		str += ")";
	}
	if (bDelayLoad)
		str += " (DELAY LOAD)";
	char* psz = new char[str.GetLength() + 1];
	if (psz)
		strcpy(psz, (LPCSTR)str);
	return psz;
}

void CDocDepends::PrepareModuleTreeNames(Module* pModule, DWORD dwRootMachine)
{
	if (!pModule)
		return;
	LPCSTR lpszArch = NULL;
	if (pModule == m_pRootModule ||
		(pModule->pData->machine != 0 &&
		 pModule->pData->machine != dwRootMachine))
	{
		lpszArch = CListViewModules::FormatMachineName(pModule->pData->machine);
	}
	if (lpszArch || pModule->bDelayLoad)
	{
		char* pszName = BuildTreeDisplayName(
			GetModuleDisplayFileName(pModule), lpszArch, pModule->bDelayLoad);
		char* pszPath = BuildTreeDisplayName(
			GetModuleDisplayFilePath(pModule), lpszArch, pModule->bDelayLoad);
		if (pszName)
		{
			if (pModule->pszDisplayFileName)
				delete[] pModule->pszDisplayFileName;
			pModule->pszDisplayFileName = pszName;
		}
		if (pszPath)
		{
			if (pModule->pszDisplayFilePath)
				delete[] pModule->pszDisplayFilePath;
			pModule->pszDisplayFilePath = pszPath;
		}
	}
	for (Module* p = pModule->pDependents; p; p = p->pNext)
		PrepareModuleTreeNames(p, dwRootMachine);
}

void CDocDepends::PrepareTreeDisplayNames()
{
	if (m_pRootModule)
		PrepareModuleTreeNames(m_pRootModule, m_pRootModule->pData->machine);
}

Function* CDocDepends::CreateFunction(int ordinal, int hint, LPCSTR lpszName,
	DWORD address, LPCSTR lpszForwarder)
{
	Function* pFunc = (Function*)new char[strlen(lpszName) + 24];
	if (!pFunc)
		return NULL;
	memset(pFunc, 0, 0x18);
	strcpy(pFunc->szName, lpszName);
	pFunc->ordinal = ordinal;
	pFunc->hint = hint;
	pFunc->address = address;
	pFunc->u.pszForwarder = NULL;
	if (lpszForwarder)
	{
		char* p = new char[strlen(lpszForwarder) + 1];
		pFunc->u.pszForwarder = p;
		if (!p)
		{
			delete pFunc;
			return NULL;
		}
		strcpy(p, lpszForwarder);
	}
	return pFunc;
}

void CDocDepends::FreeModuleList(Module* pModule)
{
	if (!pModule)
		return;
	Module* pChild = pModule->pDependents;
	while (pChild)
	{
		Module* pNext = pChild->pNext;
		FreeModuleList(pChild);
		pChild = pNext;
	}
	Function* pImp = pModule->pImports;
	while (pImp)
	{
		Function* pNext = pImp->pNext;
		delete pImp;
		pImp = pNext;
	}
	if (!pModule->pResolved)
	{
		ModuleData* pData = pModule->pData;
		if (pData)
		{
			Function* pExp = pData->pExports;
			while (pExp)
			{
				Function* pNext = pExp->pNext;
				if (pExp->u.pszForwarder)
					delete pExp->u.pszForwarder;
				delete pExp;
				pExp = pNext;
			}
			if (pData->pszError)
				delete pData->pszError;
			delete pData;
		}
	}
	if (pModule->pszDisplayFileName)
		delete[] pModule->pszDisplayFileName;
	if (pModule->pszDisplayFilePath)
		delete[] pModule->pszDisplayFilePath;
	delete pModule;
}

Module* CDocDepends::FindModule(Module* pModule, LPCSTR lpszPath)
{
	if (!pModule)
		return NULL;
	if (!stricmp(pModule->pData->szPath, lpszPath))
	{
		if (pModule->pResolved)
			return pModule->pResolved;
		return pModule;
	}
	for (Module* pChild = pModule->pDependents; pChild; pChild = pChild->pNext)
	{
		Module* pFound = FindModule(pChild, lpszPath);
		if (pFound)
			return pFound;
	}
	return NULL;
}

void CDocDepends::SetModuleError(Module* pModule, LPCSTR lpszFormat, ...)
{
	char szBuffer[1024];
	va_list va;
	va_start(va, lpszFormat);
	_vsnprintf(szBuffer, sizeof(szBuffer), lpszFormat, va);
	va_end(va);
	szBuffer[sizeof(szBuffer)-1] = 0;
	char* psz = new char[strlen(szBuffer) + 1];
	pModule->pData->pszError = psz;
	if (psz)
		strcpy(psz, szBuffer);
}

BOOL CDocDepends::ParseHeaders(Module* pModule)
{
	BYTE* pBase = (BYTE*)m_lpBase;
	if (*(WORD*)pBase != IMAGE_DOS_SIGNATURE)
	{
		SetModuleError(pModule, "No DOS signature found. This file is not a valid Win32 module.");
		return FALSE;
	}
	DWORD dwOffset = *(DWORD*)(pBase + 0x3C);
	if (*(DWORD*)(pBase + dwOffset) != IMAGE_NT_SIGNATURE)
	{
		SetModuleError(pModule, "No PE signature found. This file is not a valid Win32 module.");
		return FALSE;
	}
	m_pFileHeader = (IMAGE_FILE_HEADER*)(pBase + dwOffset + 4);
	m_pOptionalHeader = (IMAGE_OPTIONAL_HEADER*)(pBase + dwOffset + 24);
	m_pSectionHeaders = (IMAGE_SECTION_HEADER*)(pBase + dwOffset + 24 +
		*(WORD*)(pBase + dwOffset + 20));
	return TRUE;
}

DWORD CDocDepends::ConvertTime(FILETIME* lpFileTime)
{
	SYSTEMTIME st;
	FILETIME ftLocal;
	FileTimeToLocalFileTime(lpFileTime, &ftLocal);
	FileTimeToSystemTime(&ftLocal, &st);
	return (st.wMinute & 0x3F) |
		((st.wHour & 0x1F |
		32 * (st.wDay & 0x1F |
		32 * (st.wMonth & 0xF | 16 * st.wYear))) << 6);
}

BOOL CDocDepends::ReadFileInfo(Module* pModule)
{
	BY_HANDLE_FILE_INFORMATION info;
	if (GetFileInformationByHandle(m_hFile, &info))
	{
		pModule->pData->timeDateStamp = ConvertTime(&info.ftLastWriteTime);
		pModule->pData->fileSize = info.nFileSizeLow;
		pModule->pData->attributes = info.dwFileAttributes;
		return TRUE;
	}
	DWORD dwError = GetLastError();
	SetModuleError(pModule, "GetFileInformationByHandle() failed (%u).", dwError);
	return FALSE;
}

BOOL CDocDepends::ReadOptionalHeader(Module* pModule)
{
	ModuleData* pData = pModule->pData;
	pData->machine = m_pFileHeader->Machine;
	if (m_machine == -1)
		m_machine = pData->machine;
	else if (m_machine != (int)pData->machine)
		m_bMachineMismatch = TRUE;
	m_bPE64 = (m_pOptionalHeader->Magic == 0x20B);
	if (m_bPE64)
	{
		IMAGE_OPTIONAL_HEADER64* pOpt = (IMAGE_OPTIONAL_HEADER64*)m_pOptionalHeader;
		pData->subsystem = pOpt->Subsystem;
		pData->imageBase = (DWORD)pOpt->ImageBase;
		pModule->imageBaseHigh = (DWORD)(pOpt->ImageBase >> 32);
		pData->imageVersion = ((DWORD)pOpt->MajorImageVersion << 16) |
			pOpt->MinorImageVersion;
		pData->linkerVersion = ((DWORD)pOpt->MajorLinkerVersion << 16) |
			pOpt->MinorLinkerVersion;
		pData->osVersion = ((DWORD)pOpt->MajorOperatingSystemVersion << 16) |
			pOpt->MinorOperatingSystemVersion;
		pData->subsystemVersion = ((DWORD)pOpt->MajorSubsystemVersion << 16) |
			pOpt->MinorSubsystemVersion;
	}
	else
	{
		pData->subsystem = m_pOptionalHeader->Subsystem;
		pData->imageBase = m_pOptionalHeader->ImageBase;
		pModule->imageBaseHigh = 0;
		pData->imageVersion = ((DWORD)m_pOptionalHeader->MajorImageVersion << 16) |
			m_pOptionalHeader->MinorImageVersion;
		pData->linkerVersion = ((DWORD)m_pOptionalHeader->MajorLinkerVersion << 16) |
			m_pOptionalHeader->MinorLinkerVersion;
		pData->osVersion = ((DWORD)m_pOptionalHeader->MajorOperatingSystemVersion << 16) |
			m_pOptionalHeader->MinorOperatingSystemVersion;
		pData->subsystemVersion = ((DWORD)m_pOptionalHeader->MajorSubsystemVersion << 16) |
			m_pOptionalHeader->MinorSubsystemVersion;
	}
	return TRUE;
}

BOOL CDocDepends::ReadVersionInfo(Module* pModule)
{
	ModuleData* pData = pModule->pData;
	DWORD dwHandle;
	DWORD dwSize = GetFileVersionInfoSizeA(pData->szPath, &dwHandle);
	if (dwSize)
	{
		void* pVersion = new char[dwSize];
		if (pVersion)
		{
			if (GetFileVersionInfoA(pData->szPath, 0, dwSize, pVersion))
			{
				VS_FIXEDFILEINFO* pInfo = NULL;
				UINT uLen = 0;
				if (VerQueryValueA(pVersion, "\\", (LPVOID*)&pInfo, &uLen))
				{
					if (pInfo && uLen)
					{
						pData->fileVersionMS = pInfo->dwFileVersionMS;
						pData->fileVersionLS = pInfo->dwFileVersionLS;
						pData->productVersionMS = pInfo->dwProductVersionMS;
						pData->productVersionLS = pInfo->dwProductVersionLS;
					}
				}
			}
			delete (char*)pVersion;
		}
	}
	return TRUE;
}

BOOL CDocDepends::ParseImportThunks(Module* pChild, BYTE* pBase,
	DWORD dwThunkRVA, DWORD dwAddressRVA)
{
	if (!dwThunkRVA)
		return TRUE;
	BYTE* pThunk = pBase + dwThunkRVA;
	BYTE* pIAT = dwAddressRVA ? pBase + dwAddressRVA : NULL;
	Function* pLastFunc = NULL;
	for (;;)
	{
		int ordinal = -1;
		int hint = -1;
		LPCSTR lpszName = "";
		DWORD dwAddress = (DWORD)-1;
		if (m_bPE64)
		{
			unsigned __int64 dwThunk = *(unsigned __int64*)pThunk;
			if (!dwThunk)
				break;
			if ((DWORD)(dwThunk >> 32) & 0x80000000)
			{
				ordinal = (WORD)dwThunk;
			}
			else
			{
				DWORD dwRVA = (DWORD)dwThunk;
				hint = *(WORD*)(pBase + dwRVA);
				lpszName = (LPCSTR)(pBase + dwRVA + 2);
			}
			if (pIAT)
				dwAddress = (DWORD)(*(unsigned __int64*)pIAT);
		}
		else
		{
			DWORD dwThunk = *(DWORD*)pThunk;
			if (!dwThunk)
				break;
			if (dwThunk & 0x80000000)
			{
				ordinal = (WORD)dwThunk;
			}
			else
			{
				hint = *(WORD*)(pBase + dwThunk);
				lpszName = (LPCSTR)(pBase + dwThunk + 2);
			}
			if (pIAT)
				dwAddress = *(DWORD*)pIAT;
		}
		Function* pFunc = CreateFunction(ordinal, hint, lpszName,
			dwAddress, NULL);
		if (!pFunc)
		{
			m_bMemoryError = TRUE;
			return FALSE;
		}
		if (pLastFunc)
			pLastFunc->pNext = pFunc;
		else
			pChild->pImports = pFunc;
		pLastFunc = pFunc;
		pThunk += m_bPE64 ? 8 : 4;
		if (pIAT)
			pIAT += m_bPE64 ? 8 : 4;
	}
	return TRUE;
}

BOOL CDocDepends::ParseImports(Module* pModule)
{
	IMAGE_DATA_DIRECTORY* pImportDir = GetDataDirectory(
		IMAGE_DIRECTORY_ENTRY_IMPORT);
	if (!pImportDir->Size)
		return TRUE;
	DWORD dwDirRVA = pImportDir->VirtualAddress;
	IMAGE_SECTION_HEADER* pSec = FindSection(dwDirRVA);
	if (!pSec)
	{
		SetModuleError(pModule, "Could not find the section that owns the Import Directory.");
		return FALSE;
	}
	BYTE* pBase = (BYTE*)m_lpBase + pSec->PointerToRawData - pSec->VirtualAddress;
	IMAGE_IMPORT_DESCRIPTOR* pDesc = (IMAGE_IMPORT_DESCRIPTOR*)(pBase + dwDirRVA);
	Module* pLastChild = NULL;
	while (pDesc->OriginalFirstThunk || pDesc->FirstThunk)
	{
		Module* pChild = CreateModule((LPCSTR)(pBase + pDesc->Name),
			pModule->depth + 1);
		if (!pChild)
		{
			m_bMemoryError = TRUE;
			return FALSE;
		}
		if (pLastChild)
			pLastChild->pNext = pChild;
		else
			pModule->pDependents = pChild;
		pLastChild = pChild;

		DWORD dwThunkRVA;
		DWORD dwAddressRVA = 0;
		if (pDesc->OriginalFirstThunk)
		{
			dwThunkRVA = pDesc->OriginalFirstThunk;
			if (pDesc->TimeDateStamp)
				dwAddressRVA = pDesc->FirstThunk;
		}
		else
		{
			dwThunkRVA = pDesc->FirstThunk;
		}
		if (!ParseImportThunks(pChild, pBase, dwThunkRVA, dwAddressRVA))
			return FALSE;
		++pDesc;
	}
	return TRUE;
}

static DWORD GetDelayImportFieldRVA(DWORD dwValue, BOOL bRVA, DWORD dwImageBase)
{
	if (!dwValue)
		return 0;
	return bRVA ? dwValue : (dwValue - dwImageBase);
}

BOOL CDocDepends::ParseDelayImports(Module* pModule)
{
	IMAGE_DATA_DIRECTORY* pDelayDir = GetDataDirectory(
		IMAGE_DIRECTORY_ENTRY_DELAY_IMPORT);
	if (!pDelayDir->Size)
		return TRUE;
	DWORD dwDirRVA = pDelayDir->VirtualAddress;
	IMAGE_SECTION_HEADER* pSec = FindSection(dwDirRVA);
	if (!pSec)
	{
		SetModuleError(pModule, "Could not find the section that owns the Delay Import Directory.");
		return FALSE;
	}
	BYTE* pBase = (BYTE*)m_lpBase + pSec->PointerToRawData - pSec->VirtualAddress;
	IMAGE_DELAY_IMPORT_DESCRIPTOR* pDesc =
		(IMAGE_DELAY_IMPORT_DESCRIPTOR*)(pBase + dwDirRVA);
	DWORD dwImageBase = m_bPE64 ?
		(DWORD)((IMAGE_OPTIONAL_HEADER64*)m_pOptionalHeader)->ImageBase :
		m_pOptionalHeader->ImageBase;
	while (pDesc->grAttrs || pDesc->rvaDLLName || pDesc->rvaHmod ||
		pDesc->rvaIAT || pDesc->rvaINT || pDesc->rvaBoundIAT ||
		pDesc->rvaUnloadIAT || pDesc->dwTimeStamp)
	{
		BOOL bRVA = (pDesc->grAttrs & 0x1) != 0;
		DWORD rvaDLLName = GetDelayImportFieldRVA(pDesc->rvaDLLName,
			bRVA, dwImageBase);
		DWORD rvaINT = GetDelayImportFieldRVA(pDesc->rvaINT, bRVA, dwImageBase);
		DWORD rvaIAT = GetDelayImportFieldRVA(pDesc->rvaIAT, bRVA, dwImageBase);
		DWORD rvaBoundIAT = GetDelayImportFieldRVA(pDesc->rvaBoundIAT,
			bRVA, dwImageBase);
		if (rvaDLLName)
		{
			Module* pChild = CreateModule((LPCSTR)(pBase + rvaDLLName),
				pModule->depth + 1);
			if (!pChild)
			{
				m_bMemoryError = TRUE;
				return FALSE;
			}
			pChild->bDelayLoad = TRUE;
			if (pModule->pDependents)
			{
				Module* p = pModule->pDependents;
				while (p->pNext)
					p = p->pNext;
				p->pNext = pChild;
			}
			else
			{
				pModule->pDependents = pChild;
			}
			DWORD dwThunkRVA = rvaINT ? rvaINT : rvaIAT;
			DWORD dwAddressRVA = (pDesc->dwTimeStamp && rvaBoundIAT) ?
				rvaBoundIAT : 0;
			if (!ParseImportThunks(pChild, pBase, dwThunkRVA, dwAddressRVA))
				return FALSE;
		}
		++pDesc;
	}
	return TRUE;
}

BOOL CDocDepends::ParseExports(Module* pModule)
{
	IMAGE_DATA_DIRECTORY* pExportDir = GetDataDirectory(
		IMAGE_DIRECTORY_ENTRY_EXPORT);
	if (!pExportDir->Size)
		return TRUE;
	DWORD dwDirRVA = pExportDir->VirtualAddress;
	IMAGE_SECTION_HEADER* pSec = FindSection(dwDirRVA);
	if (!pSec)
	{
		SetModuleError(pModule, "Could not find the section that owns the Export Directory.");
		return FALSE;
	}
	BYTE* pBase = (BYTE*)m_lpBase + pSec->PointerToRawData - pSec->VirtualAddress;
	IMAGE_EXPORT_DIRECTORY* pExp = (IMAGE_EXPORT_DIRECTORY*)(pBase + dwDirRVA);
	DWORD* pFunctions = (DWORD*)(pBase + pExp->AddressOfFunctions);
	DWORD* pNames = (DWORD*)(pBase + pExp->AddressOfNames);
	WORD* pOrdinals = (WORD*)(pBase + pExp->AddressOfNameOrdinals);
	Function* pLast = NULL;

	DWORD i;
	for (i = 0; i < pExp->NumberOfNames; ++i)
	{
		LPCSTR lpszName = (LPCSTR)(pBase + pNames[i]);
		DWORD dwFuncRVA = pFunctions[pOrdinals[i]];
		LPCSTR lpszForwarder = NULL;
		if (lpszName + strlen(lpszName) + 1 == (LPCSTR)(pBase + dwFuncRVA))
			lpszForwarder = (LPCSTR)(pBase + dwFuncRVA);
		Function* pFunc = CreateFunction(pExp->Base + pOrdinals[i], i,
			lpszName, dwFuncRVA, lpszForwarder);
		if (!pFunc)
		{
			m_bMemoryError = TRUE;
			return FALSE;
		}
		if (pLast)
			pLast->pNext = pFunc;
		else
			pModule->pData->pExports = pFunc;
		pLast = pFunc;
	}
	for (i = pExp->Base; i < pExp->Base + pExp->NumberOfFunctions; ++i)
	{
		BOOL bFound = FALSE;
		for (Function* p = pModule->pData->pExports; p; p = p->pNext)
		{
			if (p->ordinal == (int)i)
			{
				bFound = TRUE;
				break;
			}
		}
		if (bFound)
			continue;
		Function* pFunc = CreateFunction(i, -1, "", pFunctions[i - pExp->Base], NULL);
		if (!pFunc)
		{
			m_bMemoryError = TRUE;
			return FALSE;
		}
		if (pLast)
			pLast->pNext = pFunc;
		else
			pModule->pData->pExports = pFunc;
		pLast = pFunc;
	}
	return TRUE;
}

BOOL CDocDepends::ResolveImports(Module* pModule)
{
	Module* pNewModules = NULL;
	Function* pImp = pModule->pImports;
	for (; pImp; pImp = pImp->pNext)
	{
		pImp->u.pResolvedExport = NULL;
		Function* pExp = pModule->pData->pExports;
		if (pExp)
		{
			if (pImp->szName[0])
			{
				for (; pExp; pExp = pExp->pNext)
				{
					if (!strcmp(pImp->szName, pExp->szName))
					{
						pImp->u.pResolvedExport = pExp;
						break;
					}
				}
			}
			else
			{
				for (; pExp; pExp = pExp->pNext)
				{
					if (pImp->ordinal == pExp->ordinal)
					{
						pImp->u.pResolvedExport = pExp;
						break;
					}
				}
			}
		}
		if (!pImp->u.pResolvedExport)
		{
			pModule->bImportError = TRUE;
			continue;
		}
		LPCSTR lpszFwd = pImp->u.pResolvedExport->u.pszForwarder;
		if (!lpszFwd)
			continue;
		CHAR szDll[1024];
		char* pDot = strchr(lpszFwd, '.');
		if (pDot)
		{
			int nLen = (int)(pDot - lpszFwd);
			strncpy(szDll, lpszFwd, nLen);
			szDll[nLen] = 0;
			strcat(szDll, ".DLL");
			lpszFwd = pDot + 1;
		}
		else
		{
			strcpy(szDll, "Invalid");
		}

		Module* pTarget = NULL;
		Module* pTail = NULL;
		for (Module* m = pNewModules; m; m = m->pNext)
		{
			if (!stricmp(m->pData->pszFileName, szDll))
			{
				pTarget = m;
				break;
			}
			pTail = m;
		}
		if (!pTarget)
		{
			pTarget = CreateModule(szDll, pModule->depth + 1);
			if (!pTarget)
			{
				m_bMemoryError = TRUE;
				return FALSE;
			}
			pTarget->bForwarder = TRUE;
			if (pTail)
				pTail->pNext = pTarget;
			else
				pNewModules = pTarget;
		}
		Function* pFwd = CreateFunction(-1, -1, lpszFwd, (DWORD)-1, NULL);
		if (!pFwd)
		{
			m_bMemoryError = TRUE;
			return FALSE;
		}
		pFwd->pNext = pTarget->pImports;
		pTarget->pImports = pFwd;
	}
	if (pNewModules)
	{
		if (pModule->pDependents)
		{
			Module* p = pModule->pDependents;
			while (p->pNext)
				p = p->pNext;
			p->pNext = pNewModules;
		}
		else
		{
			pModule->pDependents = pNewModules;
		}
	}
	return TRUE;
}

BOOL CDocDepends::ReadDebugInfo(Module* pModule)
{
	ModuleData* pData = pModule->pData;
	IMAGE_DATA_DIRECTORY* pDebugDir = GetDataDirectory(
		IMAGE_DIRECTORY_ENTRY_DEBUG);
	DWORD dwSize = pDebugDir->Size;
	if (!dwSize)
	{
		pData->debugInfo = 0;
		return TRUE;
	}
	DWORD dwRVA = pDebugDir->VirtualAddress;
	IMAGE_SECTION_HEADER* pSec = FindSection(dwRVA);
	if (!pSec)
	{
		pData->debugInfo = -1;
		return TRUE;
	}
	int nLast = (int)(dwSize / 28) - 1;
	if (nLast < 0)
		return TRUE;
	BYTE* pBase = (BYTE*)m_lpBase + pSec->PointerToRawData - pSec->VirtualAddress;
	DWORD* pEntry = (DWORD*)(pBase + dwRVA + 12);
	while (*pEntry == 4)
	{
		--nLast;
		pEntry += 7;
		if (nLast < 0)
			return TRUE;
	}
	pData->debugInfo = 1;
	return TRUE;
}

BOOL CDocDepends::ProcessModule(Module* pModule)
{
	BOOL bResult = FALSE;
	if (pModule->pResolved)
	{
		bResult = ProcessModule(pModule->pResolved);
		pModule->imageBaseHigh = pModule->pResolved->imageBaseHigh;
		pModule->bPE64 = pModule->pResolved->bPE64;
		if (!bResult && m_bMemoryError)
			return FALSE;
	}
	else
	{
		ModuleData* pData = pModule->pData;
		if (pData->bProcessed)
			return TRUE;
		pData->bProcessed = 1;
		HANDLE hFile;
		HANDLE hMapping;
		PVOID pOldRedir = NULL;
		BOOL bRedirDisabled = BeginWow64Redirection(pModule->bPE64, &pOldRedir);
		hFile = CreateFileA(pData->szPath, GENERIC_READ, FILE_SHARE_READ,
			NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
		m_hFile = hFile;
		if (hFile == INVALID_HANDLE_VALUE)
		{
			DWORD dwError = GetLastError();
			EndWow64Redirection(bRedirDisabled, pOldRedir);
			if (dwError == ERROR_FILE_NOT_FOUND)
			{
				SetModuleError(pModule, "File not found in local directory or search path.");
				pData->bMissing = TRUE;
			}
			else if (dwError == ERROR_PATH_NOT_FOUND)
			{
				SetModuleError(pModule, "Invalid path or file name.");
				pData->bMissing = TRUE;
			}
			else
			{
				SetModuleError(pModule, "CreateFile() failed (%u).", dwError);
			}
			return FALSE;
		}
		hMapping = CreateFileMappingA(hFile, NULL, PAGE_READONLY, 0, 0, NULL);
		if (!hMapping)
		{
			DWORD dwError = GetLastError();
			EndWow64Redirection(bRedirDisabled, pOldRedir);
			SetModuleError(pModule, "CreateFileMapping() failed (%u).", dwError);
			CloseHandle(m_hFile);
			m_hFile = NULL;
			return FALSE;
		}
		m_lpBase = MapViewOfFile(hMapping, FILE_MAP_READ, 0, 0, 0);
		if (!m_lpBase)
		{
			DWORD dwError = GetLastError();
			EndWow64Redirection(bRedirDisabled, pOldRedir);
			SetModuleError(pModule, "MapViewOfFile() failed (%u).", dwError);
			CloseHandle(hMapping);
			CloseHandle(m_hFile);
			m_hFile = NULL;
			return FALSE;
		}

		bResult = TRUE;
		__try
		{
			if (!ParseHeaders(pModule) ||
				!ReadFileInfo(pModule) ||
				!ReadOptionalHeader(pModule))
				bResult = FALSE;
			if (bResult)
			{
				pModule->bPE64 = m_bPE64;
				if (!ReadVersionInfo(pModule))
					bResult = FALSE;
			}
		}
		__except(EXCEPTION_EXECUTE_HANDLER)
		{
			SetModuleError(pModule, "Module does not appear to be a valid Win32 module.");
			bResult = FALSE;
		}
		EndWow64Redirection(bRedirDisabled, pOldRedir);
		if (bResult)
		{
			__try
			{
				if (!ParseImports(pModule) ||
					!ParseDelayImports(pModule) ||
					!ParseExports(pModule) ||
					!ReadDebugInfo(pModule))
					bResult = FALSE;
			}
			__except(EXCEPTION_EXECUTE_HANDLER)
			{
				SetModuleError(pModule, "Module does not appear to be a valid Win32 module.");
				bResult = FALSE;
			}
		}
		UnmapViewOfFile(m_lpBase);
		CloseHandle(hMapping);
		CloseHandle(m_hFile);
		m_hFile = NULL;
		m_lpBase = NULL;
		m_pFileHeader = NULL;
		m_pOptionalHeader = NULL;
		m_pSectionHeaders = NULL;
	}

	if (!ResolveImports(pModule))
		return FALSE;
	if (pModule->depth >= 255)
	{
		if (pModule->pDependents)
		{
			FreeModuleList(pModule->pDependents);
			pModule->pDependents = NULL;
		}
		m_bCircular = TRUE;
		return FALSE;
	}
	for (Module* pChild = pModule->pDependents; pChild; pChild = pChild->pNext)
	{
		if (!ProcessModule(pChild) && m_bMemoryError)
			return FALSE;
	}
	return bResult;
}

void CDocDepends::ShowProperties(Module* pModule)
{
	SHELLEXECUTEINFOA info;
	memset(&info, 0, sizeof(info));
	info.cbSize = sizeof(info);
	info.fMask = SEE_MASK_INVOKEIDLIST;
	info.lpVerb = "properties";
	info.lpFile = pModule->pData->szPath;
	{
		CWowlFsRedirection redir(pModule->bPE64);
		ShellExecuteExA(&info);
	}
}

void CDocDepends::UpdateViews(Module* pModule)
{
	BeginWaitCursor();
	if (m_pImportsView)
		m_pImportsView->ShowWindow(SW_HIDE);
	if (m_pExportsView)
		m_pExportsView->ShowWindow(SW_HIDE);
	if (m_pImportsView)
	{
		m_pImportsView->SetModule(pModule);
		m_pImportsView->PopulateList();
	}
	if (m_pExportsView)
		m_pExportsView->PopulateList();
	if (m_pImportsView)
		m_pImportsView->SetColumnWidths();
	if (m_pImportsView)
		m_pImportsView->ShowWindow(SW_SHOW);
	if (m_pExportsView)
		m_pExportsView->ShowWindow(SW_SHOW);
	EndWaitCursor();
}
