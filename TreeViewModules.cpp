// TreeViewModules.cpp : implementation of the CTreeViewModules class
//

#include "stdafx.h"
#include "depends_recon.h"
#include "TreeViewModules.h"
#include "ListViewModules.h"
#include "DlgViewer.h"
#include "MainFrm.h"
#include "ListViewFunction.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNCREATE(CTreeViewModules, CTreeView)

BEGIN_MESSAGE_MAP(CTreeViewModules, CTreeView)
	//{{AFX_MSG_MAP(CTreeViewModules)
	ON_NOTIFY_REFLECT(TVN_GETDISPINFOA, OnGetDispInfo)
	ON_NOTIFY_REFLECT(TVN_SELCHANGEDA, OnSelChanged)
	ON_NOTIFY_REFLECT(TVN_ITEMEXPANDINGA, OnItemExpanding)
	ON_NOTIFY_REFLECT(NM_RCLICK, OnRClick)
	ON_NOTIFY_REFLECT(NM_DBLCLK, OnDblClk)
	ON_NOTIFY_REFLECT(NM_RETURN, OnReturn)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, OnUpdateSelection)
	ON_COMMAND(ID_EDIT_COPY, OnEditCopy)
	ON_UPDATE_COMMAND_UI(ID_EXTERNAL_VIEWER, OnUpdateSelection)
	ON_COMMAND(ID_EXTERNAL_VIEWER, OnExternalViewer)
	ON_UPDATE_COMMAND_UI(ID_PROPERTIES, OnUpdateSelection)
	ON_COMMAND(ID_PROPERTIES, OnProperties)
	ON_COMMAND(ID_NEXT_PANE, OnNextPane)
	ON_COMMAND(ID_PREV_PANE, OnPrevPane)
	ON_MESSAGE(0x0366, OnHelpHitTest)
	ON_MESSAGE(0x0365, OnCommandHelp)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTreeViewModules

CTreeViewModules::CTreeViewModules()
	: CTreeView()
{
	m_bCollapsing = FALSE;
}

CTreeViewModules::~CTreeViewModules()
{
}

BOOL CTreeViewModules::PreCreateWindow(CREATESTRUCT& cs)
{
	cs.style |= TVS_HASBUTTONS | TVS_HASLINES | TVS_LINESATROOT |
		TVS_DISABLEDRAGDROP | TVS_SHOWSELALWAYS;
	return CTreeView::PreCreateWindow(cs);
}

void CTreeViewModules::OnInitialUpdate()
{
	SendMessage(TVM_SETIMAGELIST, TVSIL_NORMAL,
		(LPARAM)(HIMAGELIST)theApp.m_imlModules);
	SendMessage(TVM_SETIMAGELIST, TVSIL_STATE,
		(LPARAM)(HIMAGELIST)theApp.m_imlStates);
	PopulateTree();
}

void CTreeViewModules::DeleteTreeItems()
{
	HTREEITEM hRoot = (HTREEITEM)SendMessage(TVM_GETNEXTITEM, TVGN_ROOT, 0);
	if (hRoot)
		SendMessage(TVM_DELETEITEM, 0, (LPARAM)hRoot);
}

HTREEITEM CTreeViewModules::InsertModule(Module* pModule, HTREEITEM hParent)
{
	UINT nState = TVIS_EXPANDED | (pModule->bForwarder ? 0x1000 : 0);
	int nImage = CListViewModules::GetImageIndex(pModule);
	HTREEITEM hItem = GetTreeCtrl().InsertItem(
		TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE | TVIF_STATE | TVIF_PARAM,
		(LPCTSTR)-1, nImage, nImage, nState, 0xF020, (LPARAM)pModule,
		hParent, TVI_LAST);
	for (Module* p = pModule->pDependents; p; p = p->pNext)
		InsertModule(p, hItem);
	return hItem;
}

void CTreeViewModules::PopulateTree()
{
	CDocDepends* pDoc = GetDoc();
	if (pDoc && pDoc->m_pRootModule)
		InsertModule(pDoc->m_pRootModule, TVI_ROOT);
}

void CTreeViewModules::RefreshItem(HTREEITEM hItem)
{
	if (!hItem)
		return;
	HTREEITEM hChild = (HTREEITEM)SendMessage(TVM_GETNEXTITEM, TVGN_CHILD,
		(LPARAM)hItem);
	while (hChild)
	{
		RefreshItem(hChild);
		hChild = (HTREEITEM)SendMessage(TVM_GETNEXTITEM, TVGN_NEXT,
			(LPARAM)hChild);
	}
	TV_ITEM item;
	memset(&item, 0, sizeof(item));
	item.mask = TVIF_TEXT;
	item.hItem = hItem;
	item.pszText = (LPSTR)-1;
	SendMessage(TVM_SETITEM, 0, (LPARAM)&item);
}

void CTreeViewModules::RefreshItems()
{
	HTREEITEM hRoot = (HTREEITEM)SendMessage(TVM_GETNEXTITEM, TVGN_ROOT, 0);
	RefreshItem(hRoot);
}

void CTreeViewModules::ExpandTree(HTREEITEM hItem, UINT nCode)
{
	HTREEITEM hChild = (HTREEITEM)SendMessage(TVM_GETNEXTITEM, TVGN_CHILD,
		(LPARAM)hItem);
	while (hChild)
	{
		ExpandTree(hChild, nCode);
		hChild = (HTREEITEM)SendMessage(TVM_GETNEXTITEM, TVGN_NEXT,
			(LPARAM)hChild);
	}
	SendMessage(TVM_EXPAND, nCode, (LPARAM)hItem);
}

void CTreeViewModules::ExpandAll()
{
	HTREEITEM hRoot = (HTREEITEM)SendMessage(TVM_GETNEXTITEM, TVGN_ROOT, 0);
	if (hRoot)
		ExpandTree(hRoot, TVE_EXPAND);
}

void CTreeViewModules::ViewSelectedModule()
{
	HTREEITEM hItem = (HTREEITEM)SendMessage(TVM_GETNEXTITEM, TVGN_CARET, 0);
	if (!hItem)
		return;
	Module* pModule = (Module*)GetTreeCtrl().GetItemData(hItem);
	if (pModule && theApp.m_pDlgViewer)
		theApp.m_pDlgViewer->ViewFile(pModule->pData->szPath);
}

void CTreeViewModules::OnGetDispInfo(NMHDR* pNMHDR, LRESULT* pResult)
{
	TV_DISPINFO* pDispInfo = (TV_DISPINFO*)pNMHDR;
	if (pDispInfo->item.hItem && pDispInfo->item.lParam)
	{
		Module* pModule = (Module*)pDispInfo->item.lParam;
		CDocDepends* pDoc = GetDoc();
		if (pDoc)
			pDispInfo->item.pszText = (LPSTR)(pDoc->m_bViewFullPath ?
				GetModuleDisplayFilePath(pModule) :
				GetModuleDisplayFileName(pModule));
	}
	*pResult = 0;
}

void CTreeViewModules::OnSelChanged(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;
	CDocDepends* pDoc = GetDoc();
	if (pDoc)
		pDoc->UpdateViews((Module*)pNMTreeView->itemNew.lParam);
	*pResult = 0;
}

void CTreeViewModules::OnItemExpanding(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;
	*pResult = 0;
	if ((pNMTreeView->action & TVE_COLLAPSE) && !m_bCollapsing)
	{
		m_bCollapsing = TRUE;
		ExpandTree(pNMTreeView->itemNew.hItem, TVE_COLLAPSE);
		if (!(pNMTreeView->itemNew.state & TVIS_SELECTED))
		{
			UINT nState = GetTreeCtrl().GetItemState(
				pNMTreeView->itemNew.hItem, TVIS_SELECTED);
			if (nState & TVIS_SELECTED)
			{
				CDocDepends* pDoc = GetDoc();
				if (pDoc)
					pDoc->UpdateViews((Module*)pNMTreeView->itemNew.lParam);
			}
		}
		m_bCollapsing = FALSE;
	}
}

void CTreeViewModules::OnRClick(NMHDR* pNMHDR, LRESULT* pResult)
{
	DWORD dwPos = GetMessagePos();
	CPoint pt((short)LOWORD(dwPos), (short)HIWORD(dwPos));
	ScreenToClient(&pt);
	TV_HITTESTINFO hti;
	memset(&hti, 0, sizeof(hti));
	hti.pt = pt;
	HTREEITEM hItem = (HTREEITEM)SendMessage(TVM_HITTEST, 0, (LPARAM)&hti);
	if (hItem)
		SendMessage(TVM_SELECTITEM, TVGN_CARET, (LPARAM)hItem);
	if (g_pMainFrame)
		g_pMainFrame->ShowContextMenu(0);
	*pResult = 0;
}

void CTreeViewModules::OnDblClk(NMHDR* pNMHDR, LRESULT* pResult)
{
	DWORD dwPos = GetMessagePos();
	CPoint pt((short)LOWORD(dwPos), (short)HIWORD(dwPos));
	ScreenToClient(&pt);
	TV_HITTESTINFO hti;
	memset(&hti, 0, sizeof(hti));
	hti.pt = pt;
	SendMessage(TVM_HITTEST, 0, (LPARAM)&hti);
	if ((hti.flags & 0x18) == 0)
	{
		ViewSelectedModule();
		*pResult = 1;
	}
	else
	{
		*pResult = 0;
	}
}

void CTreeViewModules::OnReturn(NMHDR* pNMHDR, LRESULT* pResult)
{
	ViewSelectedModule();
	*pResult = 1;
}

void CTreeViewModules::OnEditCopy()
{
	HTREEITEM hItem = (HTREEITEM)SendMessage(TVM_GETNEXTITEM, TVGN_CARET, 0);
	if (!hItem)
		return;
	Module* pModule = (Module*)GetTreeCtrl().GetItemData(hItem);
	CDocDepends* pDoc = GetDoc();
	if (pModule && pDoc && g_pMainFrame)
	{
		LPCSTR lpsz = pDoc->m_bViewFullPath ?
			GetModuleDisplayFilePath(pModule) :
			GetModuleDisplayFileName(pModule);
		g_pMainFrame->CopyToClipboard(lpsz);
	}
}

void CTreeViewModules::OnUpdateSelection(CCmdUI* pCmdUI)
{
	HTREEITEM hItem = (HTREEITEM)SendMessage(TVM_GETNEXTITEM, TVGN_CARET, 0);
	pCmdUI->Enable(hItem != NULL);
}

void CTreeViewModules::OnExternalViewer()
{
	ViewSelectedModule();
}

void CTreeViewModules::OnProperties()
{
	HTREEITEM hItem = (HTREEITEM)SendMessage(TVM_GETNEXTITEM, TVGN_CARET, 0);
	if (!hItem)
		return;
	Module* pModule = (Module*)GetTreeCtrl().GetItemData(hItem);
	CDocDepends* pDoc = GetDoc();
	if (pModule && pDoc)
		pDoc->ShowProperties(pModule);
}

void CTreeViewModules::OnNextPane()
{
	CDocDepends* pDoc = GetDoc();
	CFrameWnd* pFrame = GetParentFrame();
	if (pDoc && pFrame && pDoc->m_pImportsView)
		pFrame->SetActiveView(pDoc->m_pImportsView, TRUE);
}

void CTreeViewModules::OnPrevPane()
{
	CDocDepends* pDoc = GetDoc();
	CFrameWnd* pFrame = GetParentFrame();
	if (pDoc && pFrame && pDoc->m_pModulesView)
		pFrame->SetActiveView(pDoc->m_pModulesView, TRUE);
}

LRESULT CTreeViewModules::OnHelpHitTest(WPARAM, LPARAM)
{
	return 0x20065;
}

LRESULT CTreeViewModules::OnCommandHelp(WPARAM, LPARAM)
{
	AfxGetApp()->WinHelp(0x20065, HELP_CONTEXT);
	return 1;
}
