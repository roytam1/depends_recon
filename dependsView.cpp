// dependsView.cpp : implementation of the CDependsView class
//

#include "stdafx.h"
#include "depends_recon.h"

#include "dependsDoc.h"
#include "dependsView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDependsView

IMPLEMENT_DYNCREATE(CDependsView, CView)

BEGIN_MESSAGE_MAP(CDependsView, CView)
	//{{AFX_MSG_MAP(CDependsView)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDependsView construction/destruction

CDependsView::CDependsView()
{
	// TODO: add construction code here

}

CDependsView::~CDependsView()
{
}

BOOL CDependsView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

/////////////////////////////////////////////////////////////////////////////
// CDependsView drawing

void CDependsView::OnDraw(CDC* pDC)
{
	CDependsDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	// TODO: add draw code for native data here
}

/////////////////////////////////////////////////////////////////////////////
// CDependsView diagnostics

#ifdef _DEBUG
void CDependsView::AssertValid() const
{
	CView::AssertValid();
}

void CDependsView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CDependsDoc* CDependsView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CDependsDoc)));
	return (CDependsDoc*)m_pDocument;
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CDependsView message handlers
