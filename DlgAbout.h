// DlgAbout.h : interface of the CDlgAbout class
//

#ifndef __DLGABOUT_H__
#define __DLGABOUT_H__

class CDlgAbout : public CDialog
{
public:
	CDlgAbout();

// Dialog Data
	//{{AFX_DATA(CDlgAbout)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgAbout)
	protected:
	virtual BOOL OnInitDialog();
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CDlgAbout)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#endif //__DLGABOUT_H__
