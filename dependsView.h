// dependsView.h : interface of the CDependsView class
//
/////////////////////////////////////////////////////////////////////////////

class CDependsView : public CView
{
protected: // create from serialization only
	CDependsView();
	DECLARE_DYNCREATE(CDependsView)

// Attributes
public:
	CDependsDoc* GetDocument();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDependsView)
	public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	protected:
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CDependsView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CDependsView)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in dependsView.cpp
inline CDependsDoc* CDependsView::GetDocument()
   { return (CDependsDoc*)m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////
