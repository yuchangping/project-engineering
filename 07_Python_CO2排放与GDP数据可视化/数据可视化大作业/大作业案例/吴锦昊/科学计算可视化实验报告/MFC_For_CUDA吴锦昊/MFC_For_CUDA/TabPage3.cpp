// TabPage3.cpp : 实现文件

#include "stdafx.h"
#include "MFC_For_CUDA.h"
#include "TabPage3.h"

//HDCallbackCode HDCALLBACK updateDeviceCallback(void *pUserData);

// CTabPage3 对话框

IMPLEMENT_DYNAMIC(CTabPage3, CDialog)

CTabPage3::CTabPage3(CWnd* pParent /*=NULL*/)
	: CDialog(CTabPage3::IDD, pParent)
{
}

CTabPage3::~CTabPage3()
{
}

void CTabPage3::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	/*测试
	*/
	DDX_Control(pDX, IDC_testParams1, testParams1);
	DDX_Control(pDX, IDC_testParams2, testParams2);
	DDX_Control(pDX, IDC_testParams3, testParams3);
	DDX_Control(pDX, IDC_filterTrancFunc, FilterTransFunc);
	DDX_Control(pDX, IDC_filterClassRatio, filterClassRatio);
	DDX_Control(pDX, IDC_filterTrancFunc2, FilterTransFunc2);
	DDX_Control(pDX, IDC_filterClassRatio2, filterClassRatio2);
}


BEGIN_MESSAGE_MAP(CTabPage3, CDialog)
	ON_BN_CLICKED(IDC_ShowTool, &CTabPage3::OnBnClickedShowtool)
	/*ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BUTTON1, &CTabPage3::OnBnClickedButton1)
	ON_BN_CLICKED(IDC_BUTTON2, &CTabPage3::OnBnClickedButton2)*/
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_testParams1, &CTabPage3::OnNMCustomdrawtestparams1)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_testParams2, &CTabPage3::OnNMCustomdrawtestparams2)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_testParams3, &CTabPage3::OnNMCustomdrawtestparams3)
	ON_BN_CLICKED(IDC_RADIO0, &CTabPage3::OnBnClickedRadio0)
	ON_BN_CLICKED(IDC_RADIO011, &CTabPage3::OnBnClickedRadio011)
	ON_BN_CLICKED(IDC_RADIO01, &CTabPage3::OnBnClickedRadio01)
	ON_BN_CLICKED(IDC_RADIO00, &CTabPage3::OnBnClickedRadio00)
	ON_BN_CLICKED(IDC_RADIO010, &CTabPage3::OnBnClickedRadio010)
	ON_BN_CLICKED(IDC_BUTTON3, &CTabPage3::OnBnClickedButton3)
//	ON_CBN_SELCHANGE(IDC_COMBO1, &CTabPage3::OnCbnSelchangeCombo1)
ON_CBN_SELCHANGE(IDC_filterTrancFunc, &CTabPage3::OnCbnSelchangefiltertrancfunc)
ON_NOTIFY(NM_CUSTOMDRAW, IDC_filterClassRatio, &CTabPage3::OnNMCustomdrawfilterclassratio)
ON_BN_CLICKED(IDC_RADIO1, &CTabPage3::OnBnClickedRadio1)

ON_BN_CLICKED(IDC_RADIO100, &CTabPage3::OnBnClickedRadio100)
ON_BN_CLICKED(IDC_RADIO101, &CTabPage3::OnBnClickedRadio101)
ON_BN_CLICKED(IDC_RADIO102, &CTabPage3::OnBnClickedRadio102)
ON_BN_CLICKED(IDC_RADIO2, &CTabPage3::OnBnClickedRadio2)
ON_BN_CLICKED(IDC_RADIO12, &CTabPage3::OnBnClickedRadio12)
ON_CBN_SELCHANGE(IDC_filterTrancFunc2, &CTabPage3::OnCbnSelchangefiltertrancfunc2)
ON_NOTIFY(NM_CUSTOMDRAW, IDC_filterClassRatio2, &CTabPage3::OnNMCustomdrawfilterclassratio2)
ON_BN_CLICKED(IDC_Clear, &CTabPage3::OnBnClickedClear)
ON_BN_CLICKED(IDC_RADIO11, &CTabPage3::OnBnClickedRadio11)
END_MESSAGE_MAP()


// CTabPage3 消息处理程序

BOOL CTabPage3::OnInitDialog()
{
	CDialog::OnInitDialog();

	filterClassRatio.SetRange(0,100);
	filterClassRatio.SetPos(100);
	filterClassRatio2.SetRange(0,100);
	filterClassRatio2.SetPos(100);

	testParams1.SetRange(0,100);
	testParams1.SetPos(0);
	testParams2.SetRange(0,100);
	testParams2.SetPos(0);
	testParams3.SetRange(0,100);
	testParams3.SetPos(10);

	pMainFrame=(CMainFrame*)AfxGetMainWnd();
	pMFC_For_CUDAView=(CMFC_For_CUDAView *)(pMainFrame->splitterChild).GetPane(0,0);

	InitTabPage3();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

/*
void CTabPage3::OnBnClickedClippingplane()
{
	h_SwitchOfInteraction=true;
	if(!h_ViewMouseForTransformModel || !PhantomOrMouseKey)
		h_ViewMouseForTransformModel= false;
	ShowInteractTool = true;
	pMFC_For_CUDAView->UpdateRendering();
}*/


void CTabPage3::OnBnClickedShowtool()
{
	if (isReadyForRendering && h_SwitchOfInteraction)
	{
		ShowInteractTool = !ShowInteractTool;
		pMFC_For_CUDAView->UpdateRendering();
	}
}

void CTabPage3::InitTabPage3()
{
	h_SwitchOfInteraction = false;
	ShowInteractTool = false;
	h_ViewMouseForTransformModel = true;
	PhantomOrMouseKey = false; 

	fiterCurrentClass = NULL;

	DisablePlane();
	DisableSuperquadric();
	DisableFilter();

	//测试用
	h_stateOfInteraction = -1;

	testParams1.SetRange(0,100);
	testParams1.SetPos(0);
	testParams2.SetRange(0,100);
	testParams2.SetPos(0);
	testParams3.SetRange(0,100);
	testParams3.SetPos(10);


	//基本交互
	h_ClipCore = make_float3(0.5f, 0.5f, 0.5f); 
	h_ClipNormal = make_float3(0.2f, 0.3f, 0.4f);//(0.3f, 0.3f, 0.4f)
	h_SuperquadricParams = make_float3(1.0f,1.0f,0.06f);//e、n和超二次曲面围成物体的大小

	h_MagicLantern  = make_uint3(323, 323, 80);//在view中的象素位置和半径

	//交互工具的运动
	toolRotation = make_float3(0.0f, 0.0f, 0.0f);
	toolTranslation = make_float3(0.0f, 0.0f, 0.0f);

	((CButton *)GetDlgItem(IDC_RADIO0))->SetCheck(FALSE);
	((CButton *)GetDlgItem(IDC_RADIO1))->SetCheck(FALSE);
	((CButton *)GetDlgItem(IDC_RADIO2))->SetCheck(FALSE);
}

//
//void CTabPage3::OnTimer(UINT_PTR nIDEvent)
//{
//	if(PhantomOrMouseKey &&	gServoDeviceData.buttonState)
//	{
//		run();
//		pMFC_For_CUDAView->UpdateRendering();
//	}
//	CDialog::OnTimer(nIDEvent);
//}

/************************************************************************/

//HDCallbackCode HDCALLBACK updateDeviceCallback(void *pUserData)
//{  
//	int nButtons=0;
//    hdBeginFrame(hdGetCurrentDevice());
//	hdGetIntegerv(HD_CURRENT_BUTTONS,&nButtons);
//	
//	//HLdouble proxyPos[3] = {0, 0, 0};
//	//hlDisable(HL_PROXY_RESOLUTION);
//	//hlProxydv(HL_PROXY_POSITION, proxyPos);
//
//	if(nButtons == HD_DEVICE_BUTTON_1)
//	{
//		hdGetFloatv(HD_CURRENT_TRANSFORM, gServoDeviceData.affineMatrix);
//		gServoDeviceData.buttonState = true;
//		//HDfloat forces[3] = { 2, 0.5, 0};
//		//hdSetFloatv(HD_CURRENT_FORCE,forces);
//	}
//	
//    hdEndFrame(hdGetCurrentDevice());
//    return HD_CALLBACK_CONTINUE;    
//}

//bool CTabPage3::initPhantom()
//{
//	hHD = hdInitDevice(HD_DEFAULT_DEVICE);
//    if (HD_DEVICE_ERROR(hdGetError()))
//       return false;       
//    else return true;
//}

//void CTabPage3::run()
//{    
//
//		CString str;
//		str.Format( "%2.2f ",gServoDeviceData.affineMatrix[0]);
//		GetDlgItem(IDC_EDIT1)->SetWindowText(str);
//		str.Format( "%2.2f ",gServoDeviceData.affineMatrix[4]);
//		GetDlgItem(IDC_EDIT2)->SetWindowText(str);
//		str.Format( "%2.2f ",gServoDeviceData.affineMatrix[8]);
//		GetDlgItem(IDC_EDIT3)->SetWindowText(str);
//		str.Format( "%2.2f ",gServoDeviceData.affineMatrix[12]);
//		GetDlgItem(IDC_EDIT4)->SetWindowText(str);
//		str.Format( "%2.2f ",gServoDeviceData.affineMatrix[1]);
//		GetDlgItem(IDC_EDIT5)->SetWindowText(str);
//		str.Format( "%2.2f ",gServoDeviceData.affineMatrix[5]);
//		GetDlgItem(IDC_EDIT6)->SetWindowText(str);
//		str.Format( "%2.2f ",gServoDeviceData.affineMatrix[9]);
//		GetDlgItem(IDC_EDIT7)->SetWindowText(str);
//		str.Format( "%2.2f ",gServoDeviceData.affineMatrix[13]);
//		GetDlgItem(IDC_EDIT8)->SetWindowText(str);
//		str.Format( "%2.2f ",gServoDeviceData.affineMatrix[2]);
//		GetDlgItem(IDC_EDIT9)->SetWindowText(str);
//		str.Format( "%2.2f ",gServoDeviceData.affineMatrix[6]);
//		GetDlgItem(IDC_EDIT10)->SetWindowText(str);
//		str.Format( "%2.2f ",gServoDeviceData.affineMatrix[10]);
//		GetDlgItem(IDC_EDIT11)->SetWindowText(str);
//		str.Format( "%2.2f ",gServoDeviceData.affineMatrix[14]);
//		GetDlgItem(IDC_EDIT12)->SetWindowText(str);
//		str.Format( "%2.2f ",gServoDeviceData.affineMatrix[3]);
//		GetDlgItem(IDC_EDIT13)->SetWindowText(str);
//		str.Format( "%2.2f ",gServoDeviceData.affineMatrix[7]);
//		GetDlgItem(IDC_EDIT14)->SetWindowText(str);
//		str.Format( "%2.2f ",gServoDeviceData.affineMatrix[11]);
//		GetDlgItem(IDC_EDIT15)->SetWindowText(str);
//		str.Format( "%2.2f ",gServoDeviceData.affineMatrix[15]);
//		GetDlgItem(IDC_EDIT16)->SetWindowText(str);
//}

//void CTabPage3::OnBnClickedButton1()
//{
//	if(!PhantomOrMouseKey)
//	{
//		if(!initPhantom())
//		{
//			MessageBox("设备初始化失败");
//			return;
//		}
//
//		PhantomOrMouseKey =true;
//		h_ViewMouseForTransformModel= true;
//		SetTimer(1,10,NULL);
//
//		//没法实时
//		//hdEnable(HD_FORCE_OUTPUT);
//
//		hUpdateHandle = hdScheduleAsynchronous(
//		updateDeviceCallback, 0, HD_MAX_SCHEDULER_PRIORITY);
//
//		hdStartScheduler();
//		if (HD_DEVICE_ERROR(hdGetError()))
//		{
//			MessageBox("Start Schedule失败");
//			return; 
//		}
//	}
//}
//
//void CTabPage3::OnBnClickedButton2()
//{
//	if(PhantomOrMouseKey)
//	{
//		PhantomOrMouseKey=false;
//		h_ViewMouseForTransformModel= false;
//		KillTimer(1);
//		hdStopScheduler();
//		hdUnschedule(hUpdateHandle);
//		hdDisableDevice(hHD);
//	}
//}



//滑块测试用
void CTabPage3::OnNMCustomdrawtestparams1(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	// 没用
	if (isReadyForRendering)
	{
		CString str;
		str.Format( "%2.2f ",testParams.x);
		GetDlgItem(IDC_EDITFortestParam1)->SetWindowText(str);	

		testParams.x=testParams1.GetPos()*2.0f/3.1416f;

		pMFC_For_CUDAView->UpdateRendering();
	}
	

	*pResult = 0;
}

void CTabPage3::OnNMCustomdrawtestparams2(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	// 测试用  0到2

	if (isReadyForRendering)
	{
		CString str;
		str.Format( "%2.2f ",testParams.y);
		GetDlgItem(IDC_EDITFortestParam2)->SetWindowText(str);	

		testParams.y=testParams2.GetPos()/50.0f;

		pMFC_For_CUDAView->UpdateRendering();
	}

	*pResult = 0;
}

void CTabPage3::OnNMCustomdrawtestparams3(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	
	// 测试用  0到2
	if (isReadyForRendering)
	{
		CString str;
		str.Format( "%2.2f ",testParams.z);
		GetDlgItem(IDC_EDITFortestParam3)->SetWindowText(str);	

		testParams.z=testParams3.GetPos()/50.0f;

		pMFC_For_CUDAView->UpdateRendering();
	}

	*pResult = 0;
}

void CTabPage3::OnBnClickedRadio0()
{
	if(isReadyForRendering)
	{
		DisableSuperquadric();
		DisableFilter();

		h_SwitchOfInteraction=true;
		h_stateOfInteraction = 1;
		if(!h_ViewMouseForTransformModel || !PhantomOrMouseKey)
		h_ViewMouseForTransformModel= false;
	
		ShowInteractTool = true;

		EnablePlane();

		((CButton *)GetDlgItem(IDC_RADIO00))->SetCheck(TRUE);
		GetDlgItem(IDC_RADIO00)->EnableWindow(TRUE);
		((CButton *)GetDlgItem(IDC_RADIO01))->SetCheck(FALSE);
		GetDlgItem(IDC_RADIO01)->EnableWindow(TRUE);
		((CButton *)GetDlgItem(IDC_RADIO010))->SetCheck(FALSE);
		((CButton *)GetDlgItem(IDC_RADIO011))->SetCheck(FALSE);
		((CButton *)GetDlgItem(IDC_RADIO1))->SetCheck(FALSE);

		pMFC_For_CUDAView->UpdateRendering();
	}
	
}

void CTabPage3::OnBnClickedRadio011()
{
	h_stateOfInteraction = 1+2*10+2*100;
	((CButton *)GetDlgItem(IDC_RADIO00))->SetCheck(FALSE);
	testParams1.EnableWindow(TRUE);
	testParams2.EnableWindow(TRUE);
	testParams3.EnableWindow(TRUE);
	
	pMFC_For_CUDAView->UpdateRendering();
	
}

void CTabPage3::OnBnClickedRadio01()
{
	h_stateOfInteraction = 1+2*10;
	((CButton *)GetDlgItem(IDC_RADIO010))->SetCheck(TRUE);//选上
	GetDlgItem(IDC_RADIO010)->EnableWindow(TRUE);
	((CButton *)GetDlgItem(IDC_RADIO011))->SetCheck(FALSE);//选上
	GetDlgItem(IDC_RADIO011)->EnableWindow(TRUE);

	pMFC_For_CUDAView->UpdateRendering();
}

void CTabPage3::OnBnClickedRadio00()
{
	h_stateOfInteraction = 1+1*10;
	((CButton *)GetDlgItem(IDC_RADIO010))->SetCheck(FALSE);
	((CButton *)GetDlgItem(IDC_RADIO011))->SetCheck(FALSE);

	pMFC_For_CUDAView->UpdateRendering();
}

void CTabPage3::OnBnClickedRadio010()
{
	h_stateOfInteraction = 1+2*10+1*100;
	((CButton *)GetDlgItem(IDC_RADIO00))->SetCheck(FALSE);
	pMFC_For_CUDAView->UpdateRendering();
}

void CTabPage3::OnBnClickedButton3()
{
	// TODO: 在此添加控件通知处理程序代码
	
}


void CTabPage3::OnCbnSelchangefiltertrancfunc()
{
	struct ClassesOfTransfer * p;
	CString str;
	CurrentFilterTransFuncComboxIndex=FilterTransFunc.GetCurSel();
	FilterTransFunc.GetLBText(CurrentFilterTransFuncComboxIndex,str);//获得选中栏的文本内容

	p=ListHead;
	if (ListHead!=NULL)
	{
		do 
		{
			char * theString = (char*)((LPCTSTR)str);

			if (!strcmp(theString,p->name))
			{
				fiterCurrentClass=p;

				//只显示一类band
				memset(h_filterTransferMemory,0,sizeof(float4)*(THRESHOLDMAX+1));

				if (fiterCurrentClass!=NULL && isReadyForRendering)
				{
					for (int i=fiterCurrentClass->controlPointB0;i<fiterCurrentClass->controlPointB3;i++)
					{
						//由于底层融合不一样
						h_filterTransferMemory[i] = h_transferMemory[i];
					}

					updateFilterTransFunc(h_filterTransferMemory, THRESHOLDMAX+1);
				}

				pMFC_For_CUDAView->UpdateRendering();

				//filterClassRatio.SetPos(h_filterTransferMemory[p->controlPointB1].w/h_transferMemory[p->controlPointB1].w*100.0f);
				return;
			}

			p=p->next;

		} while (p!=NULL);
	}

}

void CTabPage3::OnNMCustomdrawfilterclassratio(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);

	//float ratio1 = filterClassRatio.GetPos()/100.0f;

	//if (fiterCurrentClass!=NULL && isReadyForRendering)
	//{
	//	for (int i=fiterCurrentClass->controlPointB0;i<fiterCurrentClass->controlPointB3;i++)
	//	{
	//		//由于底层融合不一样
	//		h_filterTransferMemory[i] = ratio1*h_transferMemory[i];
	//	}

	//	updateFilterTransFunc(h_filterTransferMemory, THRESHOLDMAX+1);

	//	pMFC_For_CUDAView->UpdateRendering();

	//}
	//
	*pResult = 0;
}

void CTabPage3::OnBnClickedRadio1()
{
	if(isReadyForRendering)
	{
		DisablePlane();
		DisableFilter();

		h_stateOfInteraction = 2;
		h_SwitchOfInteraction=true;

		if(!h_ViewMouseForTransformModel || !PhantomOrMouseKey)
		h_ViewMouseForTransformModel= false;

		EnableSuperquadric();

		((CButton *)GetDlgItem(IDC_RADIO100))->SetCheck(true);
		((CButton *)GetDlgItem(IDC_RADIO101))->SetCheck(false);
		((CButton *)GetDlgItem(IDC_RADIO102))->SetCheck(false);
		
		h_SuperquadricParams = make_float3(1.0f,1.0f,0.06f);

		((CButton *)GetDlgItem(IDC_RADIO11))->SetCheck(true);
		((CButton *)GetDlgItem(IDC_RADIO12))->SetCheck(false);
		h_stateOfInteraction = 2+1*10;

		pMFC_For_CUDAView->UpdateRendering();
	}
	
}

void CTabPage3::OnBnClickedRadio100()
{
	// SuperquadricParams e、n 大小
	h_SuperquadricParams = make_float3(1.0f,1.0f,0.06f);
	pMFC_For_CUDAView->UpdateRendering();
}

void CTabPage3::OnBnClickedRadio101()
{
	h_SuperquadricParams = make_float3(0.2f,0.2f,0.0000002f);//立方体
	pMFC_For_CUDAView->UpdateRendering();
}

void CTabPage3::OnBnClickedRadio102()
{
	h_SuperquadricParams = make_float3(1.0f,0.2f,0.0000005f);//圆柱体
	pMFC_For_CUDAView->UpdateRendering();
}

void CTabPage3::OnBnClickedRadio2()
{
	if(isReadyForRendering)
	{
		DisablePlane();
		DisableSuperquadric();

		if(!h_ViewMouseForTransformModel || !PhantomOrMouseKey)
			h_ViewMouseForTransformModel= false;

		EnableFilter();

		h_SwitchOfInteraction=true;
		h_stateOfInteraction = 3;

		CString str;
		struct ClassesOfTransfer * p;
		p=ListHead;

		//清
		FilterTransFunc.EnableWindow(TRUE);
		filterClassRatio.EnableWindow(TRUE);
		FilterTransFunc.ResetContent();
		filterClassRatio.SetPos(100);

		CurrentFilterTransFuncComboxIndex=0;
		if (ListHead!=NULL)
		{
			do 
			{
				//str.Format("%d",p->ID);
				FilterTransFunc.InsertString(CurrentFilterTransFuncComboxIndex,p->name);
				CurrentFilterTransFuncComboxIndex++;
				p=p->next;
			} while (p!=NULL);	
		}

		//初始化
		CurrentFilterTransFuncComboxIndex=0;
		FilterTransFunc.SetCurSel(CurrentFilterTransFuncComboxIndex);
		fiterCurrentClass=ListHead;

		////////////////////////////////////////////////

		if (fiterCurrentClass!=NULL && isReadyForRendering)
		{
			//只显示一类band
			memset(h_filterTransferMemory,0,sizeof(float4)*(THRESHOLDMAX+1));

			for (int i=fiterCurrentClass->controlPointB0;i<fiterCurrentClass->controlPointB3;i++)
			{
				//由于底层融合不一样
				h_filterTransferMemory[i] = h_transferMemory[i];
			}
		}
		updateFilterTransFunc(h_filterTransferMemory, THRESHOLDMAX+1);
		/////////////////////////////////////////////////

		pMFC_For_CUDAView->UpdateRendering();

	}
	else
	{
		FilterTransFunc.EnableWindow(FALSE);
		filterClassRatio.EnableWindow(FALSE);
	}
}

void CTabPage3::OnBnClickedRadio12()
{
	h_stateOfInteraction = 2+2*10;

	if(isReadyForRendering)
	{
		memcpy(h_filterTransferMemory,h_transferMemory,sizeof(float4)*(THRESHOLDMAX+1));

		CString str;
		struct ClassesOfTransfer * p;
		p=ListHead;

		//清
		FilterTransFunc2.EnableWindow(TRUE);
		filterClassRatio2.EnableWindow(TRUE);
		FilterTransFunc2.ResetContent();

		filterClassRatio2.SetPos(100);

		CurrentFilterTransFuncComboxIndex=0;
		if (ListHead!=NULL)
		{
			do 
			{
				//str.Format("%d",p->ID);
				FilterTransFunc2.InsertString(CurrentFilterTransFuncComboxIndex,p->name);
				CurrentFilterTransFuncComboxIndex++;
				p=p->next;
			} while (p!=NULL);	
		}

		//初始化
		CurrentFilterTransFuncComboxIndex=0;
		FilterTransFunc2.SetCurSel(CurrentFilterTransFuncComboxIndex);
		fiterCurrentClass=ListHead;

		updateFilterTransFunc(h_filterTransferMemory, THRESHOLDMAX+1);

	}else
	{
		FilterTransFunc2.EnableWindow(FALSE);
		filterClassRatio2.EnableWindow(FALSE);
	}

	pMFC_For_CUDAView->UpdateRendering();
}

void CTabPage3::OnCbnSelchangefiltertrancfunc2()
{
	struct ClassesOfTransfer * p;
	CString str;
	CurrentFilterTransFuncComboxIndex=FilterTransFunc2.GetCurSel();
	FilterTransFunc2.GetLBText(CurrentFilterTransFuncComboxIndex,str);//获得选中栏的文本内容

	p=ListHead;
	if (ListHead!=NULL)
	{
		do 
		{
			char * theString = (char*)((LPCTSTR)str);

			if (!strcmp(theString,p->name))
			{
				fiterCurrentClass=p;
				filterClassRatio2.SetPos(h_filterTransferMemory[p->controlPointB1].w/h_transferMemory[p->controlPointB1].w*100.0f);
				return;
			}

			p=p->next;

		} while (p!=NULL);	
	}
}

void CTabPage3::OnNMCustomdrawfilterclassratio2(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	
	float ratio2 = filterClassRatio2.GetPos()/100.0f;

	if (fiterCurrentClass!=NULL && isReadyForRendering)
	{
		for (int i=fiterCurrentClass->controlPointB0;i<fiterCurrentClass->controlPointB3;i++)
		{
			h_filterTransferMemory[i].w = ratio2*h_transferMemory[i].w;
		}

		updateFilterTransFunc(h_filterTransferMemory, THRESHOLDMAX+1);

		pMFC_For_CUDAView->UpdateRendering();

	}
	

	*pResult = 0;
}

void CTabPage3::OnBnClickedClear()
{
	InitTabPage3();
	pMFC_For_CUDAView->UpdateRendering();
}

void CTabPage3::OnBnClickedRadio11()
{
	h_stateOfInteraction = 2+1*10;
	pMFC_For_CUDAView->UpdateRendering();
}

void CTabPage3::EnablePlane()
{
	((CButton *)GetDlgItem(IDC_RADIO00))->EnableWindow(true);
	((CButton *)GetDlgItem(IDC_RADIO01))->EnableWindow(true);
	((CButton *)GetDlgItem(IDC_RADIO010))->EnableWindow(true);
	((CButton *)GetDlgItem(IDC_RADIO011))->EnableWindow(true);
	((CButton *)GetDlgItem(IDC_testParams1))->EnableWindow(true);
	((CButton *)GetDlgItem(IDC_testParams2))->EnableWindow(true);
	((CButton *)GetDlgItem(IDC_testParams3))->EnableWindow(true);
}
void CTabPage3::DisablePlane()
{
	((CButton *)GetDlgItem(IDC_RADIO00))->EnableWindow(false);
	((CButton *)GetDlgItem(IDC_RADIO01))->EnableWindow(false);
	((CButton *)GetDlgItem(IDC_RADIO010))->EnableWindow(false);
	((CButton *)GetDlgItem(IDC_RADIO011))->EnableWindow(false);
	((CButton *)GetDlgItem(IDC_testParams1))->EnableWindow(false);
	((CButton *)GetDlgItem(IDC_testParams2))->EnableWindow(false);
	((CButton *)GetDlgItem(IDC_testParams3))->EnableWindow(false);
}
void CTabPage3::EnableSuperquadric()
{
	((CButton *)GetDlgItem(IDC_RADIO100))->EnableWindow(true);
	((CButton *)GetDlgItem(IDC_RADIO101))->EnableWindow(true);
	((CButton *)GetDlgItem(IDC_RADIO102))->EnableWindow(true);
	((CButton *)GetDlgItem(IDC_RADIO11))->EnableWindow(true);
	((CButton *)GetDlgItem(IDC_RADIO12))->EnableWindow(true);
	((CButton *)GetDlgItem(IDC_filterTrancFunc2))->EnableWindow(true);
	((CButton *)GetDlgItem(IDC_filterClassRatio2))->EnableWindow(true);
}
void CTabPage3::DisableSuperquadric()
{
	((CButton *)GetDlgItem(IDC_RADIO100))->EnableWindow(false);
	((CButton *)GetDlgItem(IDC_RADIO101))->EnableWindow(false);
	((CButton *)GetDlgItem(IDC_RADIO102))->EnableWindow(false);
	((CButton *)GetDlgItem(IDC_RADIO11))->EnableWindow(false);
	((CButton *)GetDlgItem(IDC_RADIO12))->EnableWindow(false);
	((CButton *)GetDlgItem(IDC_filterTrancFunc2))->EnableWindow(false);
	((CButton *)GetDlgItem(IDC_filterClassRatio2))->EnableWindow(false);
}
void CTabPage3::EnableFilter()
{
	((CButton *)GetDlgItem(IDC_filterTrancFunc))->EnableWindow(true);
	((CButton *)GetDlgItem(IDC_filterClassRatio))->EnableWindow(true);
}
void CTabPage3::DisableFilter()
{	
	((CButton *)GetDlgItem(IDC_filterTrancFunc))->EnableWindow(false);
	((CButton *)GetDlgItem(IDC_filterClassRatio))->EnableWindow(false);
}