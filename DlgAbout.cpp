// DlgAbout.cpp : implementation file
//

#include "stdafx.h"
#include "depends_recon.h"
#include "DlgAbout.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgAbout dialog

CDlgAbout::CDlgAbout()
	: CDialog(CDlgAbout::IDD, NULL)
{
}

BEGIN_MESSAGE_MAP(CDlgAbout, CDialog)
	//{{AFX_MSG_MAP(CDlgAbout)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CDlgAbout::OnInitDialog()
{
	CDialog::OnInitDialog();
	CString strVersion = "Version ";
	strVersion += "1.0";
	SetDlgItemText(IDC_PRODUCT_NAME, "Dependency Walker");
	SetDlgItemText(IDC_FULL_PRODUCT, "Dependency Walker for Win32 (Intel x86)");
	SetDlgItemText(IDC_VERSION, strVersion);
	SetDlgItemText(IDC_DEVELOPER, "Steve P. Miller (stevemil@microsoft.com)");
	SetDlgItemText(IDC_COPYRIGHT, "Copyright (C) 1996 Microsoft Corporation");
	SetDlgItemText(IDC_TIMESTAMP, "Built on Aug 24 1997 at 03:25:04");
	CenterWindowSafe(this, TRUE);
	return TRUE;
}
