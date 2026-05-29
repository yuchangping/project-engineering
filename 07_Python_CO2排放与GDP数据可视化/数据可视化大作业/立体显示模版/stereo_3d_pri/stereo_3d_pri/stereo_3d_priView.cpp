
// stereo_3d_priView.cpp : implementation of the Cstereo_3d_priView class
//

#include "stdafx.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "stereo_3d_pri.h"
#endif

#include "stereo_3d_priDoc.h"
#include "stereo_3d_priView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#define IDTIMER01 1
// Cstereo_3d_priView

IMPLEMENT_DYNCREATE(Cstereo_3d_priView, CView)

BEGIN_MESSAGE_MAP(Cstereo_3d_priView, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &Cstereo_3d_priView::OnFilePrintPreview)
	ON_WM_CONTEXTMENU()
	ON_WM_RBUTTONUP()
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_ERASEBKGND()
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_WM_KEYDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSEWHEEL()
END_MESSAGE_MAP()

// Cstereo_3d_priView construction/destruction

Cstereo_3d_priView::Cstereo_3d_priView()
{
	// TODO: add construction code here
	m_xrot = 0;
	m_yrot = 0;
	m_zrot = 0;
	m_posLeftEye = -0.005;
	m_posRightEye = 0.005;
	m_disPanToEye = -50.0;
	m_xdis = 0;
	m_ydis = 0;
	m_originalPoint.x = -1;
	m_originalPoint.y = -1;
}

Cstereo_3d_priView::~Cstereo_3d_priView()
{
}

BOOL Cstereo_3d_priView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs
	cs.style |= WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
	return CView::PreCreateWindow(cs);
}

// Cstereo_3d_priView drawing

void Cstereo_3d_priView::OnDraw(CDC* pDC)
{
	Cstereo_3d_priDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: add draw code for native data here
	glClearColor(0.0f, 0.0f, 0.0f, 0.5f);

	//画左眼
	glColorMask(GL_TRUE,GL_TRUE,GL_TRUE,GL_TRUE);//清除所有的mask...........................非常重要
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	::glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );
	//视角旋转
	gluLookAt(m_posLeftEye, 0.0, 0.0, 0.0, 0.0, -1.0, 0.0, 1.0, 0.0);
	//移动
	::glTranslatef(0.0, 0.0, m_disPanToEye);
	glTranslatef(m_xdis, 0.0, 0.0);
	glTranslatef(0.0, m_ydis, 0.0);
	//旋转
	glRotatef(m_xrot,1.0f,0.0f,0.0f);
	//glRotatef(m_yrot,0.0f,1.0f,0.0f);
	glRotatef(m_zrot,0.0f,0.0f,1.0f);
	glColorMask(0, 1, 1, 0);
	m_opengl.RenderScene();
	//画右眼
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	//视角旋转
	::gluLookAt(m_posRightEye, 0.0, 0.0, 0.0, 0.0, -1.0, 0.0, 1.0, 0.0);
	//移动
	::glTranslatef(0.0, 0.0, m_disPanToEye);
	glTranslatef(m_xdis, 0.0, 0.0);
	glTranslatef(0.0, m_ydis, 0.0);
	//旋转
	glRotatef(m_xrot,1.0f,0.0f,0.0f);
	//glRotatef(m_yrot,0.0f,1.0f,0.0f);
	glRotatef(m_zrot,0.0f,0.0f,1.0f);
	glClear(GL_DEPTH_BUFFER_BIT);
	glColorMask(1, 0, 0, 0);
	m_opengl.RenderScene();
	::SwapBuffers(pDC->GetSafeHdc());
}


// Cstereo_3d_priView printing


void Cstereo_3d_priView::OnFilePrintPreview()
{
#ifndef SHARED_HANDLERS
	AFXPrintPreview(this);
#endif
}

BOOL Cstereo_3d_priView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void Cstereo_3d_priView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void Cstereo_3d_priView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}

void Cstereo_3d_priView::OnRButtonUp(UINT /* nFlags */, CPoint point)
{
	//ClientToScreen(&point);
	//OnContextMenu(this, point);
}

void Cstereo_3d_priView::OnContextMenu(CWnd* /* pWnd */, CPoint point)
{
#ifndef SHARED_HANDLERS
	theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
#endif
}


// Cstereo_3d_priView diagnostics

#ifdef _DEBUG
void Cstereo_3d_priView::AssertValid() const
{
	CView::AssertValid();
}

void Cstereo_3d_priView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

Cstereo_3d_priDoc* Cstereo_3d_priView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(Cstereo_3d_priDoc)));
	return (Cstereo_3d_priDoc*)m_pDocument;
}
#endif //_DEBUG


// Cstereo_3d_priView message handlers


int Cstereo_3d_priView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  Add your specialized creation code here
	CDC* pDC = new CClientDC(this);
	if(!m_opengl.CreateOpenGLRC(pDC))
		return -1;
	m_opengl.InitGLRender();
	SetTimer(IDTIMER01,50,NULL);
	return 0;
}


void Cstereo_3d_priView::OnDestroy()
{
	CView::OnDestroy();

	// TODO: Add your message handler code here
	m_opengl.Destroy();
}




BOOL Cstereo_3d_priView::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default

	return true;
}


void Cstereo_3d_priView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);
	m_opengl.SetSize(cx,cy);
	// TODO: Add your message handler code here
}


void Cstereo_3d_priView::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: Add your message handler code here and/or call default
	switch(nIDEvent)
	{
	case IDTIMER01:
		this->Invalidate();
		break;
	}
	CView::OnTimer(nIDEvent);
}


void Cstereo_3d_priView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	
	// TODO: Add your message handler code here and/or call default
	switch(nChar)
	{
	case VK_OEM_PLUS://+ 改变两眼之间的距离
		//MessageBox(_T("+"));
		m_posLeftEye -= 0.001;
		m_posRightEye += 0.001;
		break;
	case VK_OEM_MINUS ://-
		//MessageBox(_T("-"));
		m_posLeftEye += 0.001;
		m_posRightEye -= 0.001;
		break;
	case 0x48 ://h  帮助说明

		break;
	case VK_UP://向上的箭头
		m_disPanToEye += 1.0;
		break;
	case VK_DOWN :
		m_disPanToEye -= 1.0;
		break;
	case VK_RIGHT :
		m_yrot -= 1.0;
		break;
	case VK_LEFT:
		m_yrot += 1.0;
		break;
	}
	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}


void Cstereo_3d_priView::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	// TODO: Add your message handler code here and/or call default
	if(m_originalPoint.x < 0 || m_originalPoint.y < 0)
	{
		
	}
	else if(nFlags == MK_LBUTTON)
	{
		//MessageBox(_T("mouse is moveing"));
		m_zrot += m_originalPoint.x -point.x;
		m_xrot += point.y - m_originalPoint.y;
		//m_originalPoint.x = point.x;
		//m_originalPoint.y = point.y;
	}
	else if(nFlags == MK_RBUTTON)
	{
		m_xdis += (m_originalPoint.x - point.x) * m_disPanToEye * 0.000414;
		m_ydis += (point.y - m_originalPoint.y) * m_disPanToEye * 0.000414;
	}
	m_originalPoint.x = point.x;
	m_originalPoint.y = point.y;
	CView::OnMouseMove(nFlags, point);
}


BOOL Cstereo_3d_priView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	// TODO: Add your message handler code here and/or call default
	m_disPanToEye += zDelta/120;
	return CView::OnMouseWheel(nFlags, zDelta, pt);
}
