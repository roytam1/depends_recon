// ListViewModules.cpp : implementation of the CListViewModules class
//

#include "stdafx.h"
#include "depends_recon.h"
#include "ListViewModules.h"
#include "DlgViewer.h"
#include "MainFrm.h"
#include "ListViewFunction.h"
#include "TreeViewModules.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static const char* g_aszModuleColumns[14] =
{
	"Module", "Time Stamp", "Size", "Attributes", "Machine", "Subsystem",
	"Debug", "Base", "File Ver", "Product Ver", "Image Ver", "Linker Ver",
	"OS Ver", "Subsystem Ver"
};

IMPLEMENT_DYNCREATE(CListViewModules, CListView)

BEGIN_MESSAGE_MAP(CListViewModules, CListView)
	//{{AFX_MSG_MAP(CListViewModules)
	ON_NOTIFY_REFLECT(LVN_COLUMNCLICK, OnColumnClick)
	ON_NOTIFY(HDN_DIVIDERDBLCLICKA, 0, OnDividerDblClick)
	ON_NOTIFY(HDN_DIVIDERDBLCLICKW, 0, OnDividerDblClick)
	ON_NOTIFY_REFLECT(NM_RCLICK, OnRClick)
	ON_NOTIFY_REFLECT(NM_DBLCLK, OnDblClk)
	ON_NOTIFY_REFLECT(NM_RETURN, OnReturn)
	ON_WM_SETFOCUS()
	ON_WM_KILLFOCUS()
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, OnUpdateSelection)
	ON_COMMAND(ID_EDIT_COPY, OnEditCopy)
	ON_COMMAND(ID_EDIT_SELECT_ALL, OnSelectAll)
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
// CListViewModules

CListViewModules::CListViewModules()
	: CListView()
{
	m_bFocus = FALSE;
	m_nSortColumn = -1;
}

CListViewModules::~CListViewModules()
{
}

BOOL CListViewModules::PreCreateWindow(CREATESTRUCT& cs)
{
	cs.style |= LVS_REPORT | LVS_OWNERDRAWFIXED | LVS_SHAREIMAGELISTS;
	return CListView::PreCreateWindow(cs);
}

void CListViewModules::OnInitialUpdate()
{
	SendMessage(LVM_SETIMAGELIST, LVSIL_SMALL,
		(LPARAM)(HIMAGELIST)theApp.m_imlModules);
	for (int i = 0; i < 14; ++i)
		GetListCtrl().InsertColumn(i, g_aszModuleColumns[i], 0, -1, -1);
	SetSortColumn(0);
	PopulateModules();
}

LRESULT CListViewModules::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_NOTIFY && lParam)
	{
		NMHDR* pNMHDR = (NMHDR*)lParam;
		if (pNMHDR->code == HDN_ITEMCHANGEDA ||
			pNMHDR->code == HDN_ITEMCHANGEDW)
		{
			InvalidateErrorItems();
		}
	}
	return CListView::WindowProc(message, wParam, lParam);
}

void CListViewModules::PopulateModules()
{
	CDocDepends* pDoc = GetDoc();
	AddModule(pDoc ? pDoc->m_pRootModule : NULL);
	for (int i = 0; i < 14; ++i)
		UpdateColumnWidth(i);
	SetSortColumn(-1);
}

void CListViewModules::OnViewFullPathChanged()
{
	UpdateColumnWidth(0);
	CRect rect;
	GetClientRect(&rect);
	rect.right = (int)SendMessage(LVM_GETCOLUMNWIDTH, 0, 0);
	InvalidateRect(&rect, FALSE);
	if (m_nSortColumn == 0)
		SetSortColumn(-1);
}

int CListViewModules::GetImageIndex(Module* pModule)
{
	ModuleData* pData = pModule->pData;
	if (pData->bMissing)
		return 4;
	if (pData->pszError)
		return 5;
	if (pModule->pResolved)
	{
		if (pModule->bImportError)
			return 3;
	}
	else if (pModule->bImportError)
	{
		return 2;
	}
	return pModule->pResolved ? 1 : 0;
}

void CListViewModules::AddModule(Module* pModule)
{
	if (!pModule)
		return;
	if (!pModule->pResolved)
	{
		int nItem = (int)SendMessage(LVM_GETITEMCOUNT, 0, 0);
		int nImage = GetImageIndex(pModule);
		GetListCtrl().InsertItem(LVIF_IMAGE | LVIF_PARAM, nItem, NULL, 0, 0, nImage,
			(LPARAM)pModule);
	}
	for (Module* p = pModule->pDependents; p; p = p->pNext)
		AddModule(p);
}

void CListViewModules::SetFocusState(BOOL bFocus)
{
	m_bFocus = bFocus;
	RECT rect;
	GetClientRect(&rect);
	int nItem = -1;
	while ((nItem = (int)SendMessage(LVM_GETNEXTITEM, nItem, LVNI_SELECTED)) != -1)
	{
		RECT r;
		GetListCtrl().GetItemRect(nItem, &r, LVIR_BOUNDS);
		InvalidateRect(&r, FALSE);
	}
	nItem = (int)SendMessage(LVM_GETNEXTITEM, -1, LVNI_FOCUSED);
	if (nItem != -1)
	{
		RECT r;
		GetListCtrl().GetItemRect(nItem, &r, LVIR_BOUNDS);
		InvalidateRect(&r, FALSE);
	}
}

void CListViewModules::InvalidateErrorItems()
{
	int nCount = (int)SendMessage(LVM_GETITEMCOUNT, 0, 0);
	for (int i = nCount - 1; i >= 0; --i)
	{
		Module* pModule = (Module*)GetListCtrl().GetItemData(i);
		if (pModule->pData->pszError)
		{
			RECT r;
			GetListCtrl().GetItemRect(i, &r, LVIR_BOUNDS);
			r.left = (int)SendMessage(LVM_GETCOLUMNWIDTH, 0, 0);
			InvalidateRect(&r, FALSE);
		}
	}
}

const char* CListViewModules::GetModuleDisplayName(Module* pModule)
{
	CDocDepends* pDoc = GetDoc();
	if (pDoc && pDoc->m_bViewFullPath)
		return pModule->pData->szPath;
	return pModule->pData->pszFileName;
}

//---------------------------------------------------------------------------
// Column formatting and measuring

char* CListViewModules::FormatTimeStamp(Module* pModule, char* szDest)
{
	DWORD ts = pModule->pData->timeDateStamp;
	int nHour = (ts >> 6) & 0x1F;
	int nHour12 = nHour % 12;
	if (!nHour12)
		nHour12 = 12;
	const char* pszPad = "";
	if (nHour12 < 10)
		pszPad = "  ";
	sprintf(szDest, "%02u/%02u/%02u  %s%u:%02u%c",
		(ts >> 16) & 0xF,
		(unsigned short)ts >> 11,
		(ts >> 20) % 100,
		pszPad, nHour12, ts & 0x3F, nHour < 12 ? 'a' : 'p');
	return szDest;
}

char* CListViewModules::FormatSize(Module* pModule, char* szDest)
{
	DWORD dwSize = pModule->pData->fileSize;
	DWORD adwParts[4] = { 0, 0, 0, 0 };
	int nParts = 0;
	while (dwSize && nParts < 4)
	{
		adwParts[nParts++] = dwSize % 1000;
		dwSize /= 1000;
	}
	switch (nParts)
	{
	case 2:
		sprintf(szDest, "%u,%03u", adwParts[1], adwParts[0]);
		break;
	case 3:
		sprintf(szDest, "%u,%03u,%03u", adwParts[2], adwParts[1], adwParts[0]);
		break;
	case 4:
		sprintf(szDest, "%u,%03u,%03u,%03u", adwParts[3], adwParts[2],
			adwParts[1], adwParts[0]);
		break;
	default:
		sprintf(szDest, "%u", adwParts[0]);
		break;
	}
	return szDest;
}

char* CListViewModules::FormatAttributes(Module* pModule, char* szDest)
{
	DWORD dwAttr = pModule->pData->attributes;
	const char* pR = (dwAttr & 1) ? "R" : "";
	const char* pH = (dwAttr & 2) ? "H" : "";
	const char* pS = (dwAttr & 4) ? "S" : "";
	const char* pA = (dwAttr & 0x20) ? "A" : "";
	const char* pC = (((dwAttr >> 8) & 0xFF) & 8) ? "C" : "";
	const char* pD = (dwAttr & 0x10) ? "D" : "";
	const char* pT = (((dwAttr >> 8) & 0xFF) & 1) ? "T" : "";
	const char* pO = (((dwAttr >> 8) & 0xFF) & 0x10) ? "O" : "";
	sprintf(szDest, "%s%s%s%s%s%s%s%s", pR, pH, pS, pA, pC, pD, pT, pO);
	return szDest;
}

const char* CListViewModules::FormatMachineName(DWORD dwMachine)
{
	switch (dwMachine)
	{
	case 0x14C: return "Intel x86";
	case 0x162: return "MIPS R3000";
	case 0x166: return "MIPS R4000";
	case 0x168: return "MIPS R10000";
	case 0x184: return "DEC Alpha AXP";
	case 0x1A2: return "Hitachi SH-3";
	case 0x1C4: return "ARM";
	case 0x1F0: return "PowerPC";
	case 0x200: return "IA64";
	case 0x284: return "DEC Alpha AXP64";
	case 0x8664: return "AMD64";
	case 0xAA64: return "ARM64";
	default: return "Unknown";
	}
}

const char* CListViewModules::FormatMachine(Module* pModule)
{
	return FormatMachineName(pModule->pData->machine);
}

const char* CListViewModules::FormatSubsystem(Module* pModule)
{
	switch (pModule->pData->subsystem)
	{
	case 1: return "Native";
	case 2: return "Win32 GUI";
	case 3: return "Win32 console";
	case 5: return "OS/2 console";
	case 7: return "Posix console";
	case 8: return "8 subsystem";
	default: return "Unknown";
	}
}

const char* CListViewModules::FormatDebug(Module* pModule)
{
	return pModule->pData->debugInfo ? "Yes" : "No";
}

char* CListViewModules::FormatBase(Module* pModule, char* szDest)
{
	if (pModule->imageBaseHigh)
	{
		sprintf(szDest, "0x%08X%08X", pModule->imageBaseHigh,
			pModule->pData->imageBase);
	}
	else
	{
		sprintf(szDest, "0x%08X", pModule->pData->imageBase);
	}
	return szDest;
}

char* CListViewModules::FormatVersion2(DWORD dwVer, char* szDest)
{
	sprintf(szDest, "%u.%u", dwVer >> 16, (unsigned short)dwVer);
	return szDest;
}

char* CListViewModules::FormatVersion4(DWORD dwMS, DWORD dwLS, char* szDest)
{
	sprintf(szDest, "%u.%u.%u.%u",
		dwMS >> 16, (unsigned short)dwMS,
		dwLS >> 16, (unsigned short)dwLS);
	return szDest;
}

int CListViewModules::MeasureTimeStamp(Module* pModule)
{
	char szBuf[64];
	FormatTimeStamp(pModule, szBuf);
	return (int)SendMessage(LVM_GETSTRINGWIDTH, 0, (LPARAM)szBuf);
}

int CListViewModules::MeasureSize(Module* pModule)
{
	char szBuf[64];
	FormatSize(pModule, szBuf);
	return (int)SendMessage(LVM_GETSTRINGWIDTH, 0, (LPARAM)szBuf);
}

int CListViewModules::MeasureAttributes(Module* pModule)
{
	char szBuf[64];
	FormatAttributes(pModule, szBuf);
	return (int)SendMessage(LVM_GETSTRINGWIDTH, 0, (LPARAM)szBuf);
}

int CListViewModules::MeasureMachine(Module* pModule)
{
	return (int)SendMessage(LVM_GETSTRINGWIDTH, 0,
		(LPARAM)FormatMachine(pModule));
}

int CListViewModules::MeasureSubsystem(Module* pModule)
{
	return (int)SendMessage(LVM_GETSTRINGWIDTH, 0,
		(LPARAM)FormatSubsystem(pModule));
}

int CListViewModules::MeasureDebug(Module* pModule)
{
	return (int)SendMessage(LVM_GETSTRINGWIDTH, 0,
		(LPARAM)FormatDebug(pModule));
}

int CListViewModules::MeasureBase(Module* pModule)
{
	char szBuf[64];
	FormatBase(pModule, szBuf);
	HDC hDC = ::GetDC(m_hWnd);
	HGDIOBJ hOld = ::SelectObject(hDC, GetStockObject(ANSI_FIXED_FONT));
	SIZE sz;
	GetTextExtentPointA(hDC, szBuf, strlen(szBuf), &sz);
	::SelectObject(hDC, hOld);
	::ReleaseDC(m_hWnd, hDC);
	return sz.cx;
}

int CListViewModules::MeasureVersion2(Module* pModule, int nOffset)
{
	char szBuf[64];
	DWORD dwVer = *(DWORD*)((BYTE*)pModule->pData + nOffset);
	FormatVersion2(dwVer, szBuf);
	return (int)SendMessage(LVM_GETSTRINGWIDTH, 0, (LPARAM)szBuf);
}

int CListViewModules::MeasureVersion4(Module* pModule, int nMS, int nLS)
{
	char szBuf[64];
	DWORD dwMS = *(DWORD*)((BYTE*)pModule->pData + nMS);
	DWORD dwLS = *(DWORD*)((BYTE*)pModule->pData + nLS);
	FormatVersion4(dwMS, dwLS, szBuf);
	return (int)SendMessage(LVM_GETSTRINGWIDTH, 0, (LPARAM)szBuf);
}

int CListViewModules::MeasureModule(Module* pModule)
{
	return (int)SendMessage(LVM_GETSTRINGWIDTH, 0,
		(LPARAM)GetModuleDisplayName(pModule)) + 20;
}

int CListViewModules::MeasureCell(int nCol, Module* pModule)
{
	switch (nCol)
	{
	case 0: return MeasureModule(pModule);
	case 1: return MeasureTimeStamp(pModule);
	case 2: return MeasureSize(pModule);
	case 3: return MeasureAttributes(pModule);
	case 4: return MeasureMachine(pModule);
	case 5: return MeasureSubsystem(pModule);
	case 6: return MeasureDebug(pModule);
	case 7: return MeasureBase(pModule);
	case 8: return MeasureVersion4(pModule, 44, 48);
	case 9: return MeasureVersion4(pModule, 52, 56);
	case 10: return MeasureVersion2(pModule, 28);
	case 11: return MeasureVersion2(pModule, 32);
	case 12: return MeasureVersion2(pModule, 36);
	case 13: return MeasureVersion2(pModule, 40);
	}
	return 0;
}

int CListViewModules::UpdateColumnWidth(int nCol)
{
	int nMax = (int)SendMessage(LVM_GETSTRINGWIDTH, 0,
		(LPARAM)g_aszModuleColumns[nCol]) +
		(int)SendMessage(LVM_GETSTRINGWIDTH, 0, (LPARAM)" ^") + 16;
	int nCount = (int)SendMessage(LVM_GETITEMCOUNT, 0, 0);
	for (int i = nCount - 1; i >= 0; --i)
	{
		Module* pModule = (Module*)GetListCtrl().GetItemData(i);
		int nWidth = MeasureCell(nCol, pModule) + 10;
		if (nWidth > nMax)
			nMax = nWidth;
	}
	SendMessage(LVM_SETCOLUMNWIDTH, nCol, (LPARAM)(WORD)nMax);
	return nMax;
}

//---------------------------------------------------------------------------
// Drawing helpers

void CListViewModules::DrawModule(Module* pModule, CDC* pDC, LPRECT lpRect)
{
	const char* psz = GetModuleDisplayName(pModule);
	pDC->ExtTextOut(lpRect->left, lpRect->top + 1, ETO_CLIPPED, lpRect,
		psz, strlen(psz), NULL);
}

void CListViewModules::DrawTimeStamp(Module* pModule, CDC* pDC, LPRECT lpRect)
{
	char szBuf[64];
	FormatTimeStamp(pModule, szBuf);
	pDC->ExtTextOut(lpRect->left, lpRect->top + 1, ETO_CLIPPED, lpRect,
		szBuf, strlen(szBuf), NULL);
}

void CListViewModules::DrawSize(Module* pModule, CDC* pDC, LPRECT lpRect)
{
	char szBuf[64];
	FormatSize(pModule, szBuf);
	UINT nOld = ::GetTextAlign(pDC->GetSafeHdc());
	pDC->SetTextAlign(nOld | TA_RIGHT);
	pDC->ExtTextOut(lpRect->right, lpRect->top + 1, ETO_CLIPPED, lpRect,
		szBuf, strlen(szBuf), NULL);
	pDC->SetTextAlign(nOld);
}

void CListViewModules::DrawAttributes(Module* pModule, CDC* pDC, LPRECT lpRect)
{
	char szBuf[64];
	FormatAttributes(pModule, szBuf);
	pDC->ExtTextOut(lpRect->left, lpRect->top + 1, ETO_CLIPPED, lpRect,
		szBuf, strlen(szBuf), NULL);
}

void CListViewModules::DrawMachine(Module* pModule, CDC* pDC, LPRECT lpRect)
{
	const char* psz = FormatMachine(pModule);
	pDC->ExtTextOut(lpRect->left, lpRect->top + 1, ETO_CLIPPED, lpRect,
		psz, strlen(psz), NULL);
}

void CListViewModules::DrawSubsystem(Module* pModule, CDC* pDC, LPRECT lpRect)
{
	const char* psz = FormatSubsystem(pModule);
	pDC->ExtTextOut(lpRect->left, lpRect->top + 1, ETO_CLIPPED, lpRect,
		psz, strlen(psz), NULL);
}

void CListViewModules::DrawDebug(Module* pModule, CDC* pDC, LPRECT lpRect)
{
	const char* psz = FormatDebug(pModule);
	pDC->ExtTextOut(lpRect->left, lpRect->top + 1, ETO_CLIPPED, lpRect,
		psz, strlen(psz), NULL);
}

void CListViewModules::DrawBase(Module* pModule, CDC* pDC, LPRECT lpRect)
{
	char szBuf[64];
	FormatBase(pModule, szBuf);
	HGDIOBJ hOld = ::SelectObject(pDC->GetSafeHdc(),
		GetStockObject(ANSI_FIXED_FONT));
	pDC->ExtTextOut(lpRect->left, lpRect->top + 1, ETO_CLIPPED, lpRect,
		szBuf, strlen(szBuf), NULL);
	::SelectObject(pDC->GetSafeHdc(), hOld);
}

void CListViewModules::DrawVersion2(Module* pModule, CDC* pDC, LPRECT lpRect,
	int nOffset)
{
	char szBuf[64];
	DWORD dwVer = *(DWORD*)((BYTE*)pModule->pData + nOffset);
	FormatVersion2(dwVer, szBuf);
	pDC->ExtTextOut(lpRect->left, lpRect->top + 1, ETO_CLIPPED, lpRect,
		szBuf, strlen(szBuf), NULL);
}

void CListViewModules::DrawVersion4(Module* pModule, CDC* pDC, LPRECT lpRect,
	int nMS, int nLS)
{
	char szBuf[64];
	DWORD dwMS = *(DWORD*)((BYTE*)pModule->pData + nMS);
	DWORD dwLS = *(DWORD*)((BYTE*)pModule->pData + nLS);
	FormatVersion4(dwMS, dwLS, szBuf);
	pDC->ExtTextOut(lpRect->left, lpRect->top + 1, ETO_CLIPPED, lpRect,
		szBuf, strlen(szBuf), NULL);
}

void CListViewModules::DrawCell(int nCol, Module* pModule, CDC* pDC, LPRECT lpRect)
{
	switch (nCol)
	{
	case 0: DrawModule(pModule, pDC, lpRect); break;
	case 1: DrawTimeStamp(pModule, pDC, lpRect); break;
	case 2: DrawSize(pModule, pDC, lpRect); break;
	case 3: DrawAttributes(pModule, pDC, lpRect); break;
	case 4: DrawMachine(pModule, pDC, lpRect); break;
	case 5: DrawSubsystem(pModule, pDC, lpRect); break;
	case 6: DrawDebug(pModule, pDC, lpRect); break;
	case 7: DrawBase(pModule, pDC, lpRect); break;
	case 8: DrawVersion4(pModule, pDC, lpRect, 44, 48); break;
	case 9: DrawVersion4(pModule, pDC, lpRect, 52, 56); break;
	case 10: DrawVersion2(pModule, pDC, lpRect, 28); break;
	case 11: DrawVersion2(pModule, pDC, lpRect, 32); break;
	case 12: DrawVersion2(pModule, pDC, lpRect, 36); break;
	case 13: DrawVersion2(pModule, pDC, lpRect, 40); break;
	}
}

void CListViewModules::DrawItem(LPDRAWITEMSTRUCT lpDIS)
{
	if (!lpDIS->itemData)
		return;
	CDC* pDC = CDC::FromHandle(lpDIS->hDC);
	pDC->SetTextAlign(0);
	Module* pModule = (Module*)lpDIS->itemData;
	int nIconWidth = (int)SendMessage(LVM_GETCOLUMNWIDTH, 0, 0);
	if (nIconWidth > 20)
		nIconWidth = 20;
	CRect rcDst = lpDIS->rcItem;
	pDC->SetBkColor(GetSysColor(COLOR_WINDOW));
	pDC->SetTextColor(GetSysColor(pModule->pData->pszError ?
		COLOR_GRAYTEXT : COLOR_WINDOWTEXT));
	rcDst.right = rcDst.left + nIconWidth;
	pDC->ExtTextOut(rcDst.left, rcDst.top, ETO_OPAQUE, &rcDst, "", 0, NULL);

	UINT fStyle = ILD_TRANSPARENT;
	if (m_bFocus && (lpDIS->itemState & ODS_SELECTED))
		fStyle = ILD_SELECTED;
	ImageList_Draw((HIMAGELIST)theApp.m_imlModules, GetImageIndex(pModule),
		pDC->GetSafeHdc(), rcDst.left + 2, rcDst.top, fStyle);

	if (m_bFocus && (lpDIS->itemState & ODS_SELECTED))
	{
		pDC->SetBkColor(GetSysColor(COLOR_HIGHLIGHT));
		pDC->SetTextColor(GetSysColor(COLOR_HIGHLIGHTTEXT));
	}

	LONG nOldRight = rcDst.right;
	rcDst.right = lpDIS->rcItem.right;
	rcDst.left = nOldRight;
	pDC->ExtTextOut(rcDst.left, rcDst.top, ETO_OPAQUE, &rcDst, "", 0, NULL);

	if (pModule->pData->pszError)
	{
		LONG nStart = rcDst.left;
		int nCol0Width = (int)SendMessage(LVM_GETCOLUMNWIDTH, 0, 0);
		rcDst.left = nStart + 5;
		int nCol0Right = nCol0Width - nIconWidth + nStart;
		rcDst.right = nCol0Right - 5;
		DrawModule(pModule, pDC, &rcDst);
		pDC->MoveTo(rcDst.right + 4, rcDst.top);
		pDC->LineTo(rcDst.right + 4, rcDst.bottom);

		UINT uTotal = 0;
		for (int i = 1; i < 14; ++i)
			uTotal += (int)SendMessage(LVM_GETCOLUMNWIDTH, i, 0);
		rcDst.left = nCol0Right + 5;
		rcDst.right = uTotal + nCol0Right - 5;
		const char* pszError = pModule->pData->pszError;
		pDC->ExtTextOut(nCol0Right + 5, rcDst.top, ETO_CLIPPED, &rcDst,
			pszError, strlen(pszError), NULL);
		pDC->MoveTo(rcDst.right + 4, rcDst.top);
		pDC->LineTo(rcDst.right + 4, rcDst.bottom);
	}
	else
	{
		long nPos = rcDst.left;
		for (int nCol = 0; nCol < 14; ++nCol)
		{
			int nColWidth = (int)SendMessage(LVM_GETCOLUMNWIDTH, nCol, 0);
			long nOldLeft = nPos;
			nPos += nColWidth - (nCol == 0 ? nIconWidth : 0);
			rcDst.right = nPos - 5;
			rcDst.left = nOldLeft + 5;
			DrawCell(nCol, pModule, pDC, &rcDst);
			pDC->MoveTo(rcDst.right + 4, rcDst.top);
			pDC->LineTo(rcDst.right + 4, rcDst.bottom);
		}
	}

	if (m_bFocus && (lpDIS->itemState & ODS_FOCUS))
	{
		rcDst.left = lpDIS->rcItem.left + nIconWidth;
		rcDst.right = lpDIS->rcItem.right;
		DrawFocusRect(pDC->GetSafeHdc(), &rcDst);
	}
}

//---------------------------------------------------------------------------
// Sorting

int CListViewModules::CompareModules(Module* p1, Module* p2)
{
	int nResult = 0;
	ModuleData* d1 = p1->pData;
	ModuleData* d2 = p2->pData;
	switch (m_nSortColumn - 1)
	{
	case 0:
		nResult = (int)(d1->timeDateStamp - d2->timeDateStamp);
		break;
	case 1:
		nResult = (int)(d1->fileSize - d2->fileSize);
		break;
	case 2:
		{
			char b1[64], b2[64];
			nResult = strcmp(FormatAttributes(p1, b1), FormatAttributes(p2, b2));
		}
		break;
	case 3:
		nResult = strcmp(FormatMachine(p1), FormatMachine(p2));
		break;
	case 4:
		nResult = strcmp(FormatSubsystem(p1), FormatSubsystem(p2));
		break;
	case 5:
		nResult = d1->debugInfo - d2->debugInfo;
		break;
	case 6:
		if (p1->imageBaseHigh != p2->imageBaseHigh)
			nResult = (p1->imageBaseHigh < p2->imageBaseHigh) ? -1 : 1;
		else
			nResult = (int)(d1->imageBase - d2->imageBase);
		break;
	case 7:
		nResult = (int)(d1->fileVersionMS - d2->fileVersionMS);
		if (!nResult)
			nResult = (int)(d1->fileVersionLS - d2->fileVersionLS);
		break;
	case 8:
		nResult = (int)(d1->productVersionMS - d2->productVersionMS);
		if (!nResult)
			nResult = (int)(d1->productVersionLS - d2->productVersionLS);
		break;
	case 9:
		nResult = (int)(d1->imageVersion - d2->imageVersion);
		break;
	case 10:
		nResult = (int)(d1->linkerVersion - d2->linkerVersion);
		break;
	case 11:
		nResult = (int)(d1->osVersion - d2->osVersion);
		break;
	case 12:
		nResult = (int)(d1->subsystemVersion - d2->subsystemVersion);
		break;
	default:
		break;
	}
	if (!nResult)
		nResult = strcmp(GetModuleDisplayName(p1), GetModuleDisplayName(p2));
	return nResult;
}

int CALLBACK CListViewModules::CompareProc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	return ((CListViewModules*)lParamSort)->CompareModules(
		(Module*)lParam1, (Module*)lParam2);
}

void CListViewModules::SetSortColumn(int nCol)
{
	if (nCol == -1)
	{
		SendMessage(LVM_SORTITEMS, (WPARAM)this,
			(LPARAM)(int (CALLBACK *)(LPARAM, LPARAM, LPARAM))CListViewModules::CompareProc);
		return;
	}
	if (m_nSortColumn == nCol)
		return;
	LV_COLUMN lvc;
	memset(&lvc, 0, sizeof(lvc));
	if (m_nSortColumn >= 0)
	{
		lvc.mask = LVCF_TEXT;
		lvc.pszText = (LPSTR)g_aszModuleColumns[m_nSortColumn];
		SendMessage(LVM_SETCOLUMN, m_nSortColumn, (LPARAM)&lvc);
	}
	m_nSortColumn = nCol;
	char szBuf[64];
	strcpy(szBuf, g_aszModuleColumns[nCol]);
	strcat(szBuf, " ^");
	memset(&lvc, 0, sizeof(lvc));
	lvc.mask = LVCF_TEXT;
	lvc.pszText = szBuf;
	SendMessage(LVM_SETCOLUMN, nCol, (LPARAM)&lvc);
	SendMessage(LVM_SORTITEMS, (WPARAM)this,
		(LPARAM)(int (CALLBACK *)(LPARAM, LPARAM, LPARAM))CListViewModules::CompareProc);
}

//---------------------------------------------------------------------------
// Message handlers

void CListViewModules::OnColumnClick(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_LISTVIEW* pNMLV = (NM_LISTVIEW*)pNMHDR;
	SetSortColumn(pNMLV->iSubItem);
	*pResult = 0;
}

void CListViewModules::OnDividerDblClick(NMHDR* pNMHDR, LRESULT* pResult)
{
	HD_NOTIFY* pNMH = (HD_NOTIFY*)pNMHDR;
	UpdateColumnWidth(pNMH->iItem);
	*pResult = 1;
}

void CListViewModules::OnRClick(NMHDR* pNMHDR, LRESULT* pResult)
{
	if (g_pMainFrame)
		g_pMainFrame->ShowContextMenu(2);
	*pResult = 0;
}

void CListViewModules::ViewSelectedModules()
{
	int nItem = -1;
	while ((nItem = (int)SendMessage(LVM_GETNEXTITEM, nItem, LVNI_SELECTED)) != -1)
	{
		Module* pModule = (Module*)GetListCtrl().GetItemData(nItem);
		if (theApp.m_pDlgViewer)
			theApp.m_pDlgViewer->ViewFile(pModule->pData->szPath);
	}
}

void CListViewModules::OnDblClk(NMHDR* pNMHDR, LRESULT* pResult)
{
	ViewSelectedModules();
	*pResult = 1;
}

void CListViewModules::OnReturn(NMHDR* pNMHDR, LRESULT* pResult)
{
	ViewSelectedModules();
	*pResult = 1;
}

void CListViewModules::OnSetFocus(CWnd* pOldWnd)
{
	SetFocusState(TRUE);
	Default();
}

void CListViewModules::OnKillFocus(CWnd* pNewWnd)
{
	SetFocusState(FALSE);
	Default();
}

void CListViewModules::OnUpdateSelection(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(SendMessage(LVM_GETSELECTEDCOUNT, 0, 0) > 0);
}

void CListViewModules::OnEditCopy()
{
	CString str;
	int nCount = 0;
	int nItem = -1;
	while ((nItem = (int)SendMessage(LVM_GETNEXTITEM, nItem, LVNI_SELECTED)) != -1)
	{
		Module* pModule = (Module*)GetListCtrl().GetItemData(nItem);
		if (nCount++)
			str += "\r\n";
		str += GetModuleDisplayName(pModule);
	}
	if (nCount > 1)
		str += "\r\n";
	if (g_pMainFrame)
		g_pMainFrame->CopyToClipboard(str);
}

void CListViewModules::OnSelectAll()
{
	int nCount = (int)SendMessage(LVM_GETITEMCOUNT, 0, 0);
	for (int i = nCount - 1; i >= 0; --i)
		GetListCtrl().SetItem(i, 0, LVIF_STATE, NULL, 0, LVIS_SELECTED, LVIS_SELECTED, 0);
}

void CListViewModules::OnExternalViewer()
{
	ViewSelectedModules();
}

void CListViewModules::OnProperties()
{
	CDocDepends* pDoc = GetDoc();
	int nItem = -1;
	while ((nItem = (int)SendMessage(LVM_GETNEXTITEM, nItem, LVNI_SELECTED)) != -1)
	{
		Module* pModule = (Module*)GetListCtrl().GetItemData(nItem);
		if (pDoc)
			pDoc->ShowProperties(pModule);
	}
}

void CListViewModules::OnNextPane()
{
	CDocDepends* pDoc = GetDoc();
	CFrameWnd* pFrame = GetParentFrame();
	if (pDoc && pFrame && pDoc->m_pTreeView)
		pFrame->SetActiveView(pDoc->m_pTreeView, TRUE);
}

void CListViewModules::OnPrevPane()
{
	CDocDepends* pDoc = GetDoc();
	CFrameWnd* pFrame = GetParentFrame();
	if (pDoc && pFrame && pDoc->m_pExportsView)
		pFrame->SetActiveView(pDoc->m_pExportsView, TRUE);
}

LRESULT CListViewModules::OnHelpHitTest(WPARAM, LPARAM)
{
	return 0x20066;
}

LRESULT CListViewModules::OnCommandHelp(WPARAM, LPARAM)
{
	AfxGetApp()->WinHelp(0x20066, HELP_CONTEXT);
	return 1;
}
