// ListViewFunction.h : interface for the import/export list views
//

#ifndef __LISTVIEWFUNCTION_H__
#define __LISTVIEWFUNCTION_H__

#include "DocDepends.h"

class CListViewFunction : public CListView
{
	DECLARE_DYNCREATE(CListViewFunction)
public:
	CListViewFunction();
	CListViewFunction(int nType);

// Attributes
public:
	int m_nType;        // 0 = imports, 1 = exports
	int m_nSortColumn;

	CDocDepends* GetDoc() const { return (CDocDepends*)GetDocument(); }

// Operations
public:
	void SetModule(Module* pModule);
	void PopulateList();
	void SetColumnWidths();
	void SetSortColumn(int nCol);
	int CompareItems(Function* p1, Function* p2);
	static int CALLBACK CompareProc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);

	char* FormatOrdinal(Function* pFunc, char* szDest);
	char* FormatHint(Function* pFunc, char* szDest);
	const char* FormatName(Function* pFunc);
	char* FormatEntryPoint(Function* pFunc, char* szDest);

	void OnHeaderItemChanged(NMHDR* pNMHDR);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CListViewFunction)
	public:
	virtual void OnInitialUpdate();
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	protected:
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CListViewFunction();

// Generated message map functions
protected:
	//{{AFX_MSG(CListViewFunction)
	afx_msg void OnGetDispInfo(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnColumnClick(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDividerDblClick(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRClick(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEditCopy();
	afx_msg void OnUpdateEditCopy(CCmdUI* pCmdUI);
	afx_msg void OnSelectAll();
	afx_msg void OnUpdateSelection(CCmdUI* pCmdUI);
	afx_msg void OnUpdateModuleCommands(CCmdUI* pCmdUI);
	afx_msg void OnExternalViewer();
	afx_msg void OnProperties();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

class CListViewImports : public CListViewFunction
{
	DECLARE_DYNCREATE(CListViewImports)
public:
	CListViewImports();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CListViewImports)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CListViewImports();

// Generated message map functions
protected:
	//{{AFX_MSG(CListViewImports)
	afx_msg void OnNextPane();
	afx_msg void OnPrevPane();
	afx_msg LRESULT OnHelpHitTest(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnCommandHelp(WPARAM wParam, LPARAM lParam);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

class CListViewExports : public CListViewFunction
{
	DECLARE_DYNCREATE(CListViewExports)
public:
	CListViewExports();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CListViewExports)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CListViewExports();

// Generated message map functions
protected:
	//{{AFX_MSG(CListViewExports)
	afx_msg void OnNextPane();
	afx_msg void OnPrevPane();
	afx_msg LRESULT OnHelpHitTest(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnCommandHelp(WPARAM wParam, LPARAM lParam);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#endif //__LISTVIEWFUNCTION_H__
