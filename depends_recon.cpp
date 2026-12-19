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
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDependsApp construction

CDependsApp::CDependsApp()
{
	m_pDlgViewer = NULL;
	m_pDocDepends = NULL;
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
	RegisterShellFileTypesEx();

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

void CDependsApp::OnFileOpen()
{
	CHAR szFileName[4096];
	szFileName[0] = 0;

	CFileDialog dlg(TRUE);
	dlg.m_ofn.Flags |= OFN_HIDEREADONLY | OFN_FILEMUSTEXIST;
	dlg.m_ofn.lpstrFilter =
		"Binaries (exe,dll,sys,drv,ocx,cpl,scr,com)\0"
		"*.exe;*.dll;*.sys;*.drv;*.ocx;*.cpl;*.scr;*.com\0"
		"All Files (*.*)\0*.*\0";
	dlg.m_ofn.nFilterIndex = 1;
	dlg.m_ofn.lpstrFile = szFileName;
	dlg.m_ofn.nMaxFile = sizeof(szFileName);
	dlg.m_ofn.lpstrDefExt = "exe";
	if (dlg.DoModal() == IDOK)
		AfxGetApp()->OpenDocumentFile(szFileName);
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
