#include "GlobalFuncApi.h"
#include "MainFrm.h"
#include "MFC_For_CUDAView.h"
#include "FuncViews.h"
#pragma once

// CTabPage0 对话框

class CTabPage0 : public CDialog
{
	DECLARE_DYNAMIC(CTabPage0)

public:
	CTabPage0(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CTabPage0();

// 对话框数据
	enum { IDD = IDD_ControlTabPage0 };
protected:
	CMainFrame* pMainFrame;
	CMFC_For_CUDAView * pMFC_For_CUDAView ;

	CSliderCtrl SliderOfBrightness;
	CSliderCtrl SliderOfDensity;
	CColorDialog backgroundcolor;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnNMCustomdrawSliderofbrightness(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawSliderofdensity(NMHDR *pNMHDR, LRESULT *pResult);
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedShowcoordinate();
	
	void InitTabPage0();
	afx_msg void OnBnClicked3d();
	afx_msg void OnBnClicked3dor2d();
	afx_msg void OnBnClickedEyespaceminus();
	afx_msg void OnBnClickedEyespaceplus();
	afx_msg void OnBnClickedassociatedcolor();
	afx_msg void OnBnClickednonassociatedcolor();
	afx_msg void OnBnClickedgracendiffer();
	afx_msg void OnBnClickedgra26neighbour();
	afx_msg void OnBnClickedpreintegrate();
	afx_msg void OnBnClickedbackgroundcolor();
	afx_msg void OnBnClickedRadio1();
	afx_msg void OnBnClickedCheck1();
};
