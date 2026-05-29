// FuncViews.cpp : 实现文件

#include "stdafx.h"
#include "MFC_For_CUDA.h"
#include "FuncViews.h"
#include "ControlView.h"


// CFuncViews

IMPLEMENT_DYNCREATE(CFuncViews, CFormView)

CFuncViews::CFuncViews()
	: CFormView(CFuncViews::IDD)
{
	hitPointIndex=10;//初始化，10表示没有命中任何点
	pMainFrame=NULL;
	pMFC_For_CUDAView=NULL;
}

CFuncViews::~CFuncViews()
{
}

void CFuncViews::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CFuncViews, CFormView)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()


// CFuncViews 诊断

#ifdef _DEBUG
void CFuncViews::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CFuncViews::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CFuncViews 消息处理程序

void CFuncViews::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();

	//绘制矩形控制在 原点（38,170） 水平955 垂直130
	Ox=38,Oy=170,horizontal=955,vertical=130;

	//获得静态分割窗口的其他两个子窗口对象
	pMainFrame=(CMainFrame*)AfxGetMainWnd();
	pMFC_For_CUDAView=(CMFC_For_CUDAView *)(pMainFrame->splitterChild).GetPane(0,0);
}


void CFuncViews::UpdateBK(CDC* pDC)
{
	bkcol = pDC->GetPixel(0, 0);
	// 设置所要求背景色的刷子
	CBrush backBrush(bkcol);
	// 保存旧刷子
	CBrush* pOldBrush = pDC->SelectObject(&backBrush);
	CRect rect;
	GetClientRect(rect);

	pDC->GetClipBox(&rect);     // 擦除所需的区域
	pDC->PatBlt(0,0, rect.Width(), rect.Height(), PATCOPY);
	pDC->SelectObject(pOldBrush);

	
	Ox=38*rect.Width()/1089,Oy=170*rect.Height()/185;
	horizontal=955*rect.Width()/1089,vertical=130*rect.Height()/185;
}

// CTransferView 消息处理程序
void CFuncViews::DrawTransferView(ClassesOfTransfer *TransferList)
{
	CDC* pDC = GetDC();

	UpdateBK(pDC);//刷背景
	//RedrawWindow();//清屏

	//字体
	CFont   font; 
	CFont   *pOldFont=NULL; 
	font.CreatePointFont(100, "雅黑");

	pOldFont=(CFont *)pDC->SelectObject(&font); 
	pDC->SetBkMode(TRANSPARENT);

	pDC->TextOut(Ox-25,Oy-vertical-30,"不透明度");
	//箭头大小矢量表示(10,6)
	pDC->MoveTo(CPoint(Ox-6,Oy-vertical-10));
	pDC->LineTo(CPoint(Ox,Oy-vertical-20));
	pDC->LineTo(CPoint(Ox+6,Oy-vertical-10));

	//坐标
	pDC->MoveTo(CPoint(Ox,Oy-vertical-20));
	pDC->LineTo(CPoint(Ox,Oy));
	pDC->LineTo(CPoint(Ox+horizontal+30,Oy));
	pDC->TextOut(Ox-10,Oy-1,"0");

	pDC->TextOut(Ox-10,15+Oy-vertical,"1");
	CPen pen(PS_DASH,1,RGB(0,0,0)); 
	CPen* pOldPen; 
	pOldPen=pDC->SelectObject(&pen);
	//虚线
	pDC->MoveTo(CPoint(Ox,Oy-vertical));
	pDC->LineTo(CPoint(Ox+horizontal,Oy-vertical));
	pDC->LineTo(CPoint(Ox+horizontal,Oy));
	pDC->SelectObject(&pOldPen);

	//箭头大小矢量表示(10,6)
	pDC->MoveTo(CPoint(Ox+horizontal+20,Oy-6));
	pDC->LineTo(CPoint(Ox+horizontal+30,Oy));
	pDC->LineTo(CPoint(Ox+horizontal+20,Oy+6));

	//最大阈值标注
	CString str;
	str.Format("%d",DISPLAYRANGE);
	pDC->TextOut(Ox+horizontal,Oy,str);
	pDC->TextOut(Ox+horizontal+30,Oy-8,"阈值");

	struct ClassesOfTransfer * p;
	p=TransferList;
	if (TransferList!=NULL)
	{
		do 
		{
			DrawSence(pDC, p);
			p=p->next;
		} while (p!=NULL);	
	}

	pDC->SelectObject(pOldFont);//恢复初始字体
	ReleaseDC(pDC);

}


void CFuncViews::DrawSence(CDC* pDC, ClassesOfTransfer *Transfer)
{
	COLORREF color=RGB(Transfer->r,Transfer->g,Transfer->b);

	int alpha=Transfer->alpha*vertical;
	//int importance = Transfer->importance*vertical;		//vertical是干吗的？
	int b0=Transfer->controlPointB0*horizontal/DISPLAYRANGE+Ox;
	int b1=Transfer->controlPointB1*horizontal/DISPLAYRANGE+Ox;
	int b2=Transfer->controlPointB2*horizontal/DISPLAYRANGE+Ox;
	int b3=Transfer->controlPointB3*horizontal/DISPLAYRANGE+Ox;

	//同时controlPoint用于两个因子可以吗？This is a question!
	/*int importance_b0 = Transfer->controlPointB0*horizontal/DISPLAYRANGE+Ox;
	int importance_b1 = Transfer->controlPointB1*horizontal/DISPLAYRANGE+Ox;
	int importance_b2 = Transfer->controlPointB2*horizontal/DISPLAYRANGE+Ox;
	int importance_b3 = Transfer->controlPointB3*horizontal/DISPLAYRANGE+Ox;
	*/

	CPen pen(PS_SOLID,2,color);   //在这里设置线型,线宽及颜色 
	CPen* pOldPen; 
	pOldPen=pDC->SelectObject(&pen);
	pDC->MoveTo(CPoint(b0,Oy));
	if(b0==b1)
	{
		pDC->LineTo(CPoint(b1,Oy-alpha));
	}
	else
	{
		for(int i=b0+1;i<=b1;i++)
		{
			float ratioX=(1.0f*(i-b0))/(1.0f*(b1-b0));
			float ratioY=(3.0f-2*ratioX)*ratioX*ratioX;
			float X=b0+ratioX*(b1-b0);
			float Y=Oy-ratioY*alpha;
			if(X>Ox+horizontal)
				break;
			pDC->LineTo(CPoint(X,Y));
		}
	}
	
	if(Ox+horizontal<b2)
		pDC->LineTo(CPoint(Ox+horizontal,Oy-alpha));
	else
		pDC->LineTo(CPoint(b2,Oy-alpha));

	if(b2==b3)
	{
		pDC->LineTo(CPoint(b3,Oy));
	}
	else
	{
		for(int i=b2+1;i<=b3;i++)
		{
			float ratioX=(1.0f*(b3-i))/(1.0f*(b3-b2));
			float ratioY=(3.0f-2*ratioX)*ratioX*ratioX;
			float X=b3-ratioX*(b3-b2);
			float Y=Oy-ratioY*alpha;
			if(X>Ox+horizontal)
				break;
			pDC->LineTo(CPoint(X,Y));
		}
	}

	pDC->SelectObject(&pOldPen);

	if (!strcmp(Transfer->name,CurrentClass->name))
	{
		CString str;
		str.Format("%d",b1);
		if(b2<Ox+horizontal)
			pDC->TextOut(b1-12+(b2-b1)/2,Oy-alpha-25,"当前");
		else
			pDC->TextOut(b1-12+(Ox+horizontal-b1)/2,Oy-alpha-25,"当前");

		CBrush brush(color);
		CBrush *oldbrush=pDC->SelectObject(&brush);
		int area=3;

		//存储控制点在视图中的位置用于判断是否命中
		points[0].SetPoint(b0,Oy);
		points[1].SetPoint(b1,Oy-alpha);
		points[2].SetPoint(b2,Oy-alpha);
		points[3].SetPoint(b3,Oy);

		if(b0<Ox+horizontal)
		{
			pDC->Ellipse(b0-area,Oy-area,b0+area,Oy+area);
			pDC->TextOut(b0-7,Oy,"b0");
		}
		if(b1<Ox+horizontal)
		{
			pDC->Ellipse(b1-area,Oy-alpha-area,b1+area,Oy-alpha+area);
			pDC->TextOut(b1-14,Oy-alpha-15,"b1");
		}
		if(b2<Ox+horizontal)
		{
			pDC->Ellipse(b2-area,Oy-alpha-area,b2+area,Oy-alpha+area);
			pDC->TextOut(b2,Oy-alpha-15,"b2");
		}
		if(b3<Ox+horizontal)
		{
			pDC->Ellipse(b3-area,Oy-area,b3+area,Oy+area);
			pDC->TextOut(b3-7,Oy,"b3");
		}
		pDC->SelectObject(&oldbrush);
	}

	//添加的代码！alpha
	/*
	CPen importance_pen(PS_DASH, 2, color);
	CPen *importance_pOldPen;
	importance_pOldPen = pDC->SelectObject(&importance_pen);
	pDC->MoveTo(CPoint(importance_b0, Oy));

	if(importance_b0==importance_b1)
	{
		pDC->LineTo(CPoint(importance_b1,Oy-importance));
	}
	else
	{
		for(int i=importance_b0+1;i<=importance_b1;i++)
		{
			float ratioX=(1.0f*(i-importance_b0))/(1.0f*(importance_b1-importance_b0));
			float ratioY=(3.0f-2*ratioX)*ratioX*ratioX;
			float X=importance_b0+ratioX*(importance_b1-importance_b0);
			float Y=Oy-ratioY*importance;
			if(X>Ox+horizontal)
				break;
			pDC->LineTo(CPoint(X,Y));
		}
	}

	if(Ox+horizontal<importance_b2)
		pDC->LineTo(CPoint(Ox+horizontal,Oy-importance));
	else
		pDC->LineTo(CPoint(importance_b2,Oy-importance));

	if(importance_b2==importance_b3)
	{
		pDC->LineTo(CPoint(importance_b3,Oy));
	}
	else
	{
		for(int i=importance_b2+1;i<=importance_b3;i++)
		{
			float ratioX=(1.0f*(importance_b3-i))/(1.0f*(importance_b3-importance_b2));
			float ratioY=(3.0f-2*ratioX)*ratioX*ratioX;
			float X=importance_b3-ratioX*(importance_b3-importance_b2);
			float Y=Oy-ratioY*importance;
			if(X>Ox+horizontal)
				break;
			pDC->LineTo(CPoint(X,Y));
		}
	}

	pDC->SelectObject(&importance_pOldPen);

	if (!strcmp(Transfer->name,CurrentClass->name))
	{
		CString str;
		str.Format("%d",importance_b1);
		if(importance_b2<Ox+horizontal)
			pDC->TextOut(importance_b1-12+(importance_b2-importance_b1)/2,Oy-importance-25,"当前");
		else
			pDC->TextOut(importance_b1-12+(Ox+horizontal-importance_b1)/2,Oy-importance-25,"当前");

		CBrush brush(color);
		CBrush *oldbrush=pDC->SelectObject(&brush);
		int area=3;

		//存储控制点在视图中的位置用于判断是否命中
		points[0].SetPoint(importance_b0,Oy);
		points[1].SetPoint(importance_b1,Oy-importance);
		points[2].SetPoint(importance_b2,Oy-importance);
		points[3].SetPoint(importance_b3,Oy);

		if(importance_b0<Ox+horizontal)
		{
			pDC->Ellipse(importance_b0-area,Oy-importance,importance_b0+area,Oy+importance);
			pDC->TextOut(importance_b0-7,Oy,"importance_b0");
		}
		if(importance_b1<Ox+horizontal)
		{
			pDC->Ellipse(importance_b1-area,Oy-importance-area,importance_b1+area,Oy-importance+area);
			pDC->TextOut(importance_b1-14,Oy-importance-15,"importance_b1");
		}
		if(importance_b2<Ox+horizontal)
		{
			pDC->Ellipse(importance_b2-area,Oy-importance-area,importance_b2+area,Oy-importance+area);
			pDC->TextOut(importance_b2,Oy-importance-15,"importance_b2");
		}
		if(importance_b3<Ox+horizontal)
		{
			pDC->Ellipse(importance_b3-area,Oy-area,importance_b3+area,Oy+area);
			pDC->TextOut(importance_b3-7,Oy,"importance_b3");
		}
		pDC->SelectObject(&oldbrush);
	}*/
}



//**************************************************************
bool CFuncViews::hitPoint(CPoint p1, CPoint p2)
{
    int disX = abs(p1.x-p2.x);
	int disY = abs(p1.y-p2.y);
	if(disX<=3&&disY<=3)
		return TRUE;
	else
		return FALSE;
}

void CFuncViews::OnLButtonDown(UINT nFlags, CPoint point)
{
	if(hitPoint(points[2], point))
	{
		hitPointIndex=2;
		return;
	}
	if(hitPoint(points[1], point))
	{
		hitPointIndex=1;
		return;
	}
	if(hitPoint(points[3], point))
	{
		hitPointIndex=3;
		return;
	}
	if(hitPoint(points[0], point))
	{
		hitPointIndex=0;	
		return;
	}
	hitPointIndex=10;
	
	CFormView::OnLButtonDown(nFlags, point);
}

void CFuncViews::OnLButtonUp(UINT nFlags, CPoint point)
{
	if(10==hitPointIndex)
		return;
	points[hitPointIndex].x = point.x;
	//points[hitPointIndex].y = point.y;

	//更新视图以及控制端的control points->bo b1 b2 b3
	UpdateControlPoint();//变

	hitPointIndex=10;

	CFormView::OnLButtonUp(nFlags, point);
}

void CFuncViews::OnMouseMove(UINT nFlags, CPoint point)
{
	if(nFlags==MK_LBUTTON && (hitPointIndex!=10) )
		{
			 points[hitPointIndex].x = point.x;
			 //points[hitPointIndex].y = point.y;
			
			 //更新视图以及控制端的control
			 UpdateControlPoint();
		}

	CFormView::OnMouseMove(nFlags, point);
}

void CFuncViews::UpdateControlPoint()
{
	//暂时只关心x轴
	//从points[]->current b0 b1 b2 b3
	if(0==hitPointIndex)
	{
		//points[0]->b0
		CurrentClass->controlPointB0=(points[0].x-Ox)*DISPLAYRANGE/horizontal;
	}
	if(1==hitPointIndex)
	{
		//points[1]->b1
		CurrentClass->controlPointB1=(points[1].x-Ox)*DISPLAYRANGE/horizontal;
	}
	if(2==hitPointIndex)
	{
		//points[2]->b2
		CurrentClass->controlPointB2=(points[2].x-Ox)*DISPLAYRANGE/horizontal;
	}
	if(3==hitPointIndex)
	{
		//points[3]->b3
		CurrentClass->controlPointB3=(points[3].x-Ox)*DISPLAYRANGE/horizontal;
	}

	DrawTransferView(ListHead);

	CControlView *pControlView=(CControlView *)(pMainFrame->splitterChild).GetPane(0,1);
	pControlView->GetControlTab1()->UpdateCurrentClassAttrs(CurrentClass);

	if (isReadyForRendering)
	{
		pMFC_For_CUDAView->UpdateRendering();
	}
}