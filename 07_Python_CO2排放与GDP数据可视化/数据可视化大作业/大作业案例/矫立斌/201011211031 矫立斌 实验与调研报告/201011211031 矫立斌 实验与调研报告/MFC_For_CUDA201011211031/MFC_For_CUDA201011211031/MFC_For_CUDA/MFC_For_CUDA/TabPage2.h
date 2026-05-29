#include "GlobalFuncApi.h"
#include "MainFrm.h"
#include "MFC_For_CUDAView.h"
#include "FuncViews.h"
#pragma once


// CTabPage2 对话框

class CTabPage2 : public CDialog
{
	DECLARE_DYNAMIC(CTabPage2)

public:
	CTabPage2(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CTabPage2();

// 对话框数据
	enum { IDD = IDD_ControlTabPage2 };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	DECLARE_MESSAGE_MAP()

protected:
	CColorDialog NearLightColor;
	CColorDialog FarLightColor;

	CMainFrame* pMainFrame;
	CMFC_For_CUDAView * pMFC_For_CUDAView;

//Phong光照控制参数
	CSliderCtrl SliderOfKa;
	CSliderCtrl SliderOfKd;
	CSliderCtrl SliderOfKs;
	CSliderCtrl SliderOfN;

//Tone shading控制参数
	CSliderCtrl SliderOfKta;
	CSliderCtrl SliderOfKtd;
	//ToneShading虚拟光照
	
	
	COLORREF NearLightColorref;
	COLORREF FarLightColorref;
	HBRUSH   EditBrush;

//轮廓增强控制参数
	CSliderCtrl SliderOfKsf;
	CSliderCtrl SliderOfKss;
	CSliderCtrl SliderOfKse;
	CSliderCtrl SliderOfKsc;

//边界增强的控制参数
	CSliderCtrl SliderOfKbf;
	CSliderCtrl SliderOfKbc;
	CSliderCtrl SliderOfKbd;
	CSliderCtrl SliderOfKbe;

//ToolTip:鼠标滑过的注释
protected: 
	CToolTipCtrl ToolTipOfKa;
	CToolTipCtrl ToolTipOfKd;
	CToolTipCtrl ToolTipOfKs;
	CToolTipCtrl ToolTipOfN;

	CToolTipCtrl ToolTipOfKta;
	CToolTipCtrl ToolTipOfKtd;

	CToolTipCtrl ToolTipOfKsf;
	CToolTipCtrl ToolTipOfKss;
	CToolTipCtrl ToolTipOfKse;
	CToolTipCtrl ToolTipOfKsc;

	CToolTipCtrl ToolTipOfKbf;
	CToolTipCtrl ToolTipOfKbc;
	CToolTipCtrl ToolTipOfKbd;
	CToolTipCtrl ToolTipOfKbe;

public:
	afx_msg void OnNMCustomdrawSliderofka(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawSliderofkd(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawSliderofks(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawSliderofn(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawSliderofkta(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawSliderofktd(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawSliderofksf(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawSliderofksc(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawSliderofkss(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawSliderofkse(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawSliderofkbf(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawSliderofkbc(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawSliderofkbd(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawSliderofkbe(NMHDR *pNMHDR, LRESULT *pResult);
	
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedCheckofphonglight();
	afx_msg void OnBnClickedCheckoftoneshading();
	afx_msg void OnBnClickedCheckofsilhouetteenhancement();
	afx_msg void OnBnClickedCheckofboundaryenhancement();
	afx_msg void OnBnClickedRadioofpr();
	afx_msg void OnBnClickedRadioofnpr();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnBnClickedNearlightcolor();
	afx_msg void OnBnClickedFarlightcolor();

	void InitTabPage2();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnBnClickedmodifyphonglight();
	afx_msg void OnBnClickedmodifynprvirtuallight();
};
