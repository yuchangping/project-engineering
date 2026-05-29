// TabPage2.cpp : 实现文件
//

#include "stdafx.h"
#include "MFC_For_CUDA.h"
#include "TabPage2.h"
#include "DialogForModifyLightPosition.h"

// CTabPage2 对话框

IMPLEMENT_DYNAMIC(CTabPage2, CDialog)

CTabPage2::CTabPage2(CWnd* pParent /*=NULL*/)
	: CDialog(CTabPage2::IDD, pParent)
{
}

CTabPage2::~CTabPage2()
{
}

void CTabPage2::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	
	DDX_Control(pDX, IDC_SliderOfKa, SliderOfKa);
	DDX_Control(pDX, IDC_SliderOfKd, SliderOfKd);
	DDX_Control(pDX, IDC_SliderOfKs, SliderOfKs);
	DDX_Control(pDX, IDC_SliderOfN, SliderOfN);

	DDX_Control(pDX, IDC_SliderOfKta, SliderOfKta);
	DDX_Control(pDX, IDC_SliderOfKtd, SliderOfKtd);

	DDX_Control(pDX, IDC_SliderOfKsf, SliderOfKsf);
	DDX_Control(pDX, IDC_SliderOfKss, SliderOfKss);
	DDX_Control(pDX, IDC_SliderOfKse, SliderOfKse);
	DDX_Control(pDX, IDC_SliderOfKsc, SliderOfKsc);

	DDX_Control(pDX, IDC_SliderOfKbf, SliderOfKbf);
	DDX_Control(pDX, IDC_SliderOfKbc, SliderOfKbc);
	DDX_Control(pDX, IDC_SliderOfKbd, SliderOfKbd);
	DDX_Control(pDX, IDC_SliderOfKbe, SliderOfKbe);
}


BEGIN_MESSAGE_MAP(CTabPage2, CDialog)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SliderOfKa, &CTabPage2::OnNMCustomdrawSliderofka)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SliderOfKd, &CTabPage2::OnNMCustomdrawSliderofkd)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SliderOfKs, &CTabPage2::OnNMCustomdrawSliderofks)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SliderOfN, &CTabPage2::OnNMCustomdrawSliderofn)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SliderOfKta, &CTabPage2::OnNMCustomdrawSliderofkta)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SliderOfKtd, &CTabPage2::OnNMCustomdrawSliderofktd)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SliderOfKsf, &CTabPage2::OnNMCustomdrawSliderofksf)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SliderOfKsc, &CTabPage2::OnNMCustomdrawSliderofksc)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SliderOfKss, &CTabPage2::OnNMCustomdrawSliderofkss)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SliderOfKse, &CTabPage2::OnNMCustomdrawSliderofkse)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SliderOfKbf, &CTabPage2::OnNMCustomdrawSliderofkbf)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SliderOfKbc, &CTabPage2::OnNMCustomdrawSliderofkbc)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SliderOfKbd, &CTabPage2::OnNMCustomdrawSliderofkbd)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SliderOfKbe, &CTabPage2::OnNMCustomdrawSliderofkbe)
	ON_BN_CLICKED(IDC_CheckOfPhongLight, &CTabPage2::OnBnClickedCheckofphonglight)
	ON_BN_CLICKED(IDC_CheckOfToneShading, &CTabPage2::OnBnClickedCheckoftoneshading)
	ON_BN_CLICKED(IDC_CheckOfSilhouetteEnhancement, &CTabPage2::OnBnClickedCheckofsilhouetteenhancement)
	ON_BN_CLICKED(IDC_CheckOfBoundaryEnhancement, &CTabPage2::OnBnClickedCheckofboundaryenhancement)
	ON_BN_CLICKED(IDC_RadioOfPR, &CTabPage2::OnBnClickedRadioofpr)
	ON_BN_CLICKED(IDC_RadioOfNPR, &CTabPage2::OnBnClickedRadioofnpr)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_NearLightColor, &CTabPage2::OnBnClickedNearlightcolor)
	ON_BN_CLICKED(IDC_FarLightColor, &CTabPage2::OnBnClickedFarlightcolor)
	ON_BN_CLICKED(IDC_modifyPhongLight, &CTabPage2::OnBnClickedmodifyphonglight)
	ON_BN_CLICKED(IDC_modifyNPRVirtualLight, &CTabPage2::OnBnClickedmodifynprvirtuallight)
END_MESSAGE_MAP()


// CTabPage2 消息处理程序

void CTabPage2::OnNMCustomdrawSliderofka(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);

	CString str;
	str.Format( "%2.2f ",h_Coefficient_Phong.x);
	GetDlgItem(IDC_EditOfKa)->SetWindowText(str);

	if (h_SwitchOfLight)
	{
		h_Coefficient_Phong.x=SliderOfKa.GetPos()/100.0f;
		pMFC_For_CUDAView->UpdateRendering();
	}

	*pResult = 0;
}

void CTabPage2::OnNMCustomdrawSliderofkd(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
		
	CString str;
	str.Format( "%2.2f ",h_Coefficient_Phong.y);
	GetDlgItem(IDC_EditOfKd)->SetWindowText(str);	

	if (h_SwitchOfLight)
	{
		h_Coefficient_Phong.y=SliderOfKd.GetPos()/100.0f;
		pMFC_For_CUDAView->UpdateRendering();
	}

	*pResult = 0;
}

void CTabPage2::OnNMCustomdrawSliderofks(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);

	CString str;
	str.Format( "%2.2f ",h_Coefficient_Phong.z);
	GetDlgItem(IDC_EditOfKs)->SetWindowText(str);

	if (h_SwitchOfLight)
	{
		h_Coefficient_Phong.z=SliderOfKs.GetPos()/100.0f;
		pMFC_For_CUDAView->UpdateRendering();
	}

	*pResult = 0;
}

void CTabPage2::OnNMCustomdrawSliderofn(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);

	CString str;
	str.Format( "%2.2f ",h_Coefficient_Phong.w);
	GetDlgItem(IDC_EditOfN)->SetWindowText(str);

	if (h_SwitchOfLight)
	{
		h_Coefficient_Phong.w=SliderOfN.GetPos()/2.0f;
		pMFC_For_CUDAView->UpdateRendering();
	}

	*pResult = 0;
}

void CTabPage2::OnNMCustomdrawSliderofkta(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);

	CString str;
	str.Format( "%2.2f ",h_Params_ToneShading.z);
	GetDlgItem(IDC_EditOfKta)->SetWindowText(str);

	if (h_SwitchOfToneShading)
	{	
		h_Params_ToneShading.z= SliderOfKta.GetPos()/50.0f; 
		pMFC_For_CUDAView->UpdateRendering();
	}

	*pResult = 0;
}

void CTabPage2::OnNMCustomdrawSliderofktd(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	
	CString str;
	str.Format( "%2.2f ",h_Params_ToneShading.w);
	GetDlgItem(IDC_EditOfKtd)->SetWindowText(str);

	if (h_SwitchOfToneShading)
	{
		h_Params_ToneShading.w= SliderOfKtd.GetPos()/50.0f;
		pMFC_For_CUDAView->UpdateRendering();
	}

	*pResult = 0;
}

void CTabPage2::OnNMCustomdrawSliderofksf(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);

	CString str;
	str.Format( "%2.2f ",h_Params_SilhouetteEnhance.x);
	GetDlgItem(IDC_EditOfKsf)->SetWindowText(str);
	
	if (h_SwitchOfSilhouetteEnhance)
	{
		h_Params_SilhouetteEnhance.x= SliderOfKsf.GetPos()/100.0f;
		pMFC_For_CUDAView->UpdateRendering();
	}

	*pResult = 0;
}

void CTabPage2::OnNMCustomdrawSliderofksc(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);

	CString str;
	str.Format( "%2.2f ",h_Params_SilhouetteEnhance.w);
	GetDlgItem(IDC_EditOfKsc)->SetWindowText(str);

	if (h_SwitchOfSilhouetteEnhance)
	{
		h_Params_SilhouetteEnhance.w= SliderOfKsc.GetPos()/50.0f; 
		pMFC_For_CUDAView->UpdateRendering();
	}

	*pResult = 0;
}

void CTabPage2::OnNMCustomdrawSliderofkss(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);

	CString str;
	str.Format( "%2.2f ",h_Params_SilhouetteEnhance.y);
	GetDlgItem(IDC_EditOfKss)->SetWindowText(str);

	if (h_SwitchOfSilhouetteEnhance)
	{
		h_Params_SilhouetteEnhance.y= SliderOfKss.GetPos()/25.0f; 
		pMFC_For_CUDAView->UpdateRendering();
	}

	*pResult = 0;
}

void CTabPage2::OnNMCustomdrawSliderofkse(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	
	CString str;
	str.Format( "%2.2f ",h_Params_SilhouetteEnhance.z);
	GetDlgItem(IDC_EditOfKse)->SetWindowText(str);

	if (h_SwitchOfSilhouetteEnhance)
	{
		h_Params_SilhouetteEnhance.z= SliderOfKse.GetPos()/40.0f;
		pMFC_For_CUDAView->UpdateRendering();
	}

	*pResult = 0;
}

void CTabPage2::OnNMCustomdrawSliderofkbf(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	
	CString str;
	str.Format( "%2.2f ",h_Params_BoundaryEnhance.x);
	GetDlgItem(IDC_EditOfKbf)->SetWindowText(str);

	if (h_SwitchOfBoundaryEnhance)
	{
		h_Params_BoundaryEnhance.x=SliderOfKbf.GetPos()/100.0f;
		pMFC_For_CUDAView->UpdateRendering();
	}

	*pResult = 0;
}

void CTabPage2::OnNMCustomdrawSliderofkbc(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	
	CString str;
	str.Format( "%2.2f ",h_Params_BoundaryEnhance.y);
	GetDlgItem(IDC_EditOfKbc)->SetWindowText(str);

	if (h_SwitchOfBoundaryEnhance)
	{
		h_Params_BoundaryEnhance.y=SliderOfKbc.GetPos()/100.0f;
		pMFC_For_CUDAView->UpdateRendering();
	}

	*pResult = 0;
}

void CTabPage2::OnNMCustomdrawSliderofkbd(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	
	CString str;
	str.Format( "%2.2f ",h_Params_BoundaryEnhance.z);
	GetDlgItem(IDC_EditOfKbd)->SetWindowText(str);

	if (h_SwitchOfBoundaryEnhance)
	{
		h_Params_BoundaryEnhance.z=SliderOfKbd.GetPos()/50.0f;
		pMFC_For_CUDAView->UpdateRendering();
	}

	*pResult = 0;
}

void CTabPage2::OnNMCustomdrawSliderofkbe(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	
	CString str;
	str.Format( "%2.2f ",h_Params_BoundaryEnhance.w);
	GetDlgItem(IDC_EditOfKbe)->SetWindowText(str);

	if (h_SwitchOfBoundaryEnhance)
	{
		h_Params_BoundaryEnhance.w=SliderOfKbe.GetPos()/10.0f;
		pMFC_For_CUDAView->UpdateRendering();
	}

	*pResult = 0;
}

BOOL CTabPage2::OnInitDialog()
{
	CDialog::OnInitDialog();

	//获得静态分割窗口的其他两个子窗口对象
	pMainFrame=(CMainFrame*)AfxGetMainWnd();
	pMFC_For_CUDAView=(CMFC_For_CUDAView *)(pMainFrame->splitterChild).GetPane(0,0);

	InitTabPage2();

	EnableToolTips(TRUE);
	ToolTipOfKa.Create(this);
	ToolTipOfKa.Activate(TRUE);
	ToolTipOfKa.AddTool(GetDlgItem(IDC_SliderOfKa),"Ka:环境光比例");
	ToolTipOfKd.Create(this);
	ToolTipOfKd.Activate(TRUE);
	ToolTipOfKd.AddTool(GetDlgItem(IDC_SliderOfKd),"Kd:漫反射比例");
	ToolTipOfKs.Create(this);
	ToolTipOfKs.Activate(TRUE);
	ToolTipOfKs.AddTool(GetDlgItem(IDC_SliderOfKs),"Ks:镜面反射比例");
	ToolTipOfN.Create(this);
	ToolTipOfN.Activate(TRUE);
	ToolTipOfN.AddTool(GetDlgItem(IDC_SliderOfN),"N:聚光大小");
	ToolTipOfKta.Create(this);
	ToolTipOfKta.Activate(TRUE);
	ToolTipOfKta.AddTool(GetDlgItem(IDC_SliderOfKta),"Kta:原物体颜色所占比例");
	ToolTipOfKtd.Create(this);
	ToolTipOfKtd.Activate(TRUE);
	ToolTipOfKtd.AddTool(GetDlgItem(IDC_SliderOfKtd),"Ktd:直接光照部分的比例");
	ToolTipOfKsf.Create(this);
	ToolTipOfKsf.Activate(TRUE);
	ToolTipOfKsf.AddTool(GetDlgItem(IDC_SliderOfKsf),"Ksf:不参与轮廓增强的比例");
	ToolTipOfKss.Create(this);
	ToolTipOfKss.Activate(TRUE);
	ToolTipOfKss.AddTool(GetDlgItem(IDC_SliderOfKss),"Kss:增强量的控制");
	ToolTipOfKse.Create(this);
	ToolTipOfKse.Activate(TRUE);
	ToolTipOfKse.AddTool(GetDlgItem(IDC_SliderOfKse),"Kse:控制增强曲线的曲率");
	ToolTipOfKsc.Create(this);
	ToolTipOfKsc.Activate(TRUE);
	ToolTipOfKsc.AddTool(GetDlgItem(IDC_SliderOfKsc),"Ksc:补偿因子");
	ToolTipOfKbf.Create(this);
	ToolTipOfKbf.Activate(TRUE);
	ToolTipOfKbf.AddTool(GetDlgItem(IDC_SliderOfKbf),"Kbf:不参与边界增强部分的比例");
	ToolTipOfKbc.Create(this);
	ToolTipOfKbc.Activate(TRUE);
	ToolTipOfKbc.AddTool(GetDlgItem(IDC_SliderOfKbc),"Kbc:补偿因子");
	ToolTipOfKbd.Create(this);
	ToolTipOfKbd.Activate(TRUE);
	ToolTipOfKbd.AddTool(GetDlgItem(IDC_SliderOfKbd),"Kbd:增强量的控制");
	ToolTipOfKbe.Create(this);
	ToolTipOfKbe.Activate(TRUE);
	ToolTipOfKbe.AddTool(GetDlgItem(IDC_SliderOfKbe),"Kbe:控制增强曲线的曲率");

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void CTabPage2::OnBnClickedCheckofphonglight()
{
	if (isReadyForRendering)
	{
		h_SwitchOfLight=!h_SwitchOfLight;
		if(h_SwitchOfLight){
			GetDlgItem(IDC_EditOfPhongPos_X)->EnableWindow(TRUE);
			GetDlgItem(IDC_EditOfPhongPos_Y)->EnableWindow(TRUE);
			GetDlgItem(IDC_EditOfPhongPos_Z)->EnableWindow(TRUE);
			GetDlgItem(IDC_modifyPhongLight)->EnableWindow(TRUE);
			GetDlgItem(IDC_EditOfKa)->EnableWindow(TRUE);
			GetDlgItem(IDC_SliderOfKa)->EnableWindow(TRUE);
			GetDlgItem(IDC_EditOfKd)->EnableWindow(TRUE);
			GetDlgItem(IDC_SliderOfKd)->EnableWindow(TRUE);
			GetDlgItem(IDC_EditOfKs)->EnableWindow(TRUE);
			GetDlgItem(IDC_SliderOfKs)->EnableWindow(TRUE);
			GetDlgItem(IDC_EditOfN)->EnableWindow(TRUE);
			GetDlgItem(IDC_SliderOfN)->EnableWindow(TRUE);
		}else
		{
			GetDlgItem(IDC_EditOfPhongPos_X)->EnableWindow(FALSE);
			GetDlgItem(IDC_EditOfPhongPos_Y)->EnableWindow(FALSE);
			GetDlgItem(IDC_EditOfPhongPos_Z)->EnableWindow(FALSE);
			GetDlgItem(IDC_modifyPhongLight)->EnableWindow(FALSE);
			GetDlgItem(IDC_EditOfKa)->EnableWindow(FALSE);
			GetDlgItem(IDC_SliderOfKa)->EnableWindow(FALSE);
			GetDlgItem(IDC_EditOfKd)->EnableWindow(FALSE);
			GetDlgItem(IDC_SliderOfKd)->EnableWindow(FALSE);
			GetDlgItem(IDC_EditOfKs)->EnableWindow(FALSE);
			GetDlgItem(IDC_SliderOfKs)->EnableWindow(FALSE);
			GetDlgItem(IDC_EditOfN)->EnableWindow(FALSE);
			GetDlgItem(IDC_SliderOfN)->EnableWindow(FALSE);
		}
		pMFC_For_CUDAView->UpdateRendering();
	}
}

void CTabPage2::OnBnClickedCheckoftoneshading()
{
	if (isReadyForRendering)
	{
		h_SwitchOfToneShading=!h_SwitchOfToneShading;
		if(h_SwitchOfToneShading)
		{
			GetDlgItem(IDC_modifyNPRVirtualLight)->EnableWindow(TRUE);
			GetDlgItem(IDC_EditOfKta)->EnableWindow(TRUE);
			GetDlgItem(IDC_SliderOfKta)->EnableWindow(TRUE);
			GetDlgItem(IDC_EditOfKtd)->EnableWindow(TRUE);
			GetDlgItem(IDC_SliderOfKtd)->EnableWindow(TRUE);
			GetDlgItem(IDC_EditOfNearLightColor)->EnableWindow(TRUE);
			GetDlgItem(IDC_NearLightColor)->EnableWindow(TRUE);
			GetDlgItem(IDC_EditOfFarLightColor)->EnableWindow(TRUE);
			GetDlgItem(IDC_FarLightColor)->EnableWindow(TRUE);
		}
		else
		{
			GetDlgItem(IDC_modifyNPRVirtualLight)->EnableWindow(FALSE);
			GetDlgItem(IDC_EditOfKta)->EnableWindow(FALSE);
			GetDlgItem(IDC_SliderOfKta)->EnableWindow(FALSE);
			GetDlgItem(IDC_EditOfKtd)->EnableWindow(FALSE);
			GetDlgItem(IDC_SliderOfKtd)->EnableWindow(FALSE);
			GetDlgItem(IDC_EditOfNearLightColor)->EnableWindow(FALSE);
			GetDlgItem(IDC_NearLightColor)->EnableWindow(FALSE);
			GetDlgItem(IDC_EditOfFarLightColor)->EnableWindow(FALSE);
			GetDlgItem(IDC_FarLightColor)->EnableWindow(FALSE);
		}
		pMFC_For_CUDAView->UpdateRendering();
	}
}

void CTabPage2::OnBnClickedCheckofsilhouetteenhancement()
{
	if (isReadyForRendering)
	{
		h_SwitchOfSilhouetteEnhance=!h_SwitchOfSilhouetteEnhance;
		if(h_SwitchOfSilhouetteEnhance){
			GetDlgItem(IDC_SliderOfKsf)->EnableWindow(TRUE);
			GetDlgItem(IDC_SliderOfKsc)->EnableWindow(TRUE);
			GetDlgItem(IDC_SliderOfKss)->EnableWindow(TRUE);
			GetDlgItem(IDC_SliderOfKse)->EnableWindow(TRUE);
		}else
		{
			GetDlgItem(IDC_SliderOfKsf)->EnableWindow(FALSE);
			GetDlgItem(IDC_SliderOfKsc)->EnableWindow(FALSE);
			GetDlgItem(IDC_SliderOfKss)->EnableWindow(FALSE);
			GetDlgItem(IDC_SliderOfKse)->EnableWindow(FALSE);
		}
		pMFC_For_CUDAView->UpdateRendering();
	}
}

void CTabPage2::OnBnClickedCheckofboundaryenhancement()
{
	
	if (isReadyForRendering)
	{
		h_SwitchOfBoundaryEnhance=!h_SwitchOfBoundaryEnhance;
		if(h_SwitchOfBoundaryEnhance){
			GetDlgItem(IDC_SliderOfKbf)->EnableWindow(TRUE);
			GetDlgItem(IDC_SliderOfKbc)->EnableWindow(TRUE);
			GetDlgItem(IDC_SliderOfKbd)->EnableWindow(TRUE);
			GetDlgItem(IDC_SliderOfKbe)->EnableWindow(TRUE);

		}else
		{
			GetDlgItem(IDC_SliderOfKbf)->EnableWindow(FALSE);
			GetDlgItem(IDC_SliderOfKbc)->EnableWindow(FALSE);
			GetDlgItem(IDC_SliderOfKbd)->EnableWindow(FALSE);
			GetDlgItem(IDC_SliderOfKbe)->EnableWindow(FALSE);
		}
		pMFC_For_CUDAView->UpdateRendering();
	}
}

void CTabPage2::OnBnClickedRadioofpr()
{
	if(isReadyForRendering)
	{
		((CButton *)GetDlgItem(IDC_CheckOfToneShading))->SetCheck(FALSE);
		h_SwitchOfToneShading=false;
		((CButton *)GetDlgItem(IDC_CheckOfSilhouetteEnhancement))->SetCheck(FALSE);
		h_SwitchOfSilhouetteEnhance=false;
		((CButton *)GetDlgItem(IDC_CheckOfBoundaryEnhancement))->SetCheck(FALSE);
		h_SwitchOfBoundaryEnhance=false;
		GetDlgItem(IDC_CheckOfPhongLight)->EnableWindow(TRUE);
		GetDlgItem(IDC_CheckOfToneShading)->EnableWindow(FALSE);
		GetDlgItem(IDC_CheckOfSilhouetteEnhancement)->EnableWindow(FALSE);
		GetDlgItem(IDC_CheckOfBoundaryEnhancement)->EnableWindow(FALSE);


		GetDlgItem(IDC_modifyNPRVirtualLight)->EnableWindow(FALSE);
		GetDlgItem(IDC_SliderOfKta)->EnableWindow(FALSE);
		GetDlgItem(IDC_SliderOfKtd)->EnableWindow(FALSE);
		GetDlgItem(IDC_SliderOfKsf)->EnableWindow(FALSE);
		GetDlgItem(IDC_SliderOfKsc)->EnableWindow(FALSE);
		GetDlgItem(IDC_SliderOfKss)->EnableWindow(FALSE);
		GetDlgItem(IDC_SliderOfKse)->EnableWindow(FALSE);
		GetDlgItem(IDC_SliderOfKbf)->EnableWindow(FALSE);
		GetDlgItem(IDC_SliderOfKbc)->EnableWindow(FALSE);
		GetDlgItem(IDC_SliderOfKbd)->EnableWindow(FALSE);
		GetDlgItem(IDC_SliderOfKbe)->EnableWindow(FALSE);

		pMFC_For_CUDAView->UpdateRendering();
	}
}

void CTabPage2::OnBnClickedRadioofnpr()
{
	if(isReadyForRendering)
	{	
		((CButton *)GetDlgItem(IDC_CheckOfPhongLight))->SetCheck(FALSE);
		h_SwitchOfLight=false;
		GetDlgItem(IDC_CheckOfPhongLight)->EnableWindow(FALSE);
		GetDlgItem(IDC_CheckOfPhongLight)->EnableWindow(FALSE);
		GetDlgItem(IDC_CheckOfToneShading)->EnableWindow(TRUE);
		GetDlgItem(IDC_CheckOfSilhouetteEnhancement)->EnableWindow(TRUE);
		GetDlgItem(IDC_CheckOfBoundaryEnhancement)->EnableWindow(TRUE);

		GetDlgItem(IDC_modifyPhongLight)->EnableWindow(FALSE);
		GetDlgItem(IDC_SliderOfKa)->EnableWindow(FALSE);
		GetDlgItem(IDC_SliderOfKd)->EnableWindow(FALSE);
		GetDlgItem(IDC_SliderOfKs)->EnableWindow(FALSE);
		GetDlgItem(IDC_SliderOfN)->EnableWindow(FALSE);
		pMFC_For_CUDAView->UpdateRendering();
	}
}

HBRUSH CTabPage2::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  在此更改 DC 的任何属性
	if((pWnd-> GetDlgCtrlID()==IDC_EditOfNearLightColor) && (nCtlColor == CTLCOLOR_EDIT))
	{
		pDC->SetBkColor(NearLightColorref);        
		EditBrush = ::CreateSolidBrush(NearLightColorref);
		return EditBrush;     //作为约定，返回背景色对应的刷子句柄
	}

	if((pWnd-> GetDlgCtrlID()==IDC_EditOfFarLightColor) && (nCtlColor == CTLCOLOR_EDIT))
	{
		pDC->SetBkColor(FarLightColorref);        
		EditBrush = ::CreateSolidBrush(FarLightColorref);
		return EditBrush;     //作为约定，返回背景色对应的刷子句柄
	}

	// TODO:  如果默认的不是所需画笔，则返回另一个画笔
	return hbr;
}

void CTabPage2::OnBnClickedNearlightcolor()
{
	if(h_SwitchOfToneShading && IDOK==NearLightColor.DoModal())
	{
		NearLightColorref=NearLightColor.GetColor();
		h_Wcolor_ToneShading.x=GetRValue(NearLightColorref)/256.0f;
		h_Wcolor_ToneShading.y=GetGValue(NearLightColorref)/256.0f;
		h_Wcolor_ToneShading.z=GetBValue(NearLightColorref)/256.0f;
		GetDlgItem(IDC_EditOfNearLightColor)->Invalidate();
		GetDlgItem(IDC_EditOfNearLightColor)->UpdateWindow();
		pMFC_For_CUDAView->UpdateRendering();
	}
}

void CTabPage2::OnBnClickedFarlightcolor()
{
	if(h_SwitchOfToneShading && IDOK==FarLightColor.DoModal())
	{
		FarLightColorref=FarLightColor.GetColor();
		h_Ccolor_ToneShading.x=GetRValue(FarLightColorref)/256.0f;
		h_Ccolor_ToneShading.y=GetGValue(FarLightColorref)/256.0f;
		h_Ccolor_ToneShading.z=GetBValue(FarLightColorref)/256.0f;
		GetDlgItem(IDC_EditOfFarLightColor)->Invalidate();
		GetDlgItem(IDC_EditOfFarLightColor)->UpdateWindow();
		pMFC_For_CUDAView->UpdateRendering();
	}
}


void CTabPage2::InitTabPage2()
{
	h_SwitchOfLight = false;	
	h_SwitchOfToneShading = false;	   
	h_SwitchOfSilhouetteEnhance = false;
	h_SwitchOfBoundaryEnhance = false;

	CString str;
	str.Format( "%2.2f ",h_LightPosition.x);
	GetDlgItem(IDC_EditOfPhongPos_X)->SetWindowText(str);
	str.Format( "%2.2f ",h_LightPosition.y);
	GetDlgItem(IDC_EditOfPhongPos_Y)->SetWindowText(str);
	str.Format( "%2.2f ",h_LightPosition.z);
	GetDlgItem(IDC_EditOfPhongPos_Z)->SetWindowText(str);
	str.Format( "%2.2f ",h_VirtualLightOfNPR.x);
	GetDlgItem(IDC_EditOfToneShadingPos_X)->SetWindowText(str);
	str.Format( "%2.2f ",h_VirtualLightOfNPR.y);
	GetDlgItem(IDC_EditOfToneShadingPos_Y)->SetWindowText(str);
	str.Format( "%2.2f ",h_VirtualLightOfNPR.z);
	GetDlgItem(IDC_EditOfToneShadingPos_Z)->SetWindowText(str);

	//phong
	h_Coefficient_Phong = make_float4(0.60f, 0.80f, 1.0f, 0.9f);
	SliderOfKa.SetPos(h_Coefficient_Phong.x*100.0f);
	SliderOfKd.SetPos(h_Coefficient_Phong.y*100.0f);
	SliderOfKs.SetPos(h_Coefficient_Phong.z*100.0f);
	SliderOfN.SetPos(h_Coefficient_Phong.w*2.0f);

	h_LightPosition = make_float3(0.0f, 0.0f, 0.0f);// 水平、竖直、里外


	h_Wcolor_ToneShading = make_float3(0.0f, 0.0f, 0.0f);
	h_Ccolor_ToneShading = make_float3(0.0f, 0.0f, 0.0f);

	h_VirtualLightOfNPR = make_float3(1.1f, 1.1f, 1.1f);
	h_Params_ToneShading = make_float4(0.50f, 0.11f, 0.50f, 0.60f);
	SliderOfKta.SetPos(h_Params_ToneShading.z*50.0f);
	SliderOfKtd.SetPos(h_Params_ToneShading.w*50.0f);

	h_Params_SilhouetteEnhance = make_float4(0.50f, 0.0f, 0.0f, 0.0f);
	SliderOfKsf.SetPos(h_Params_SilhouetteEnhance.x*100.0f);
	SliderOfKss.SetPos(h_Params_SilhouetteEnhance.y*50.0f);
	SliderOfKse.SetPos(h_Params_SilhouetteEnhance.z*25.0f);
	SliderOfKsc.SetPos(h_Params_SilhouetteEnhance.w*40.0f);

	h_Params_BoundaryEnhance = make_float4(0.6f, 0.0f, 0.0f, 0.0f);
	SliderOfKbf.SetPos(h_Params_BoundaryEnhance.x*100.0f);
	SliderOfKbc.SetPos(h_Params_BoundaryEnhance.y*100.0f);
	SliderOfKbd.SetPos(h_Params_BoundaryEnhance.z*50.0f);
	SliderOfKbe.SetPos(h_Params_BoundaryEnhance.w*10.0f);

	NearLightColorref=RGB(255,255,255);
	FarLightColorref=RGB(255,255,255);
	
	((CButton *)GetDlgItem(IDC_RadioOfNPR))->SetCheck(FALSE);
	((CButton *)GetDlgItem(IDC_CheckOfPhongLight))->SetCheck(FALSE);
	((CButton *)GetDlgItem(IDC_CheckOfToneShading))->SetCheck(FALSE);
	((CButton *)GetDlgItem(IDC_CheckOfSilhouetteEnhancement))->SetCheck(FALSE);
	((CButton *)GetDlgItem(IDC_CheckOfBoundaryEnhancement))->SetCheck(FALSE);

	GetDlgItem(IDC_CheckOfToneShading)->EnableWindow(FALSE);
	GetDlgItem(IDC_CheckOfSilhouetteEnhancement)->EnableWindow(FALSE);
	GetDlgItem(IDC_CheckOfBoundaryEnhancement)->EnableWindow(FALSE);
	GetDlgItem(IDC_modifyNPRVirtualLight)->EnableWindow(FALSE);
	GetDlgItem(IDC_SliderOfKta)->EnableWindow(FALSE);
	GetDlgItem(IDC_SliderOfKtd)->EnableWindow(FALSE);
	GetDlgItem(IDC_SliderOfKsf)->EnableWindow(FALSE);
	GetDlgItem(IDC_SliderOfKsc)->EnableWindow(FALSE);
	GetDlgItem(IDC_SliderOfKss)->EnableWindow(FALSE);
	GetDlgItem(IDC_SliderOfKse)->EnableWindow(FALSE);
	GetDlgItem(IDC_SliderOfKbf)->EnableWindow(FALSE);
	GetDlgItem(IDC_SliderOfKbc)->EnableWindow(FALSE);
	GetDlgItem(IDC_SliderOfKbd)->EnableWindow(FALSE);
	GetDlgItem(IDC_SliderOfKbe)->EnableWindow(FALSE);

	GetDlgItem(IDC_EditOfNearLightColor)->Invalidate();
	GetDlgItem(IDC_EditOfNearLightColor)->UpdateWindow();
	GetDlgItem(IDC_EditOfFarLightColor)->Invalidate();
	GetDlgItem(IDC_EditOfFarLightColor)->UpdateWindow();
}





BOOL CTabPage2::PreTranslateMessage(MSG* pMsg)
{
	ToolTipOfKa.RelayEvent(pMsg);
	ToolTipOfKd.RelayEvent(pMsg);
	ToolTipOfKs.RelayEvent(pMsg);
	ToolTipOfN.RelayEvent(pMsg);
	ToolTipOfKta.RelayEvent(pMsg);
	ToolTipOfKtd.RelayEvent(pMsg);
	ToolTipOfKsf.RelayEvent(pMsg);
	ToolTipOfKss.RelayEvent(pMsg);
	ToolTipOfKse.RelayEvent(pMsg);
	ToolTipOfKsc.RelayEvent(pMsg);
	ToolTipOfKbf.RelayEvent(pMsg);
	ToolTipOfKbc.RelayEvent(pMsg);
	ToolTipOfKbd.RelayEvent(pMsg);
	ToolTipOfKbe.RelayEvent(pMsg);

	return CDialog::PreTranslateMessage(pMsg);
}

void CTabPage2::OnBnClickedmodifyphonglight()
{
	CDialogForModifyLightPosition dlgForModifyLightPos(h_LightPosition);
	if(dlgForModifyLightPos.DoModal()==IDOK)
	{
		h_LightPosition=dlgForModifyLightPos.GetPos();
		CString str;
		str.Format( "%2.2f ",h_LightPosition.x);
		GetDlgItem(IDC_EditOfPhongPos_X)->SetWindowText(str);
		str.Format( "%2.2f ",h_LightPosition.y);
		GetDlgItem(IDC_EditOfPhongPos_Y)->SetWindowText(str);
		str.Format( "%2.2f ",h_LightPosition.z);
		GetDlgItem(IDC_EditOfPhongPos_Z)->SetWindowText(str);
		pMFC_For_CUDAView->UpdateRendering();
	}
}

void CTabPage2::OnBnClickedmodifynprvirtuallight()
{
	CDialogForModifyLightPosition dlgForModifyLightPos(h_VirtualLightOfNPR);
	if(dlgForModifyLightPos.DoModal()==IDOK)
	{
		h_VirtualLightOfNPR=dlgForModifyLightPos.GetPos();
		CString str;
		str.Format( "%2.2f ",h_VirtualLightOfNPR.x);
		GetDlgItem(IDC_EditOfToneShadingPos_X)->SetWindowText(str);
		str.Format( "%2.2f ",h_VirtualLightOfNPR.y);
		GetDlgItem(IDC_EditOfToneShadingPos_Y)->SetWindowText(str);
		str.Format( "%2.2f ",h_VirtualLightOfNPR.z);
		GetDlgItem(IDC_EditOfToneShadingPos_Z)->SetWindowText(str);
		pMFC_For_CUDAView->UpdateRendering();
	}
}
