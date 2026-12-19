// ListViewFunction.cpp : implementation of the import/export list views
//

#include "stdafx.h"
#include "depends_recon.h"
#include "ListViewFunction.h"
#include "DlgViewer.h"
#include "MainFrm.h"
#include "ListViewModules.h"
#include "TreeViewModules.h"

#ifndef LVM_SETEXTENDEDLISTVIEWSTYLE
#define LVM_SETEXTENDEDLISTVIEWSTYLE 0x1036
#define LVM_GETEXTENDEDLISTVIEWSTYLE 0x1037
#define LVS_EX_FULLROWSELECT 0x20
#endif

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static const char* g_aszFunctionColumns[4] =
{
	"Ordinal", "Hint", "Function", "Entry Point"
};

static BOOL g_bSyncingColumnWidth = FALSE;

IMPLEMENT_DYNCREATE(CListViewFunction, CListView)
IMPLEMENT_DYNCREATE(CListViewImports, CListViewFunction)
IMPLEMENT_DYNCREATE(CListViewExports, CListViewFunction)

BEGIN_MESSAGE_MAP(CListViewFunction, CListView)
	//{{AFX_MSG_MAP(CListViewFunction)
	ON_NOTIFY_REFLECT(LVN_GETDISPINFOA, OnGetDispInfo)
	ON_NOTIFY_REFLECT(LVN_COLUMNCLICK, OnColumnClick)
	ON_NOTIFY(HDN_DIVIDERDBLCLICKA, 0, OnDividerDblClick)
	ON_NOTIFY(HDN_DIVIDERDBLCLICKW, 0, OnDividerDblClick)
	ON_NOTIFY_REFLECT(NM_RCLICK, OnRClick)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, OnUpdateEditCopy)
	ON_COMMAND(ID_EDIT_COPY, OnEditCopy)
	ON_COMMAND(ID_EDIT_SELECT_ALL, OnSelectAll)
	ON_UPDATE_COMMAND_UI(ID_EXTERNAL_VIEWER, OnUpdateModuleCommands)
	ON_COMMAND(ID_EXTERNAL_VIEWER, OnExternalViewer)
	ON_UPDATE_COMMAND_UI(ID_PROPERTIES, OnUpdateModuleCommands)
	ON_COMMAND(ID_PROPERTIES, OnProperties)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CListViewFunction

CListViewFunction::CListViewFunction()
	: CListView()
{
	m_nType = 0;
	m_nSortColumn = -1;
}

CListViewFunction::CListViewFunction(int nType)
	: CListView()
{
	m_nType = nType;
	m_nSortColumn = -1;
}

CListViewFunction::~CListViewFunction()
{
}

BOOL CListViewFunction::PreCreateWindow(CREATESTRUCT& cs)
{
	cs.style |= LVS_REPORT | LVS_SHAREIMAGELISTS;
	return CListView::PreCreateWindow(cs);
}

void CListViewFunction::OnInitialUpdate()
{
	SendMessage(LVM_SETIMAGELIST, LVSIL_SMALL,
		(LPARAM)(HIMAGELIST)theApp.m_imlFunctions);
	DWORD dwExStyle = (DWORD)SendMessage(LVM_GETEXTENDEDLISTVIEWSTYLE, 0, 0);
	dwExStyle |= LVS_EX_FULLROWSELECT;
	SendMessage(LVM_SETEXTENDEDLISTVIEWSTYLE, 0, dwExStyle);
	for (int i = 0; i < 4; ++i)
		GetListCtrl().InsertColumn(i, g_aszFunctionColumns[i], 0, -1, -1);
	GetListCtrl().DeleteAllItems();
	SetModule(NULL);
	SetColumnWidths();
	SetSortColumn(0);
}

LRESULT CListViewFunction::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_NOTIFY && lParam)
	{
		NMHDR* pNMHDR = (NMHDR*)lParam;
		if (pNMHDR->code == HDN_ITEMCHANGEDA ||
			pNMHDR->code == HDN_ITEMCHANGEDW)
		{
			OnHeaderItemChanged(pNMHDR);
		}
	}
	return CListView::WindowProc(message, wParam, lParam);
}

void CListViewFunction::OnHeaderItemChanged(NMHDR* pNMHDR)
{
	if (g_bSyncingColumnWidth)
		return;
	g_bSyncingColumnWidth = TRUE;
	CDocDepends* pDoc = GetDoc();
	CListViewFunction* pOther = NULL;
	if (pDoc)
	{
		if (m_nType)
			pOther = pDoc->m_pImportsView;
		else
			pOther = pDoc->m_pExportsView;
	}
	if (pOther)
	{
		int nCol = ((HD_NOTIFY*)pNMHDR)->iItem;
		int nWidth = (int)SendMessage(LVM_GETCOLUMNWIDTH, nCol, 0);
		pOther->SendMessage(LVM_SETCOLUMNWIDTH, nCol, (LPARAM)(WORD)nWidth);
	}
	g_bSyncingColumnWidth = FALSE;
}

void CListViewFunction::SetModule(Module* pModule)
{
	CDocDepends* pDoc = GetDoc();
	if (!pDoc)
		return;
	if (pModule == pDoc->m_pCurrentModule)
		return;

	int nMaxOrdinal = 0;
	int nMaxHint = 0;
	int nImports = 0;
	int nExports = 0;
	if (pModule)
	{
		for (Function* pImp = pModule->pImports; pImp; pImp = pImp->pNext)
		{
			if (pImp->ordinal > nMaxOrdinal)
				nMaxOrdinal = pImp->ordinal;
			if (pImp->hint > nMaxHint)
				nMaxHint = pImp->hint;
			++nImports;
		}
		for (Function* pExp = pModule->pData->pExports; pExp; pExp = pExp->pNext)
		{
			if (pExp->ordinal > nMaxOrdinal)
				nMaxOrdinal = pExp->ordinal;
			if (pExp->hint > nMaxHint)
				nMaxHint = pExp->hint;
			++nExports;
		}
		char szBuf[32];
		pDoc->m_nMaxOrdinalDigits = sprintf(szBuf, "%u", nMaxOrdinal);
		pDoc->m_nMaxHintDigits = sprintf(szBuf, "%u", nMaxHint);
	}
	else
	{
		pDoc->m_nMaxOrdinalDigits = 0;
		pDoc->m_nMaxHintDigits = 0;
	}
	pDoc->m_nImportCount = nImports;
	pDoc->m_nExportCount = nExports;

	int nArrowWidth = (int)SendMessage(LVM_GETSTRINGWIDTH, 0, (LPARAM)" ^");
	for (int i = 0; i < 4; ++i)
	{
		int nWidth = (int)SendMessage(LVM_GETSTRINGWIDTH, 0,
			(LPARAM)g_aszFunctionColumns[i]);
		pDoc->m_anColumnWidth[i] = nWidth + nArrowWidth + 16;
	}
	pDoc->m_pCurrentModule = pModule;
}

void CListViewFunction::SetColumnWidths()
{
	CDocDepends* pDoc = GetDoc();
	if (!pDoc)
		return;
	for (int i = 0; i < 4; ++i)
		SendMessage(LVM_SETCOLUMNWIDTH, i, (LPARAM)(WORD)pDoc->m_anColumnWidth[i]);
}

char* CListViewFunction::FormatOrdinal(Function* pFunc, char* szDest)
{
	int v = pFunc->ordinal;
	if (v >= 0)
	{
		CDocDepends* pDoc = GetDoc();
		int nLen = sprintf(szDest, "%d", v);
		int nSpaces = 2 * (pDoc->m_nMaxOrdinalDigits - nLen) + 1;
		if (nSpaces < 0)
			nSpaces = 0;
		memset(szDest, ' ', nSpaces);
		sprintf(&szDest[nSpaces], "%d  (0x%04X)", v, v);
		return szDest;
	}
	return " N/A";
}

char* CListViewFunction::FormatHint(Function* pFunc, char* szDest)
{
	int v = pFunc->hint;
	if (v >= 0)
	{
		CDocDepends* pDoc = GetDoc();
		int nLen = sprintf(szDest, "%d", v);
		int nSpaces = 2 * (pDoc->m_nMaxHintDigits - nLen);
		if (nSpaces < 0)
			nSpaces = 0;
		memset(szDest, ' ', nSpaces);
		sprintf(&szDest[nSpaces], "%d  (0x%04X)", v, v);
		return szDest;
	}
	return "N/A";
}

const char* CListViewFunction::FormatName(Function* pFunc)
{
	if (pFunc->szName[0])
		return pFunc->szName;
	return "N/A";
}

char* CListViewFunction::FormatEntryPoint(Function* pFunc, char* szDest)
{
	if (m_nType || pFunc->address != (DWORD)-1)
	{
		if (!m_nType || pFunc->u.pszForwarder == NULL)
		{
			sprintf(szDest, "0x%08X", pFunc->address);
			return szDest;
		}
		return pFunc->u.pszForwarder;
	}
	return "Not Bound";
}

void CListViewFunction::PopulateList()
{
	CDocDepends* pDoc = GetDoc();
	if (!pDoc)
		return;
	GetListCtrl().DeleteAllItems();
	int nItemCount = m_nType ? pDoc->m_nExportCount : pDoc->m_nImportCount;
	SendMessage(LVM_SETITEMCOUNT, nItemCount, 0);
	if (!pDoc->m_pCurrentModule)
		return;
	Function* pFunc = m_nType ? pDoc->m_pCurrentModule->pData->pExports
		: pDoc->m_pCurrentModule->pImports;

	HDC hDC = ::GetDC(m_hWnd);
	CDC* pDC = CDC::FromHandle(hDC);
	CFont* pOldFont = pDC->SelectObject(GetFont());
	int nLastItem = -1;
	while (pFunc)
	{
		int nImage;
		if (m_nType)
			nImage = (pFunc->u.pszForwarder != NULL) + 2;
		else
			nImage = (pFunc->u.pResolvedExport == NULL);
		int nIndex = GetListCtrl().InsertItem(LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM,
			++nLastItem, (LPCTSTR)-1, 0, 0, nImage, (LPARAM)pFunc);
		nLastItem = nIndex;
		char szBuf[256];
		for (int nSub = 0; nSub < 4; ++nSub)
		{
			const char* pszText;
			int nExtra;
			switch (nSub)
			{
			case 0:
				pszText = FormatOrdinal(pFunc, szBuf);
				nExtra = 22;
				break;
			case 1:
				pszText = FormatHint(pFunc, szBuf);
				nExtra = 14;
				break;
			case 2:
				pszText = FormatName(pFunc);
				nExtra = 14;
				break;
			default:
				pszText = FormatEntryPoint(pFunc, szBuf);
				nExtra = 14;
				break;
			}
			SIZE sz;
			GetTextExtentPointA(pDC->m_hDC, pszText, strlen(pszText), &sz);
			int nWidth = sz.cx + nExtra;
			if (nWidth > pDoc->m_anColumnWidth[nSub])
				pDoc->m_anColumnWidth[nSub] = nWidth;
		}
		pFunc = pFunc->pNext;
	}
	pDC->SelectObject(pOldFont);
	::ReleaseDC(m_hWnd, hDC);
	SetSortColumn(-1);
}

int CListViewFunction::CompareItems(Function* p1, Function* p2)
{
	int result = 0;
	if (m_nSortColumn == 0)
		result = p1->ordinal - p2->ordinal;
	else if (m_nSortColumn == 1)
		result = p1->hint - p2->hint;
	else if (m_nSortColumn == 2)
		result = stricmp(p1->szName, p2->szName);
	else if (m_nSortColumn == 3)
	{
		if (m_nType == 0)
		{
			result = (int)(p1->address - p2->address);
		}
		else
		{
			char* f1 = p1->u.pszForwarder;
			char* f2 = p2->u.pszForwarder;
			if (f1)
			{
				if (f2)
					result = stricmp(f1, f2);
				else
					result = 1;
			}
			else if (f2)
				result = -1;
			else
				result = (int)(p1->address - p2->address);
		}
	}
	if (result == 0)
		result = p1->hint - p2->hint;
	return result;
}

int CALLBACK CListViewFunction::CompareProc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	return ((CListViewFunction*)lParamSort)->CompareItems(
		(Function*)lParam1, (Function*)lParam2);
}

void CListViewFunction::SetSortColumn(int nCol)
{
	if (nCol == -1)
	{
		SendMessage(LVM_SORTITEMS, (WPARAM)this,
			(LPARAM)(int (CALLBACK *)(LPARAM, LPARAM, LPARAM))CListViewFunction::CompareProc);
		return;
	}
	if (m_nSortColumn == nCol)
		return;
	LV_COLUMN lvc;
	memset(&lvc, 0, sizeof(lvc));
	if (m_nSortColumn >= 0)
	{
		lvc.mask = LVCF_TEXT;
		lvc.pszText = (LPSTR)g_aszFunctionColumns[m_nSortColumn];
		SendMessage(LVM_SETCOLUMN, m_nSortColumn, (LPARAM)&lvc);
	}
	m_nSortColumn = nCol;
	char szBuf[64];
	strcpy(szBuf, g_aszFunctionColumns[nCol]);
	strcat(szBuf, " ^");
	memset(&lvc, 0, sizeof(lvc));
	lvc.mask = LVCF_TEXT;
	lvc.pszText = szBuf;
	SendMessage(LVM_SETCOLUMN, nCol, (LPARAM)&lvc);
	SendMessage(LVM_SORTITEMS, (WPARAM)this,
		(LPARAM)(int (CALLBACK *)(LPARAM, LPARAM, LPARAM))CListViewFunction::CompareProc);
}

void CListViewFunction::OnGetDispInfo(NMHDR* pNMHDR, LRESULT* pResult)
{
	LV_DISPINFO* pDispInfo = (LV_DISPINFO*)pNMHDR;
	if (pDispInfo->item.iItem >= 0 && pDispInfo->item.lParam &&
		(pDispInfo->item.mask & LVIF_TEXT) && pDispInfo->item.pszText)
	{
		Function* pFunc = (Function*)pDispInfo->item.lParam;
		switch (pDispInfo->item.iSubItem)
		{
		case 0:
			FormatOrdinal(pFunc, pDispInfo->item.pszText);
			break;
		case 1:
			FormatHint(pFunc, pDispInfo->item.pszText);
			break;
		case 2:
			strcpy(pDispInfo->item.pszText, FormatName(pFunc));
			break;
		case 3:
			{
				char* p = FormatEntryPoint(pFunc, pDispInfo->item.pszText);
				if (p != pDispInfo->item.pszText)
					strcpy(pDispInfo->item.pszText, p);
			}
			break;
		}
	}
	*pResult = 0;
}

void CListViewFunction::OnColumnClick(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_LISTVIEW* pNMLV = (NM_LISTVIEW*)pNMHDR;
	SetSortColumn(pNMLV->iSubItem);
	*pResult = 0;
}

void CListViewFunction::OnDividerDblClick(NMHDR* pNMHDR, LRESULT* pResult)
{
	HD_NOTIFY* pNMH = (HD_NOTIFY*)pNMHDR;
	CDocDepends* pDoc = GetDoc();
	if (pDoc && pNMH->iItem >= 0 && pNMH->iItem < 4)
	{
		SendMessage(LVM_SETCOLUMNWIDTH, pNMH->iItem,
			(LPARAM)(WORD)pDoc->m_anColumnWidth[pNMH->iItem]);
	}
	*pResult = 1;
}

void CListViewFunction::OnRClick(NMHDR* pNMHDR, LRESULT* pResult)
{
	if (g_pMainFrame)
		g_pMainFrame->ShowContextMenu(1);
	*pResult = 0;
}

void CListViewFunction::OnEditCopy()
{
	CString str;
	int nCount = 0;
	int nItem = -1;
	while ((nItem = (int)SendMessage(LVM_GETNEXTITEM, nItem, LVNI_SELECTED)) != -1)
	{
		Function* pFunc = (Function*)GetListCtrl().GetItemData(nItem);
		if (nCount++)
			str += "\r\n";
		if (pFunc->szName[0])
		{
			str += pFunc->szName;
		}
		else if (pFunc->ordinal >= 0)
		{
			char szBuf[64];
			sprintf(szBuf, "%u (0x%04X)", pFunc->ordinal, pFunc->ordinal);
			str += szBuf;
		}
	}
	if (nCount > 1)
		str += "\r\n";
	if (g_pMainFrame)
		g_pMainFrame->CopyToClipboard(str);
}

void CListViewFunction::OnUpdateEditCopy(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(SendMessage(LVM_GETSELECTEDCOUNT, 0, 0) > 0);
}

void CListViewFunction::OnUpdateSelection(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(SendMessage(LVM_GETSELECTEDCOUNT, 0, 0) > 0);
}

void CListViewFunction::OnUpdateModuleCommands(CCmdUI* pCmdUI)
{
	CDocDepends* pDoc = GetDoc();
	pCmdUI->Enable(pDoc && pDoc->m_pCurrentModule != NULL);
}

void CListViewFunction::OnSelectAll()
{
	int nCount = (int)SendMessage(LVM_GETITEMCOUNT, 0, 0);
	for (int i = nCount - 1; i >= 0; --i)
		GetListCtrl().SetItem(i, 0, LVIF_STATE, NULL, 0, LVIS_SELECTED, LVIS_SELECTED, 0);
}

void CListViewFunction::OnExternalViewer()
{
	CDocDepends* pDoc = GetDoc();
	if (!pDoc || !pDoc->m_pCurrentModule || !theApp.m_pDlgViewer)
		return;
	theApp.m_pDlgViewer->ViewFile(pDoc->m_pCurrentModule->pData->szPath);
}

void CListViewFunction::OnProperties()
{
	CDocDepends* pDoc = GetDoc();
	if (pDoc && pDoc->m_pCurrentModule)
		pDoc->ShowProperties(pDoc->m_pCurrentModule);
}

/////////////////////////////////////////////////////////////////////////////
// CListViewImports

CListViewImports::CListViewImports()
	: CListViewFunction(0)
{
}

CListViewImports::~CListViewImports()
{
}

BEGIN_MESSAGE_MAP(CListViewImports, CListViewFunction)
	//{{AFX_MSG_MAP(CListViewImports)
	ON_COMMAND(ID_NEXT_PANE, OnNextPane)
	ON_COMMAND(ID_PREV_PANE, OnPrevPane)
	ON_MESSAGE(0x0366, OnHelpHitTest)
	ON_MESSAGE(0x0365, OnCommandHelp)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

void CListViewImports::OnNextPane()
{
	CDocDepends* pDoc = GetDoc();
	CFrameWnd* pFrame = GetParentFrame();
	if (pDoc && pFrame && pDoc->m_pExportsView)
		pFrame->SetActiveView(pDoc->m_pExportsView, TRUE);
}

void CListViewImports::OnPrevPane()
{
	CDocDepends* pDoc = GetDoc();
	CFrameWnd* pFrame = GetParentFrame();
	if (pDoc && pFrame && pDoc->m_pTreeView)
		pFrame->SetActiveView(pDoc->m_pTreeView, TRUE);
}

LRESULT CListViewImports::OnHelpHitTest(WPARAM, LPARAM)
{
	return 0x20067;
}

LRESULT CListViewImports::OnCommandHelp(WPARAM, LPARAM)
{
	AfxGetApp()->WinHelp(0x20067, HELP_CONTEXT);
	return 1;
}

/////////////////////////////////////////////////////////////////////////////
// CListViewExports

CListViewExports::CListViewExports()
	: CListViewFunction(1)
{
}

CListViewExports::~CListViewExports()
{
}

BEGIN_MESSAGE_MAP(CListViewExports, CListViewFunction)
	//{{AFX_MSG_MAP(CListViewExports)
	ON_COMMAND(ID_NEXT_PANE, OnNextPane)
	ON_COMMAND(ID_PREV_PANE, OnPrevPane)
	ON_MESSAGE(0x0366, OnHelpHitTest)
	ON_MESSAGE(0x0365, OnCommandHelp)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

void CListViewExports::OnNextPane()
{
	CDocDepends* pDoc = GetDoc();
	CFrameWnd* pFrame = GetParentFrame();
	if (pDoc && pFrame && pDoc->m_pModulesView)
		pFrame->SetActiveView(pDoc->m_pModulesView, TRUE);
}

void CListViewExports::OnPrevPane()
{
	CDocDepends* pDoc = GetDoc();
	CFrameWnd* pFrame = GetParentFrame();
	if (pDoc && pFrame && pDoc->m_pImportsView)
		pFrame->SetActiveView(pDoc->m_pImportsView, TRUE);
}

LRESULT CListViewExports::OnHelpHitTest(WPARAM, LPARAM)
{
	return 0x20068;
}

LRESULT CListViewExports::OnCommandHelp(WPARAM, LPARAM)
{
	AfxGetApp()->WinHelp(0x20068, HELP_CONTEXT);
	return 1;
}
