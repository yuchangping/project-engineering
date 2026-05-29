// TabPage0.cpp : 实现文件
//

#include "stdafx.h"
#include "MFC_For_CUDA.h"
#include "TabPage0.h"


// CTabPage0 对话框

IMPLEMENT_DYNAMIC(CTabPage0, CDialog)

CTabPage0::CTabPage0(CWnd* pParent /*=NULL*/)
	: CDialog(CTabPage0::IDD, pParent)
{

}

CTabPage0::~CTabPage0()
{
}

void CTabPage0::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SliderOfBrightness, SliderOfBrightness);
	DDX_Control(pDX, IDC_SliderOfDensity, SliderOfDensity);
}


BEGIN_MESSAGE_MAP(CTabPage0, CDialog)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SliderOfBrightness, &CTabPage0::OnNMCustomdrawSliderofbrightness)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SliderOfDensity, &CTabPage0::OnNMCustomdrawSliderofdensity)
	ON_BN_CLICKED(IDC_ShowCoordinate, &CTabPage0::OnBnClickedShowcoordinate)
	ON_BN_CLICKED(IDC_3DOr2D, &CTabPage0::OnBnClicked3dor2d)
	ON_BN_CLICKED(IDC_EyeSpaceMinus, &CTabPage0::OnBnClickedEyespaceminus)
	ON_BN_CLICKED(IDC_EyeSpacePlus, &CTabPage0::OnBnClickedEyespaceplus)
	ON_BN_CLICKED(IDC_associatedColor, &CTabPage0::OnBnClickedassociatedcolor)
	ON_BN_CLICKED(IDC_nonAssociatedColor, &CTabPage0::OnBnClickednonassociatedcolor)
	ON_BN_CLICKED(IDC_graCenDiffer, &CTabPage0::OnBnClickedgracendiffer)
	ON_BN_CLICKED(IDC_gra26Neighbour, &CTabPage0::OnBnClickedgra26neighbour)
	ON_BN_CLICKED(IDC_preIntegrate, &CTabPage0::OnBnClickedpreintegrate)
	ON_BN_CLICKED(IDC_backgroundcolor, &CTabPage0::OnBnClickedbackgroundcolor)
	ON_BN_CLICKED(IDC_RADIO1, &CTabPage0::OnBnClickedRadio1)
	ON_BN_CLICKED(IDC_CHECK1, &CTabPage0::OnBnClickedCheck1)
END_MESSAGE_MAP()


// CTabPage0 消息处理程序

void CTabPage0::OnNMCustomdrawSliderofbrightness(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	
	CString str;
	str.Format( "%2.2f ",h_brightness);
	GetDlgItem(IDC_EditOfBrightness)->SetWindowText(str);

	if (isReadyForRendering)
	{
		h_brightness= SliderOfBrightness.GetPos()/50.0f; //获得滑块的当前位置
		pMFC_For_CUDAView->UpdateRendering();
	}

	*pResult = 0;
}

void CTabPage0::OnNMCustomdrawSliderofdensity(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	
	CString str;
	str.Format( "%2.2f ",h_density);
	GetDlgItem(IDC_EditOfDensity)->SetWindowText(str);

	if (isReadyForRendering)
	{
		h_density= SliderOfDensity.GetPos()/500.0f;
		pMFC_For_CUDAView->UpdateRendering();
	}

	*pResult = 0;
}

BOOL CTabPage0::OnInitDialog()
{
	CDialog::OnInitDialog();

	//获得静态分割窗口的其他两个子窗口对象
	pMainFrame=(CMainFrame*)AfxGetMainWnd();
	pMFC_For_CUDAView=(CMFC_For_CUDAView *)(pMainFrame->splitterChild).GetPane(0,0);

	InitTabPage0();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void CTabPage0::OnBnClickedShowcoordinate()
{
	if (isReadyForRendering)
	{
		ShowCoordinate =! ShowCoordinate;
		pMFC_For_CUDAView->UpdateRendering();
	}
}



void CTabPage0::InitTabPage0()
{
	//开关
	ShowCoordinate= false;
	Display2DOr3D=false;
	colorAccuMode=true;
	h_preIntegrate=false;
	h_BackgroundColor = 256;


	disOfLR=0.02f;
	h_brightness = 1.0f; 
	h_density=0.10f;

	CString str;
	str.Format( "%2.2f ",disOfLR);
	GetDlgItem(IDC_EditOfEyeSpace)->SetWindowText(str);
	((CButton *)GetDlgItem(IDC_3DOr2D))->SetCheck(FALSE);
	((CButton *)GetDlgItem(IDC_preIntegrate))->SetCheck(FALSE);

	((CButton *)GetDlgItem(IDC_realtimeGra))->SetCheck(TRUE);
	((CButton *)GetDlgItem(IDC_graCenDiffer))->SetCheck(TRUE);
	((CButton *)GetDlgItem(IDC_graCenDiffer))->EnableWindow(TRUE);
	((CButton *)GetDlgItem(IDC_gra26Neighbour))->SetCheck(FALSE);

	((CButton *)GetDlgItem(IDC_nonAssociatedColor))->SetCheck(FALSE);
	((CButton *)GetDlgItem(IDC_associatedColor))->SetCheck(TRUE);

	//初始化滑块的位置和范围
	SliderOfBrightness.SetRange(0,100,TRUE);
	SliderOfBrightness.SetPos(50*h_brightness);

	SliderOfDensity.SetRange(0,100,TRUE);
	SliderOfDensity.SetPos(500*h_density);
}

void CTabPage0::OnBnClicked3dor2d()
{
	Display2DOr3D=!Display2DOr3D;
	pMFC_For_CUDAView->UpdateRendering();
}

void CTabPage0::OnBnClickedEyespaceminus()
{
	if(Display2DOr3D)
	{
		disOfLR -=0.01f;
		CString str;
		str.Format( "%2.2f ",disOfLR);
		GetDlgItem(IDC_EditOfEyeSpace)->SetWindowText(str);
		pMFC_For_CUDAView->UpdateRendering();
	}	
}

void CTabPage0::OnBnClickedEyespaceplus()
{
	if(Display2DOr3D)
	{
		disOfLR +=0.01f;
		CString str;
		str.Format( "%2.2f ",disOfLR);
		GetDlgItem(IDC_EditOfEyeSpace)->SetWindowText(str);
		pMFC_For_CUDAView->UpdateRendering();
	}
}

void CTabPage0::OnBnClickedassociatedcolor()
{
	colorAccuMode = true;
	pMFC_For_CUDAView->UpdateRendering();
}

void CTabPage0::OnBnClickednonassociatedcolor()
{
	colorAccuMode = false;
	pMFC_For_CUDAView->UpdateRendering();
}

void CTabPage0::OnBnClickedgracendiffer()
{
	h_graAccuMode = true;
	pMFC_For_CUDAView->UpdateRendering();
}

void CTabPage0::OnBnClickedgra26neighbour()
{
	h_graAccuMode =false;
	pMFC_For_CUDAView->UpdateRendering();
}

void CTabPage0::OnBnClickedpreintegrate()
{
	h_preIntegrate = !h_preIntegrate;
	pMFC_For_CUDAView->UpdateRendering();
}

void CTabPage0::OnBnClickedbackgroundcolor()
{
	
	if(IDOK==backgroundcolor.DoModal())
	{
		h_BackgroundColor=(uint)backgroundcolor.GetColor();
		pMFC_For_CUDAView->UpdateRendering();
	}
}

void CTabPage0::OnBnClickedRadio1()
{
	// TODO: 在此添加控件通知处理程序代码
	h_mida = true;
	pMFC_For_CUDAView->UpdateRendering();
}

void CTabPage0::OnBnClickedCheck1()
{
	// TODO: 在此添加控件通知处理程序代码
	h_mida = !h_mida;
	/*if(h_mida)
	{
		GetDlgItem(IDC_SLIDERImportance)->EnableWindow(true);
	}
	else
	{
		GetDlgItem(IDC_SLIDERImportance)->EnableWindow(false);
	}*/
	pMFC_For_CUDAView->UpdateRendering();
}
