// DlgViewer.cpp : implementation file
//

#include "stdafx.h"
#include "depends_recon.h"
#include "DlgViewer.h"
#include <shellapi.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgViewer dialog

CDlgViewer::CDlgViewer(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgViewer::IDD, pParent)
{
	m_strCommand = AfxGetApp()->GetProfileString("External Viewer", "Command", NULL);
	m_strArguments = AfxGetApp()->GetProfileString("External Viewer", "Arguments", NULL);
	if (m_strCommand.IsEmpty())
	{
		GetSystemDirectory(m_strCommand.GetBuffer(261), 261);
		m_strCommand.ReleaseBuffer();
		m_strCommand += "\\viewers\\quikview.exe";
		m_strArguments = "\"%1\"";
	}
}

void CDlgViewer::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgViewer)
	DDX_Text(pDX, IDC_VIEWER_COMMAND, m_strCommand);
	DDV_MaxChars(pDX, m_strCommand, 260);
	DDX_Text(pDX, IDC_VIEWER_ARGUMENTS, m_strArguments);
	DDV_MaxChars(pDX, m_strArguments, 260);
	//}}AFX_DATA_MAP
	if (pDX->m_bSaveAndValidate)
	{
		AfxGetApp()->WriteProfileString("External Viewer", "Command", m_strCommand);
		AfxGetApp()->WriteProfileString("External Viewer", "Arguments", m_strArguments);
	}
}

BEGIN_MESSAGE_MAP(CDlgViewer, CDialog)
	//{{AFX_MSG_MAP(CDlgViewer)
	ON_COMMAND(IDC_VIEWER_BROWSE, OnBrowse)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgViewer message handlers

BOOL CDlgViewer::OnInitDialog()
{
	CDialog::OnInitDialog();
	CenterWindowSafe(this, TRUE);
	return TRUE;
}

BOOL CDlgViewer::ViewFile(LPCSTR lpszFileName)
{
	LPCSTR lpszParams;
	CString strParams;
	CString strRest(m_strArguments);
	int nPos;
	while ((nPos = strRest.Find("%1")) != -1)
	{
		strParams += strRest.Left(nPos);
		strParams += lpszFileName;
		strRest = strRest.Right(strRest.GetLength() - nPos - 2);
	}
	strParams += strRest;
	lpszParams = strParams;
	if ((UINT)ShellExecute(AfxGetMainWnd()->GetSafeHwnd(), "open",
		m_strCommand, lpszParams, NULL, SW_SHOWNORMAL) > 32)
	{
		return TRUE;
	}
	CString strMsg = "Error executing \"";
	strMsg += m_strCommand;
	strMsg += "\" ";
	strMsg += lpszParams;
	MessageBox(strMsg, "Dependency Walker External Viewer Error", MB_ICONEXCLAMATION);
	return FALSE;
}

void CDlgViewer::OnBrowse()
{
	char szFile[261];
	CFileDialog dlg(TRUE);
	GetDlgItemText(IDC_VIEWER_COMMAND, szFile, sizeof(szFile));
	dlg.m_ofn.Flags |= OFN_HIDEREADONLY | OFN_FILEMUSTEXIST;
	dlg.m_ofn.lpstrFilter =
		"Executable (*.exe)\0*.exe\0All Files (*.*)\0*.*\0";
	dlg.m_ofn.nFilterIndex = 1;
	dlg.m_ofn.lpstrFile = szFile;
	dlg.m_ofn.nMaxFile = sizeof(szFile);
	dlg.m_ofn.lpstrDefExt = "exe";
	if (dlg.DoModal() == IDOK)
		SetDlgItemText(IDC_VIEWER_COMMAND, szFile);
}
