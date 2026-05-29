// ControlView.cpp : 实现文件

#include "stdafx.h"
#include "GlobalFuncApi.h"
#include "MFC_For_CUDA.h"
#include "ControlView.h"
#import  <msxml3.dll>
using namespace MSXML2;
// CControlView

IMPLEMENT_DYNCREATE(CControlView, CFormView)

CControlView::CControlView()
	: CFormView(CControlView::IDD)
{
}

CControlView::~CControlView()
{
}

void CControlView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);

	DDX_Control(pDX,IDC_ControlTAB,controlTab);
}

BEGIN_MESSAGE_MAP(CControlView, CFormView)

	ON_NOTIFY(TCN_SELCHANGE, IDC_ControlTAB, &CControlView::OnTcnSelchangeControltab)
END_MESSAGE_MAP()


// CControlView 诊断

#ifdef _DEBUG
void CControlView::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CControlView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


BOOL CControlView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: 在此添加专用代码和/或调用基类

	return CFormView::PreCreateWindow(cs);
}


void CControlView::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();

	//获得静态分割窗口的其他两个子窗口对象
	pMainFrame=(CMainFrame*)AfxGetMainWnd();
	pMFC_For_CUDAView=(CMFC_For_CUDAView *)(pMainFrame->splitterChild).GetPane(0,0);

	//关于Tab Control
	/*
	如果要在Tab Control控件外面获取其内部对话框中控件的数据，那就是DDX/DDV机制的运用
    m_page1.UpdateData(); 
	即要想获得Tab Control各个页面的数据，可以利用DDX/DDV机制，但需要注意，因为这是多个页面，所以需要显式调用多次。
	void CControlView::OnButton1() 
	{
	// TODO: Add your control notification handler code here
		C_page1.UpdateData();
		C_page2.UpdateData();
		CString str1 = C_page1.m_str1;
		CString str2 = C_page2.m_str2;
		AfxMessageBox(str1);
		AfxMessageBox(str2);
	}
	*/
	//为Tab Control增加页面
	controlTab.InsertItem(0,_T("常用"));
	controlTab.InsertItem(1,_T("传递函数"));
	controlTab.InsertItem(2,_T("渲染模式"));
	controlTab.InsertItem(3,_T("交互"));
	//创建对话框
	C_page0.Create(IDD_ControlTabPage0,&controlTab);
	C_page1.Create(IDD_ControlTabPage1,&controlTab);
	C_page2.Create(IDD_ControlTabPage2,&controlTab);
	C_page3.Create(IDD_ControlTabPage3,&controlTab);
	//设定在Tab内显示的范围
	CRect rc;
	controlTab.GetClientRect(rc);
	rc.top += 20;
	rc.bottom -= 8;
	rc.left += 8;
	rc.right -= 8;
	C_page0.MoveWindow(&rc);
	C_page1.MoveWindow(&rc);
	C_page2.MoveWindow(&rc);
	C_page3.MoveWindow(&rc);

	//把对话框对象指针保存起来 
	pDialog[0] = &C_page0;
	pDialog[1] = &C_page1;
	pDialog[2] = &C_page2;
	pDialog[3] = &C_page3;

	//显示初始页面 
	pDialog[0]->ShowWindow(SW_SHOW); 
	pDialog[1]->ShowWindow(SW_HIDE);
	pDialog[2]->ShowWindow(SW_HIDE);
	pDialog[3]->ShowWindow(SW_HIDE);

	//保存当前Tab选择
	m_CurSelTab=0;
}

//函数说明：Tab control的切换
void CControlView::OnTcnSelchangeControltab(NMHDR *pNMHDR, LRESULT *pResult)
{
	//一种简单的方法可以用数组存储：因为C_page1和C_page2都是继承CDialog
	
	//把当前的页面隐藏起来
	pDialog[m_CurSelTab]->ShowWindow(SW_HIDE);

	//得到新的页面索引
	m_CurSelTab = controlTab.GetCurSel();     

	//把新的页面显示出来     
	pDialog[m_CurSelTab]->ShowWindow(SW_SHOW);

	*pResult = 0;
}

CTabPage0 * CControlView::GetControlTab0()
{
	return &C_page0;
}

CTabPage1 * CControlView::GetControlTab1()
{
	return &C_page1;
}

CTabPage2 * CControlView::GetControlTab2()
{
	return &C_page2;
}

CTabPage3 * CControlView::GetControlTab3()
{
	return &C_page3;
}


//*****************************************************************start:
void CControlView::InitControlView()
{
	GetControlTab0()->InitTabPage0();
	GetControlTab1()->InitTabPage1();
	GetControlTab2()->InitTabPage2();
	GetControlTab3()->InitTabPage3();	
}
/////////////////////////////////////////////////////////////////////end: