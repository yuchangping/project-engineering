
// stereo_3d_priView.h : interface of the Cstereo_3d_priView class
//

#pragma once


class Cstereo_3d_priView : public CView
{
protected: // create from serialization only
	Cstereo_3d_priView();
	DECLARE_DYNCREATE(Cstereo_3d_priView)

// Attributes
public:
	Cstereo_3d_priDoc* GetDocument() const;
	CMyLibOpenGL m_opengl;
	GLdouble m_xrot;
	GLdouble m_yrot;
	GLdouble m_zrot;
	GLdouble m_posLeftEye;
	GLdouble m_posRightEye;
	GLdouble m_disPanToEye;
	float m_xdis;
	float m_ydis;
	CPoint m_originalPoint;//原始鼠标坐标
// Operations
public:

// Overrides
public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// Implementation
public:
	virtual ~Cstereo_3d_priView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	afx_msg void OnFilePrintPreview();
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
};

#ifndef _DEBUG  // debug version in stereo_3d_priView.cpp
inline Cstereo_3d_priDoc* Cstereo_3d_priView::GetDocument() const
   { return reinterpret_cast<Cstereo_3d_priDoc*>(m_pDocument); }
#endif

