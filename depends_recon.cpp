// depends_recon.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "depends_recon.h"

#include "MainFrm.h"
#include "ChildFrm.h"
#include "DocDepends.h"
#include "DlgViewer.h"
#include "DlgAbout.h"
#include "TreeViewModules.h"
#include <commdlg.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDependsApp

BEGIN_MESSAGE_MAP(CDependsApp, CWinApp)
	//{{AFX_MSG_MAP(CDependsApp)
	ON_COMMAND(ID_FILE_OPEN, OnFileOpen)
	ON_COMMAND(ID_VIEWER_CONFIGURE, OnConfigureExternalViewer)
	ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
	ON_COMMAND(ID_VIEW_SHELL_INTEGRATION, OnShellIntegration)
	ON_UPDATE_COMMAND_UI(ID_VIEW_SHELL_INTEGRATION, OnUpdateShellIntegration)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDependsApp construction

CDependsApp::CDependsApp()
{
	m_pDlgViewer = NULL;
	m_pDocDepends = NULL;
	m_bShellIntegration = FALSE;
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CDependsApp object

CDependsApp theApp;

static LONG SetRegValue(LPCSTR lpSubKey, LPCSTR lpData)
{
	return RegSetValueA(HKEY_CLASSES_ROOT, lpSubKey, REG_SZ, lpData, strlen(lpData));
}

BOOL CDependsApp::RegisterShellFileTypesEx()
{
	if (!m_bShellIntegration)
		return FALSE;
	static const char* apszExt[] = {
		"exe", "dll", "sys", "drv", "ocx", "cpl", "scr", "com"
	};
	CHAR szFileName[260];
	CHAR szShortPath[260];
	CHAR szData[1024];
	LPCSTR lpData = szShortPath;
	CHAR szKey[1024];
	int i;

	if (!GetModuleFileName(AfxGetInstanceHandle(), szFileName, sizeof(szFileName)))
		return FALSE;
	if (!GetShortPathName(szFileName, szShortPath, sizeof(szShortPath)))
		lpData = szFileName;
	strcat((char*)lpData, " /dde");

	for (i = 0; i < 8; ++i)
	{
		LONG cbData = sizeof(szData);
		sprintf(szKey, ".%s", apszExt[i]);
		if (RegQueryValueA(HKEY_CLASSES_ROOT, szKey, szData, &cbData))
		{
			sprintf(szData, "%sfile", apszExt[i]);
			SetRegValue(szKey, szData);
		}
		else
		{
			// Make sure the data is terminated even if the registry is odd
			szData[sizeof(szData)-1] = 0;
		}
		strcat(szData, "\\shell\\View Dependencies\\");
		char* pszTail = &szData[strlen(szData)];
		strcpy(pszTail, "command");
		SetRegValue(szData, lpData);
		strcpy(pszTail, "ddeexec");
		SetRegValue(szData, "[open(\"%1\")]");
	}
	SetRegValue("FileType\\{A324EA60-2156-11D0-826F-00A0C9044E61}\\0",
		"128,4,FFFFFFFF,50450000");
	SetRegValue("CLSID\\{A324EA60-2156-11D0-826F-00A0C9044E61}\\shell\\View Dependencies\\command",
		lpData);
	SetRegValue("CLSID\\{A324EA60-2156-11D0-826F-00A0C9044E61}\\shell\\View Dependencies\\ddeexec",
		"[open(\"%1\")]");
	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CDependsApp initialization

BOOL CDependsApp::InitInstance()
{
	Enable3dControls();
	SetRegistryKey("Microsoft");
	LoadStdProfileSettings(8);

	m_imlModules.Create(IDB_MODULES, 16, 0, RGB(255, 0, 255));
	m_imlFunctions.Create(IDB_FUNCTIONS, 11, 0, RGB(255, 0, 255));
	m_imlStates.Create(IDB_STATES, 10, 0, RGB(255, 0, 255));

	CMultiDocTemplate* pDocTemplate;
	pDocTemplate = new CMultiDocTemplate(
		IDR_DEPENDTYPE,
		RUNTIME_CLASS(CDocDepends),
		RUNTIME_CLASS(CChildFrame),
		RUNTIME_CLASS(CTreeViewModules));
	AddDocTemplate(pDocTemplate);

	CMainFrame* pMainFrame = new CMainFrame;
	if (!pMainFrame->LoadFrame(IDR_MAINFRAME))
		return FALSE;
	m_pMainWnd = pMainFrame;

	m_pMainWnd->DragAcceptFiles();
	EnableShellOpen();

	CCommandLineInfo cmdInfo;
	ParseCommandLine(cmdInfo);
	if (cmdInfo.m_nShellCommand != CCommandLineInfo::FileNew &&
		!ProcessShellCommand(cmdInfo))
		return FALSE;

	pMainFrame->ShowWindow(m_nCmdShow);
	pMainFrame->UpdateWindow();

	m_pDlgViewer = new CDlgViewer(pMainFrame);
	return TRUE;
}

int CDependsApp::ExitInstance()
{
	if (m_pDlgViewer)
	{
		delete m_pDlgViewer;
		m_pDlgViewer = NULL;
	}
	return CWinApp::ExitInstance();
}

/////////////////////////////////////////////////////////////////////////////
// COpenFileDlg : fallback file-open dialog used when the system common
// dialog cannot be displayed (for example on Windows NT 3.50).

class COpenFileDlg : public CDialog
{
public:
	CString m_strFileName;
	COpenFileDlg(CWnd* pParent = NULL);
	enum { IDD = IDD_OPENFILE };

protected:
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	void RefreshList();
	BOOL OpenSelectedItem();
	afx_msg void OnUp();
	afx_msg void OnDblClkList();
	DECLARE_MESSAGE_MAP()
};

COpenFileDlg::COpenFileDlg(CWnd* pParent)
	: CDialog(COpenFileDlg::IDD, pParent)
{
}

BEGIN_MESSAGE_MAP(COpenFileDlg, CDialog)
	ON_BN_CLICKED(IDC_OPEN_UP, OnUp)
	ON_LBN_DBLCLK(IDC_OPEN_LIST, OnDblClkList)
END_MESSAGE_MAP()

BOOL COpenFileDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	RefreshList();
	CenterWindowSafe(this, TRUE);
	return TRUE;
}

void COpenFileDlg::RefreshList()
{
	char szDir[1024];
	if (!GetCurrentDirectoryA(sizeof(szDir), szDir))
		szDir[0] = 0;
	::SetDlgItemTextA(m_hWnd, IDC_OPEN_PATH, szDir);
	CListBox* pList = (CListBox*)GetDlgItem(IDC_OPEN_LIST);
	if (!pList)
		return;
	pList->ResetContent();
	char szPattern[1024 + 4];
	strcpy(szPattern, szDir);
	if (szPattern[0] && szPattern[strlen(szPattern)-1] != '\\')
		strcat(szPattern, "\\");
	strcat(szPattern, "*.*");
	WIN32_FIND_DATAA fd;
	HANDLE hFind = FindFirstFileA(szPattern, &fd);
	if (hFind != INVALID_HANDLE_VALUE)
	{
		do
		{
			if (!strcmp(fd.cFileName, ".") || !strcmp(fd.cFileName, ".."))
				continue;
			char szItem[1024 + 2];
			strcpy(szItem, fd.cFileName);
			if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
				strcat(szItem, "\\");
			pList->AddString(szItem);
		} while (FindNextFileA(hFind, &fd));
		FindClose(hFind);
	}
}

void COpenFileDlg::OnUp()
{
	char szDir[1024];
	if (!GetCurrentDirectoryA(sizeof(szDir), szDir))
		return;
	int nLen = strlen(szDir);
	if (nLen > 3)
	{
		if (szDir[nLen-1] == '\\')
			szDir[--nLen] = 0;
		char* p = strrchr(szDir, '\\');
		if (p)
		{
			if (p == szDir)
				p[1] = 0;
			else
				p[1] = 0;
		}
	}
	SetCurrentDirectoryA(szDir);
	RefreshList();
}

BOOL COpenFileDlg::OpenSelectedItem()
{
	CListBox* pList = (CListBox*)GetDlgItem(IDC_OPEN_LIST);
	if (!pList)
		return FALSE;
	int nSel = pList->GetCurSel();
	if (nSel == LB_ERR)
		return FALSE;
	char szItem[1024];
	pList->GetText(nSel, szItem);
	if (!szItem[0])
		return FALSE;
	char szDir[1024];
	if (!GetCurrentDirectoryA(sizeof(szDir), szDir))
		return FALSE;
	if (szDir[0] && szDir[strlen(szDir)-1] != '\\')
		strcat(szDir, "\\");
	char szFull[4096];
	strcpy(szFull, szDir);
	strcat(szFull, szItem);
	int nLen = strlen(szItem);
	if (szItem[nLen-1] == '\\')
	{
		if (!SetCurrentDirectoryA(szFull))
			return FALSE;
		RefreshList();
		::SetDlgItemTextA(m_hWnd, IDC_OPEN_NAME, "");
		return TRUE;
	}
	::SetDlgItemTextA(m_hWnd, IDC_OPEN_NAME, szFull);
	OnOK();
	return TRUE;
}

void COpenFileDlg::OnDblClkList()
{
	OpenSelectedItem();
}

void COpenFileDlg::OnOK()
{
	char szName[1024];
	::GetDlgItemTextA(m_hWnd, IDC_OPEN_NAME, szName, sizeof(szName));
	if (!szName[0])
	{
		OpenSelectedItem();
		return;
	}
	char szFull[4096];
	if (szName[0] == '\\' || szName[1] == ':')
	{
		strcpy(szFull, szName);
	}
	else
	{
		char szDir[1024];
		if (!GetCurrentDirectoryA(sizeof(szDir), szDir))
			szDir[0] = 0;
		if (szDir[0] && szDir[strlen(szDir)-1] != '\\')
			strcat(szDir, "\\");
		strcpy(szFull, szDir);
		strcat(szFull, szName);
	}
	DWORD dwAttr = GetFileAttributesA(szFull);
	if (dwAttr == 0xFFFFFFFF)
	{
		MessageBox("File not found. Please verify the path and file name.",
			"Open", MB_ICONEXCLAMATION);
		return;
	}
	if (dwAttr & FILE_ATTRIBUTE_DIRECTORY)
	{
		SetCurrentDirectoryA(szFull);
		RefreshList();
		::SetDlgItemTextA(m_hWnd, IDC_OPEN_NAME, "");
		return;
	}
	m_strFileName = szFull;
	CDialog::OnOK();
}

typedef DWORD (WINAPI *PFN_CommDlgExtendedError)(void);

static DWORD GetCommDlgErrorFallback()
{
	HMODULE hModule = GetModuleHandleA("comdlg32.dll");
	if (!hModule)
		return 1;
	PFN_CommDlgExtendedError pfn =
		(PFN_CommDlgExtendedError)GetProcAddress(hModule, "CommDlgExtendedError");
	if (pfn)
		return pfn();
	return 1;
}

BOOL GetOpenFileNameCompat(HWND hwndOwner, char* pszFileName,
	DWORD nMaxFile, LPCSTR pszFilter, LPCSTR pszDefExt)
{
	// Avoid the system common file dialog on Windows NT 3.50, where it may
	// fail to appear, and use the built-in dialog instead.  Newer systems
	// get the native common dialog.
	DWORD dwVersion = GetVersion();
	if ((dwVersion & 0xFF) < 4)
	{
		COpenFileDlg dlg(CWnd::FromHandle(hwndOwner));
		if (dlg.DoModal() == IDOK)
		{
			strncpy(pszFileName, (LPCSTR)dlg.m_strFileName, nMaxFile - 1);
			pszFileName[nMaxFile - 1] = 0;
			return TRUE;
		}
		return FALSE;
	}

	OPENFILENAMEA ofn;
	memset(&ofn, 0, sizeof(ofn));
	ofn.lStructSize = sizeof(ofn);
	ofn.hwndOwner = hwndOwner;
	ofn.hInstance = AfxGetInstanceHandle();
	ofn.lpstrFilter = pszFilter;
	ofn.nFilterIndex = 1;
	ofn.lpstrFile = pszFileName;
	ofn.nMaxFile = nMaxFile;
	ofn.lpstrDefExt = pszDefExt;
	ofn.Flags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT |
		OFN_FILEMUSTEXIST | OFN_EXPLORER;
	if (GetOpenFileNameA(&ofn))
		return TRUE;
	if (GetCommDlgErrorFallback() == 0)
		return FALSE; // user canceled

	// The system common dialog failed to initialize.  Fall back to the
	// simple built-in dialog so the command still does something useful.
	COpenFileDlg dlg(CWnd::FromHandle(hwndOwner));
	if (dlg.DoModal() == IDOK)
	{
		strncpy(pszFileName, (LPCSTR)dlg.m_strFileName, nMaxFile - 1);
		pszFileName[nMaxFile - 1] = 0;
		return TRUE;
	}
	return FALSE;
}

void CenterWindowSafe(CWnd* pWnd, BOOL bShow)
{
	if (!pWnd)
		return;
	HWND hWnd = pWnd->GetSafeHwnd();
	if (!hWnd)
		return;
	RECT rc;
	if (!::GetWindowRect(hWnd, &rc))
		return;
	int cxScreen = ::GetSystemMetrics(SM_CXSCREEN);
	int cyScreen = ::GetSystemMetrics(SM_CYSCREEN);
	int x = (cxScreen - (rc.right - rc.left)) / 2;
	int y = (cyScreen - (rc.bottom - rc.top)) / 2;
	if (x < 0)
		x = 0;
	if (y < 0)
		y = 0;
	UINT nFlags = SWP_NOSIZE | SWP_NOACTIVATE;
	if (bShow)
		nFlags |= SWP_SHOWWINDOW;
	::SetWindowPos(hWnd, HWND_TOP, x, y, 0, 0, nFlags);
	if (bShow)
	{
		::ShowWindow(hWnd, SW_SHOW);
		::SetForegroundWindow(hWnd);
		::UpdateWindow(hWnd);
	}
}

void CDependsApp::OnFileOpen()
{
	CHAR szFileName[4096];
	szFileName[0] = 0;
	if (GetOpenFileNameCompat(m_pMainWnd ? m_pMainWnd->GetSafeHwnd() : NULL,
		szFileName, sizeof(szFileName),
		"Binaries (exe,dll,sys,drv,ocx,cpl,scr,com)\0"
		"*.exe;*.dll;*.sys;*.drv;*.ocx;*.cpl;*.scr;*.com\0"
		"All Files (*.*)\0*.*\0",
		"exe"))
	{
		AfxGetApp()->OpenDocumentFile(szFileName);
	}
}

void CDependsApp::OnConfigureExternalViewer()
{
	if (m_pDlgViewer)
		m_pDlgViewer->DoModal();
}

void CDependsApp::OnAppAbout()
{
	CDlgAbout dlg;
	dlg.DoModal();
}

void CDependsApp::OnUpdateShellIntegration(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_bShellIntegration ? 1 : 0);
}

void CDependsApp::OnShellIntegration()
{
	m_bShellIntegration = !m_bShellIntegration;
	if (m_bShellIntegration)
		RegisterShellFileTypesEx();
}
