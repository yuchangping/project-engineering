// MainFrm.cpp : implementation of the CMainFrame class

#include "stdafx.h"
#include "MFC_For_CUDA.h"
#include "MFC_For_CUDAView.h"
#include "ControlView.h"
#include "MainFrm.h"
#include "FuncViews.h"
#include <cuda.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CMainFrame

IMPLEMENT_DYNCREATE(CMainFrame, CFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_COMMAND(ID_FILE_OPEN, &CMainFrame::OnFileOpen)
	ON_WM_DESTROY()
	ON_WM_KEYDOWN()
	ON_WM_EXITSIZEMOVE()
END_MESSAGE_MAP()

static UINT indicators[] =
{
	ID_SEPARATOR,           // status line indicator
	ID_INDICATOR_CAPS,
	ID_INDICATOR_NUM,
	ID_INDICATOR_SCRL,
};


// CMainFrame construction/destruction

CMainFrame::CMainFrame()
{
	ratio=1120.0f/1060.0f;
	isSplitter=FALSE;
}

CMainFrame::~CMainFrame()
{
}


int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	//不设置菜单栏
	SetMenu(NULL);

	if (!m_wndToolBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP
		| CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC) ||
		!m_wndToolBar.LoadToolBar(IDR_MAINFRAME))
	{
		TRACE0("Failed to create toolbar\n");
		return -1;      // fail to create
	}

	if (!m_wndStatusBar.Create(this) ||
		!m_wndStatusBar.SetIndicators(indicators,
		  sizeof(indicators)/sizeof(UINT)))
	{
		TRACE0("Failed to create status bar\n");
		return -1;      // fail to create
	}

	// TODO: Delete these three lines if you don't want the toolbar to be dockable
	m_wndToolBar.EnableDocking(CBRS_ALIGN_ANY);
	EnableDocking(CBRS_ALIGN_ANY);
	DockControlBar(&m_wndToolBar);

	return 0;
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	if( !CFrameWnd::PreCreateWindow(cs) )
		return FALSE;
	// TODO: Modify the Window class or styles here by modifying
	//  控制主框架的大小（包含两个视图view）
	
	float xSize=::GetSystemMetrics(SM_CXSCREEN);
	float ySize=::GetSystemMetrics(SM_CYSCREEN);
	
	if(xSize/ySize>ratio)//xSize比较大，受ySize限制
	{
		cs.cx=ySize*ratio;
		cs.cy=ySize;
	}
	else
	{
		cs.cx=xSize;
		cs.cy=xSize/ratio;
	}
	
	cs.x=(xSize-cs.cx)/2;
	cs.y=(ySize-cs.cy)/2;

	return TRUE;
}


// CMainFrame diagnostics

#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CFrameWnd::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CFrameWnd::Dump(dc);
}

#endif //_DEBUG


// CMainFrame message handlers
BOOL CMainFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext)
{
	CRect cr;
	GetClientRect(&cr);
/*
	virtual BOOL CreateView( int row, int col, CRuntimeClass* pViewClass, SIZE sizeInit, CCreateContext* pContext );

	返回值：如果成功则返回非零值；否则返回0。

		参数： row 指定用来放置新视的分隔器窗口行。  
		col 指定用来放置新视的分隔器窗口列。  
		pViewClass 指定新视的CRuntimeClass。  
		sizeInit 指定新视的初始尺寸。  
		pContext 指向用来创建此视的创建环境的指针（通常，该pContext被传递给在其中创建此分隔器窗口的父框架的重载的OnCreateClient成员函数）。  
*/

	if(!splitter.CreateStatic(this,2,1))
		return FALSE;
    splitterChild.CreateStatic(&splitter,1,2,WS_CHILD|WS_VISIBLE|WS_BORDER, splitter.IdFromRowCol(0, 0));
	
    splitterChild.CreateView(0,0,RUNTIME_CLASS(CMFC_For_CUDAView), CSize(cr.Width(),cr.Height()), pContext);
	splitterChild.CreateView(0,1,RUNTIME_CLASS(CControlView), CSize(cr.Width(),cr.Height()), pContext);

	splitter.CreateView(1,0,RUNTIME_CLASS(CFuncViews), CSize(cr.Width(),cr.Height()), pContext);

	isSplitter=TRUE;
	return TRUE;
}

void CMainFrame::OnSize(UINT nType, int cx, int cy)
{
	CFrameWnd::OnSize(nType, cx, cy);

	if (isSplitter && nType!=SIZE_MINIMIZED)
	{ 	
		if(cx*35/112>=350)
		{
			splitterChild.SetColumnInfo(0,cx-350,0);
			splitterChild.SetColumnInfo(1,350,0);
		}
		else
		{
			splitterChild.SetColumnInfo(0,cx*77/112,0);
			splitterChild.SetColumnInfo(1,cx*35/112,0);
		}
		if(cy*25/106>=250)
		{
			splitter.SetRowInfo(0,cy-250,0);
			splitter.SetRowInfo(1,250,0);
		}
		else
		{
			splitter.SetRowInfo(0,cy*81/106,0);
			splitter.SetRowInfo(1,cy*25/106,0);
		}

		splitter.RecalcLayout();//重新计算布局
	}
}


void CMainFrame::OnFileOpen()
{
	CFileDialog fileDlg(TRUE);
	fileDlg.m_ofn.lpstrTitle = "Open File";
	fileDlg.m_ofn.lpstrFilter = "RawData(*.raw)\0*.raw\0All Files(*.*)\0*.*\0\0";
	
	if(fileDlg.DoModal()==IDOK)
	{
		//清空显存空间
		if (isReadyForRendering)
		{
			freeCudaBuffers();

			if(h_transferMemory!=NULL)
				free(h_transferMemory);
			if (h_filterTransferMemory!=NULL)
				free(h_filterTransferMemory);
		}

		FileName=fileDlg.GetFileTitle();
		RawDataPath=fileDlg.GetPathName();

		//获得data的上一级所在的路径
		Path=RawDataPath.Left(RawDataPath.ReverseFind('\\'));
	
		Path=Path.Left(Path.ReverseFind('\\'));
		
		TransferFuncPath=Path+"\\TransferFuncXML\\"+FileName+".xml";
		DefaultTransferFuncPath = Path+"\\TransferFuncXML\\Default.xml";

		ConfigcPath=Path+"\\Config\\"+FileName+".config";

		CStdioFile   configFile; 
		if (configFile.Open( ConfigcPath, CStdioFile::modeReadWrite))
		{
			CString s0,s1,s2,s3,s4,s5,s6;
			configFile.ReadString(s0); 
			AfxExtractSubString(s1,(LPCTSTR)s0,0, 'x');
			AfxExtractSubString(s2,(LPCTSTR)s0,1, 'x');
			AfxExtractSubString(s3,(LPCTSTR)s0,2, 'x');
			#define DATA_LENGTH_X	atoi(s1)
			#define DATA_WIDHT_Y	atoi(s2)
			#define DATA_HEIGHT_Z	atoi(s3)

			configFile.ReadString(s0); 
			AfxExtractSubString(s4,(LPCTSTR)s0,0, 'x');
			AfxExtractSubString(s5,(LPCTSTR)s0,1, 'x');
			AfxExtractSubString(s6,(LPCTSTR)s0,2, 'x');
			#define DATA_INTERVAL_X	atof(s4)
			#define DATA_INTERVAL_Y	atof(s5)
			#define DATA_INTERVAL_Z	atof(s6)

			//////////////////////////////////////////////////////
			float max=fmaxf(DATA_LENGTH_X*DATA_INTERVAL_X, fmaxf(DATA_WIDHT_Y*DATA_INTERVAL_Y, DATA_HEIGHT_Z*DATA_INTERVAL_Z));
			int slice_x=max/DATA_INTERVAL_X;//当小数为0.9等怎么处理
			int slice_y=max/DATA_INTERVAL_Y;
			int slice_z=max/DATA_INTERVAL_Z;

			#define SLICE_ADD_X	(int)((slice_x-DATA_LENGTH_X+1)/2) //+1用于四舍五入 /2说明两边添加 用于居中
			#define SLICE_ADD_Y	(int)((slice_y-DATA_WIDHT_Y+1)/2)
			#define SLICE_ADD_Z	(int)((slice_z-DATA_HEIGHT_Z+1)/2)
			//////////////////////////////////////////////////////

			size_t free, total;
			cudaMemGetInfo(&free, &total);

			if(free > slice_x*slice_y*slice_z*sizeof(voxelBytes))//粗略点
			{
				cudaExtent volumeSize = make_cudaExtent(DATA_LENGTH_X+2*SLICE_ADD_X,DATA_WIDHT_Y+2*SLICE_ADD_Y,DATA_HEIGHT_Z+2*SLICE_ADD_Z);
				voxelBytes * rawData = loadRawFile((LPTSTR)(LPCTSTR)RawDataPath, DATA_LENGTH_X, DATA_WIDHT_Y, DATA_HEIGHT_Z, SLICE_ADD_X, SLICE_ADD_Y, SLICE_ADD_Z);		
				initCuda(rawData, volumeSize);
				cudaMemGetInfo(&free, &total);

				delete(rawData);
			}
			else
			{
				MessageBox("体数据无法一次性载入显存");
				return;
			}


			if(free > 2*sizeof(float4)*(THRESHOLDMAX+1))
			{
				h_transferMemory = (float4 *)malloc(sizeof(float4)*(THRESHOLDMAX+1));
				initTransFunc(h_transferMemory,THRESHOLDMAX+1);
				h_filterTransferMemory = (float4 *)malloc(sizeof(float4)*(THRESHOLDMAX+1));
				initFilterTransFunc(h_filterTransferMemory,THRESHOLDMAX+1);
			}
			else
			{
				MessageBox("传递函数无法一次性载入显存");
				return;
			}

			ReInit();

			CMFC_For_CUDAView * temp=(CMFC_For_CUDAView *)splitterChild.GetPane(0,0);
			temp->OnRendering();

			CControlView *pControlView=(CControlView *)splitterChild.GetPane(0,1);
			if(FALSE==pControlView->GetControlTab1()->LoadTransferConfig((LPTSTR)(LPCTSTR)TransferFuncPath))
			{
				MessageBox("默认传递函数");
				pControlView->GetControlTab1()->LoadTransferConfig((LPTSTR)(LPCTSTR)DefaultTransferFuncPath);
			}

			configFile.Close(); 

		}else
		{
			MessageBox("找不到相应的文件配置格式");
			isReadyForRendering = FALSE; 
		}	
	}
}


//定义成全局的指针释放
void CMainFrame::OnDestroy()
{
	CFrameWnd::OnDestroy();

	//销毁链表和当前类
	if (CurrentClass!=NULL)
	{
		CurrentClass=NULL;
	}
	if (ListHead!=NULL)
	{
		struct ClassesOfTransfer * p;
		p = ListHead;
		while(p!=NULL)
		{
			ListHead = p->next;

			//先销毁结构体中的char*
			if (p->name!=NULL)
			{
				free(p->name);
			}

			free(p);
			p = ListHead;
		}
	}

	//释放GPU cuda端开辟的空间
	if (isReadyForRendering)
	{
		freeCudaBuffers();
	}
}

void CMainFrame::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	CMFC_For_CUDAView * temp=(CMFC_For_CUDAView *)splitterChild.GetPane(0,0);

	switch(nChar)
	{
		case 'W':
			if(GetAsyncKeyState(VK_LSHIFT))
				viewTranslation.y += 0.05f;//shift+W :上移
			else
				viewRotation.x -= 0.6f;
			temp->UpdateRendering();
			break;
		case 'S':
			if(GetAsyncKeyState(VK_LSHIFT))
				viewTranslation.y -= 0.05f;//shift+S :下移
			else
				viewRotation.x += 0.6f;
			temp->UpdateRendering();
			break;
		case 'A':
			if(GetAsyncKeyState(VK_LSHIFT))
				viewTranslation.x -= 0.05f;//shift+A :左移
			else
				viewRotation.y -= 0.6f;
			temp->UpdateRendering();
			break;
		case 'D':
			if(GetAsyncKeyState(VK_LSHIFT))
				viewTranslation.x += 0.05f;//shift+D :右移
			else
				viewRotation.y += 0.6f;
			temp->UpdateRendering();
			break;
		case 'Q':
			viewTranslation.z -= 0.05f;//shift+Q :缩小
			temp->UpdateRendering();
			break;
		case 'E':
			viewTranslation.z += 0.05f;//shift+E :放大
			temp->UpdateRendering();
			break;
	}

	CFrameWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}

BOOL CMainFrame::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message==WM_KEYDOWN)
    {
		OnKeyDown(pMsg->wParam, LOWORD(pMsg->lParam), HIWORD(pMsg->lParam));
    }

	return CFrameWnd::PreTranslateMessage(pMsg);
}


void CMainFrame::ReInit()
{			
	stateChanged = false;
	isReadyForRendering = FALSE;

	h_transferOffset = 0.0f;
	h_transferScale = 1.0f;

	//物体模型不变，同时控制视点的变化模拟物体运动
	viewTranslation = make_float3(0.0f, 0.0f, -4.0f);
	viewRotation = make_float3(0.0f, 0.0f, 0.0f);

	CControlView *pControlView=(CControlView *)splitterChild.GetPane(0,1);
	pControlView->InitControlView();
}


void CMainFrame::OnExitSizeMove()
{
	if (isReadyForRendering)
	{
		CFuncViews *pFuncViews=(CFuncViews *)splitter.GetPane(1,0);
		CMFC_For_CUDAView *pMFC_For_CUDAView=(CMFC_For_CUDAView *)splitterChild.GetPane(0,0);
		pFuncViews->DrawTransferView(ListHead);
		pMFC_For_CUDAView->UpdateRendering();//问题出在了这
	}
	CFrameWnd::OnExitSizeMove();
}