#include "GlobalFuncApi.h"
#include "MainFrm.h"
#include "MFC_For_CUDAView.h"
#include "FuncViews.h"
#include "DialogForEnterClassName.h"

#pragma once


// CTabPage1 对话框

class CTabPage1 : public CDialog
{
	DECLARE_DYNAMIC(CTabPage1)

public:
	CTabPage1(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CTabPage1();

// 对话框数据
	enum { IDD = IDD_ControlTabPage1 };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	DECLARE_MESSAGE_MAP()

protected:
	CColorDialog Setcolor;


	COLORREF colorref;
	HBRUSH   EditBrush;

	CSliderCtrl b0;
	CSliderCtrl b1;
	CSliderCtrl b2;
	CSliderCtrl b3;
	CSliderCtrl Calpha;
	CSliderCtrl Cimportance;
	CSliderCtrl Crefraction;
	/*CSliderCtrl importanceb0;
	CSliderCtrl importanceb1;
	CSliderCtrl importanceb2;
	CSliderCtrl importanceb3;*/
	
	char* PathXML;

	CMainFrame* pMainFrame;
	CFuncViews * pFuncViews;
	CMFC_For_CUDAView * pMFC_For_CUDAView;

	CComboBox ClassID;

	int CurrentComboxIndex;
	
//函数
public:
	void UpdateCurrentClassAttrs(ClassesOfTransfer *Current);
	bool LoadTransferConfig(char * PathXML);
	void ClearList();
	
protected:
	void UpdateTransferViewAndRendering();
	bool VerifyClassName(CString str);

public:
	virtual BOOL OnInitDialog();

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnBnClickedSetcolor();
	afx_msg void OnNMCustomdrawSliderb0(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawSliderb1(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawSliderb2(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawSliderb3(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawSlideralpha(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawSliderimportance(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawSliderrefraction(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedLoadtransferconfig();
	afx_msg void OnBnClickedSavetransferconfig();
	afx_msg void OnBnClickedDelete();
	afx_msg void OnBnClickedAdd();
	afx_msg void OnCbnSelchangeClassID();
	
	void InitTabPage1();
	afx_msg void OnBnClickedmodifyclassname();
};