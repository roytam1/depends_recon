// DlgViewer.h : interface of the CDlgViewer class
//

#ifndef __DLGVIEWER_H__
#define __DLGVIEWER_H__

class CDlgViewer : public CDialog
{
public:
	CDlgViewer(CWnd* pParent = NULL);

	CString m_strCommand;
	CString m_strArguments;

	BOOL ViewFile(LPCSTR lpszFileName);

// Dialog Data
	//{{AFX_DATA(CDlgViewer)
	enum { IDD = IDD_VIEWER };
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgViewer)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CDlgViewer)
	afx_msg void OnBrowse();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#endif //__DLGVIEWER_H__
