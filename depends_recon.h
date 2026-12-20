// depends_recon.h : main header file for the DEPENDS_RECON application
//

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols

class CDlgViewer;
class CDocDepends;
class CMainFrame;

/////////////////////////////////////////////////////////////////////////////
// CDependsApp:
// See depends_recon.cpp for the implementation of this class
//

class CDependsApp : public CWinApp
{
public:
	CDependsApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDependsApp)
	public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();
	//}}AFX_VIRTUAL

// Implementation
public:
	CImageList m_imlModules;
	CImageList m_imlFunctions;
	CImageList m_imlStates;
	CDlgViewer* m_pDlgViewer;
	CDocDepends* m_pDocDepends;
	BOOL m_bShellIntegration;

	BOOL RegisterShellFileTypesEx();

	//{{AFX_MSG(CDependsApp)
	afx_msg void OnFileOpen();
	afx_msg void OnConfigureExternalViewer();
	afx_msg void OnAppAbout();
	afx_msg void OnShellIntegration();
	afx_msg void OnUpdateShellIntegration(CCmdUI* pCmdUI);
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

extern CDependsApp theApp;
extern CMainFrame* g_pMainFrame;

// Centers a dialog without relying on SystemParametersInfo(SPI_GETWORKAREA),
// whose result is not reliable on Windows NT 3.50 and can leave MFC's
// CWnd::CenterWindow with an uninitialized work-area rectangle.
extern void CenterWindowSafe(CWnd* pWnd, BOOL bShow = TRUE);

// Displays an Open dialog, using the built-in fallback on Windows NT 3.50
// and the system common dialog on newer versions.
extern BOOL GetOpenFileNameCompat(HWND hwndOwner, char* pszFileName,
	DWORD nMaxFile, LPCSTR pszFilter, LPCSTR pszDefExt);

/////////////////////////////////////////////////////////////////////////////
