// dependsDoc.cpp : implementation of the CDependsDoc class
//

#include "stdafx.h"
#include "depends_recon.h"

#include "dependsDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDependsDoc

IMPLEMENT_DYNCREATE(CDependsDoc, CDocument)

BEGIN_MESSAGE_MAP(CDependsDoc, CDocument)
	//{{AFX_MSG_MAP(CDependsDoc)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDependsDoc construction/destruction

CDependsDoc::CDependsDoc()
{
	// TODO: add one-time construction code here

}

CDependsDoc::~CDependsDoc()
{
}

BOOL CDependsDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CDependsDoc serialization

void CDependsDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: add storing code here
	}
	else
	{
		// TODO: add loading code here
	}
}

/////////////////////////////////////////////////////////////////////////////
// CDependsDoc diagnostics

#ifdef _DEBUG
void CDependsDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CDependsDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CDependsDoc commands
