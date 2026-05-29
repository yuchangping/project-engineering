#include "GlobalFuncApi.h"
#include "MainFrm.h"
#include "MFC_For_CUDAView.h"
#include "MFC_For_CUDADoc.h"
#pragma once



// CFuncViews 窗体视图

class CFuncViews : public CFormView
{
	DECLARE_DYNCREATE(CFuncViews)

protected:
	CFuncViews();           // 动态创建所使用的受保护的构造函数
	virtual ~CFuncViews();

public:
	enum { IDD = IDD_FUNCVIEWS };
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	COLORREF bkcol;

	CMainFrame* pMainFrame;
	CMFC_For_CUDAView * pMFC_For_CUDAView;

	int Ox;
	int Oy;
	int horizontal;
	int vertical;

	CPoint points[4];
	int hitPointIndex;//只有五个状态:(命中四个控制点的状态值)0,1,2,3和(非命中)10
	void UpdateControlPoint();//对current中的b0,b1,b2,b3进行修改
	bool hitPoint(CPoint p1, CPoint p2);//判断是否命中控制点
	DECLARE_MESSAGE_MAP()

public:
	virtual void OnInitialUpdate();


public:
	void DrawSence(CDC* pDC, ClassesOfTransfer *TransferList);
	void DrawTransferView(ClassesOfTransfer *Transfer);
	void UpdateBK(CDC* pDC);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
};


