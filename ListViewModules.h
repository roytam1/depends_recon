// ListViewModules.h : interface for the CListViewModules class
//

#ifndef __LISTVIEWMODULES_H__
#define __LISTVIEWMODULES_H__

#include "DocDepends.h"

class CListViewModules : public CListView
{
	DECLARE_DYNCREATE(CListViewModules)
public:
	CListViewModules();

// Attributes
public:
	BOOL m_bFocus;
	int m_nSortColumn;

	CDocDepends* GetDoc() const { return (CDocDepends*)GetDocument(); }

// Operations
public:
	void PopulateModules();
	void OnViewFullPathChanged();
	void AddModule(Module* pModule);
	static int GetImageIndex(Module* pModule);
	int UpdateColumnWidth(int nCol);
	void SetFocusState(BOOL bFocus);
	void InvalidateErrorItems();
	const char* GetModuleDisplayName(Module* pModule);
	void ViewSelectedModules();
	void SetSortColumn(int nCol);
	int CompareModules(Module* p1, Module* p2);
	static int CALLBACK CompareProc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);

	// Column formatting / drawing helpers
	int MeasureModule(Module* pModule);
	void DrawModule(Module* pModule, CDC* pDC, LPRECT lpRect);
	char* FormatTimeStamp(Module* pModule, char* szDest);
	int MeasureTimeStamp(Module* pModule);
	void DrawTimeStamp(Module* pModule, CDC* pDC, LPRECT lpRect);
	char* FormatSize(Module* pModule, char* szDest);
	int MeasureSize(Module* pModule);
	void DrawSize(Module* pModule, CDC* pDC, LPRECT lpRect);
	char* FormatAttributes(Module* pModule, char* szDest);
	int MeasureAttributes(Module* pModule);
	void DrawAttributes(Module* pModule, CDC* pDC, LPRECT lpRect);
	const char* FormatMachine(Module* pModule);
	static const char* FormatMachineName(DWORD dwMachine);
	int MeasureMachine(Module* pModule);
	void DrawMachine(Module* pModule, CDC* pDC, LPRECT lpRect);
	const char* FormatSubsystem(Module* pModule);
	int MeasureSubsystem(Module* pModule);
	void DrawSubsystem(Module* pModule, CDC* pDC, LPRECT lpRect);
	const char* FormatDebug(Module* pModule);
	int MeasureDebug(Module* pModule);
	void DrawDebug(Module* pModule, CDC* pDC, LPRECT lpRect);
	char* FormatBase(Module* pModule, char* szDest);
	int MeasureBase(Module* pModule);
	void DrawBase(Module* pModule, CDC* pDC, LPRECT lpRect);
	static char* FormatVersion2(DWORD dwVer, char* szDest);
	int MeasureVersion2(Module* pModule, int nOffset);
	void DrawVersion2(Module* pModule, CDC* pDC, LPRECT lpRect, int nOffset);
	static char* FormatVersion4(DWORD dwMS, DWORD dwLS, char* szDest);
	int MeasureVersion4(Module* pModule, int nMS, int nLS);
	void DrawVersion4(Module* pModule, CDC* pDC, LPRECT lpRect, int nMS, int nLS);

	void DrawCell(int nCol, Module* pModule, CDC* pDC, LPRECT lpRect);
	int MeasureCell(int nCol, Module* pModule);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CListViewModules)
	public:
	virtual void OnInitialUpdate();
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	protected:
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CListViewModules();

// Generated message map functions
protected:
	//{{AFX_MSG(CListViewModules)
	afx_msg void OnColumnClick(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDividerDblClick(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRClick(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDblClk(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnReturn(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnEditCopy();
	afx_msg void OnUpdateSelection(CCmdUI* pCmdUI);
	afx_msg void OnSelectAll();
	afx_msg void OnExternalViewer();
	afx_msg void OnProperties();
	afx_msg void OnNextPane();
	afx_msg void OnPrevPane();
	afx_msg LRESULT OnHelpHitTest(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnCommandHelp(WPARAM wParam, LPARAM lParam);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#endif //__LISTVIEWMODULES_H__
