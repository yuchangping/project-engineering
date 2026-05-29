#include "MFC_For_CUDADoc.h"
#include "MFC_For_CUDAView.h"
#include "TabPage0.h"
#include "TabPage1.h"
#include "TabPage2.h"
#include "TabPage3.h"

#pragma once

// CControlView 窗体视图

class CControlView : public CFormView
{
	DECLARE_DYNCREATE(CControlView)

protected:
	CControlView();           // 动态创建所使用的受保护的构造函数
	virtual ~CControlView();

public:
	enum { IDD = IDD_CONTROLVIEW };
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()

protected:
	CMainFrame* pMainFrame;
	CMFC_For_CUDAView * pMFC_For_CUDAView ;

	CTabCtrl controlTab;
	CTabPage0 C_page0;//常用
	CTabPage1 C_page1;//传递函数
	CTabPage2 C_page2;//渲染模式
	CTabPage3 C_page3;//交互

	CDialog* pDialog[4];  //用来保存对话框对象指针
	int m_CurSelTab;

public:
	CTabPage0 * GetControlTab0();
	CTabPage1 * GetControlTab1();
	CTabPage2 * GetControlTab2();
	CTabPage3 * GetControlTab3();
	
protected:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);	

public:
	virtual void OnInitialUpdate();

	void InitControlView();

	afx_msg void OnTcnSelchangeControltab(NMHDR *pNMHDR, LRESULT *pResult);
};