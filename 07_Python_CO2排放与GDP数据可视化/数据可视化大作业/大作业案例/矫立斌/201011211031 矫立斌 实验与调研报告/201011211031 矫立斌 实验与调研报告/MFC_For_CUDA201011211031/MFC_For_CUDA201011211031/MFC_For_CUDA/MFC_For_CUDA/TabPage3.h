#include "GlobalFuncApi.h"
#include "MainFrm.h"
#include "MFC_For_CUDAView.h"
#include "FuncViews.h"

#pragma once




// CTabPage3 对话框

class CTabPage3 : public CDialog
{
	DECLARE_DYNAMIC(CTabPage3)

public:
	CTabPage3(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CTabPage3();

// 对话框数据
	enum { IDD = IDD_ControlTabPage3 };
protected:
	CMainFrame* pMainFrame;
	CMFC_For_CUDAView * pMFC_For_CUDAView;
	//HHD hHD;
	//HDSchedulerHandle hUpdateHandle;
	//HDErrorInfo error;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	DECLARE_MESSAGE_MAP()
	//bool initPhantom();
	//void run();

	int CurrentFilterTransFuncComboxIndex;
	ClassesOfTransfer * fiterCurrentClass;

	CSliderCtrl testParams1;
	CSliderCtrl testParams2;
	CSliderCtrl testParams3;

	CComboBox FilterTransFunc;
	CComboBox FilterTransFunc2;

	CSliderCtrl filterClassRatio;
	CSliderCtrl filterClassRatio2;

	bool initFilterTransFunc;

	void EnablePlane();
	void DisablePlane();
	void EnableSuperquadric();
	void DisableSuperquadric();
	void EnableFilter();
	void DisableFilter();

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedShowtool();

	void InitTabPage3();
	/*afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBnClickedButton1();
	afx_msg void OnBnClickedButton2();*/
	afx_msg void OnNMCustomdrawtestparams1(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawtestparams2(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawtestparams3(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedRadio0();
	afx_msg void OnBnClickedRadio011();
	afx_msg void OnBnClickedRadio01();
	afx_msg void OnBnClickedRadio00();
	afx_msg void OnBnClickedRadio010();
	afx_msg void OnBnClickedButton3();
	afx_msg void OnCbnSelchangefiltertrancfunc();
	afx_msg void OnNMCustomdrawfilterclassratio(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedRadio1();
	afx_msg void OnBnClickedRadio100();
	afx_msg void OnBnClickedRadio101();
	afx_msg void OnBnClickedRadio102();

	afx_msg void OnBnClickedRadio2();
	afx_msg void OnBnClickedRadio12();
	afx_msg void OnCbnSelchangefiltertrancfunc2();
	afx_msg void OnNMCustomdrawfilterclassratio2(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedClear();
	afx_msg void OnBnClickedRadio11();
};
