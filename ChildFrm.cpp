// ChildFrm.cpp : implementation of the CChildFrame class
//

#include "stdafx.h"
#include "depends_recon.h"

#include "ChildFrm.h"
#include "DocDepends.h"
#include "TreeViewModules.h"
#include "ListViewModules.h"
#include "ListViewFunction.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CChildFrame

IMPLEMENT_DYNCREATE(CChildFrame, CMDIChildWnd)

BEGIN_MESSAGE_MAP(CChildFrame, CMDIChildWnd)
	//{{AFX_MSG_MAP(CChildFrame)
	ON_WM_SIZE()
	ON_WM_SHOWWINDOW()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CChildFrame construction/destruction

CChildFrame::CChildFrame()
{
}

CChildFrame::~CChildFrame()
{
}

BOOL CChildFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext)
{
	if (!m_wndSplitter.CreateStatic(this, 2, 1, WS_CHILD | WS_VISIBLE, 0xE900))
		return FALSE;
	if (!m_wndSplitter2.CreateStatic(&m_wndSplitter, 1, 2, WS_CHILD | WS_VISIBLE, 0xE900))
		return FALSE;
	if (!m_wndSplitter2.CreateView(0, 0, RUNTIME_CLASS(CTreeViewModules),
		CSize(0, 0), pContext))
		return FALSE;
	if (theApp.m_pDocDepends)
		theApp.m_pDocDepends->m_pTreeView =
			(CTreeViewModules*)m_wndSplitter2.GetPane(0, 0);
	if (!m_wndSplitter3.CreateStatic(&m_wndSplitter2, 2, 1, WS_CHILD | WS_VISIBLE, 0xE901))
		return FALSE;
	if (!m_wndSplitter3.CreateView(0, 0, RUNTIME_CLASS(CListViewImports),
		CSize(0, 0), pContext))
		return FALSE;
	if (theApp.m_pDocDepends)
		theApp.m_pDocDepends->m_pImportsView =
			(CListViewFunction*)m_wndSplitter3.GetPane(0, 0);
	if (!m_wndSplitter3.CreateView(1, 0, RUNTIME_CLASS(CListViewExports),
		CSize(0, 0), pContext))
		return FALSE;
	if (theApp.m_pDocDepends)
		theApp.m_pDocDepends->m_pExportsView =
			(CListViewFunction*)m_wndSplitter3.GetPane(1, 0);
	if (!m_wndSplitter.CreateView(1, 0, RUNTIME_CLASS(CListViewModules),
		CSize(0, 0), pContext))
		return FALSE;
	if (theApp.m_pDocDepends)
		theApp.m_pDocDepends->m_pModulesView =
			(CListViewModules*)m_wndSplitter.GetPane(1, 0);
	return TRUE;
}

void CChildFrame::OnSize(UINT nType, int cx, int cy)
{
	CMDIChildWnd::OnSize(nType, cx, cy);
	if (m_wndSplitter2.m_hWnd == NULL)
		return;
	int nThird = cy / 3;
	int nRow0 = nThird * 2 - 5;
	if (nRow0 < 0) nRow0 = 0;
	m_wndSplitter.SetRowInfo(0, nRow0, 0);
	int nCol0 = cx / 3 - 5;
	if (nCol0 < 0) nCol0 = 0;
	m_wndSplitter2.SetColumnInfo(0, nCol0, 0);
	int nRowN = nThird - 5;
	if (nRowN < 0) nRowN = 0;
	m_wndSplitter3.SetRowInfo(0, nRowN, 0);
	m_wndSplitter.RecalcLayout();
	m_wndSplitter2.RecalcLayout();
	m_wndSplitter3.RecalcLayout();
}

void CChildFrame::OnShowWindow(BOOL bShow, UINT nStatus)
{
	Default();
}

/////////////////////////////////////////////////////////////////////////////
// CChildFrame diagnostics

#ifdef _DEBUG
void CChildFrame::AssertValid() const
{
	CMDIChildWnd::AssertValid();
}

void CChildFrame::Dump(CDumpContext& dc) const
{
	CMDIChildWnd::Dump(dc);
}
#endif //_DEBUG
