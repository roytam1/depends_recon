// TreeViewModules.h : interface for the CTreeViewModules class
//

#ifndef __TREEVIEWMODULES_H__
#define __TREEVIEWMODULES_H__

#include "DocDepends.h"

class CTreeViewModules : public CTreeView
{
	DECLARE_DYNCREATE(CTreeViewModules)
public:
	CTreeViewModules();

// Attributes
public:
	BOOL m_bCollapsing;

	CDocDepends* GetDoc() const { return (CDocDepends*)GetDocument(); }

// Operations
public:
	void DeleteTreeItems();
	void PopulateTree();
	void RefreshItems();
	void RefreshItem(HTREEITEM hItem);
	void ExpandAll();
	void ExpandTree(HTREEITEM hItem, UINT nCode);
	HTREEITEM InsertModule(Module* pModule, HTREEITEM hParent);
	void ViewSelectedModule();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTreeViewModules)
	public:
	virtual void OnInitialUpdate();
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CTreeViewModules();

// Generated message map functions
protected:
	//{{AFX_MSG(CTreeViewModules)
	afx_msg void OnGetDispInfo(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSelChanged(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnItemExpanding(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRClick(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDblClk(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnReturn(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEditCopy();
	afx_msg void OnUpdateSelection(CCmdUI* pCmdUI);
	afx_msg void OnExternalViewer();
	afx_msg void OnProperties();
	afx_msg void OnNextPane();
	afx_msg void OnPrevPane();
	afx_msg LRESULT OnHelpHitTest(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnCommandHelp(WPARAM wParam, LPARAM lParam);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#endif //__TREEVIEWMODULES_H__
