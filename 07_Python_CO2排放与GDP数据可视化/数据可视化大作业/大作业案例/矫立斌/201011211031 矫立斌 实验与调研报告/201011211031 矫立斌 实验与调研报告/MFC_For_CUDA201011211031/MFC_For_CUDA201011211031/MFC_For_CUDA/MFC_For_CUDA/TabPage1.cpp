// TabPage1.cpp : 实现文件

#include "stdafx.h"
#include "MFC_For_CUDA.h"
#include "TabPage1.h"
#include "DialogForEnterClassName.h"
#include "DialogForModifyClassName.h"
#import  <msxml3.dll>
using namespace MSXML2;


float *original_alpha, *original_importance;

// CTabPage1 对话框

IMPLEMENT_DYNAMIC(CTabPage1, CDialog)

CTabPage1::CTabPage1(CWnd* pParent /*=NULL*/)
	: CDialog(CTabPage1::IDD, pParent)
{
	pMainFrame=NULL;
	pFuncViews=NULL;
	pMFC_For_CUDAView=NULL;

	PathXML="d:\\默认.xml";
	colorref=RGB(255,255,255);
}

CTabPage1::~CTabPage1()
{	
}

void CTabPage1::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ClassID, ClassID);
	DDX_Control(pDX, IDC_SLIDERB0, b0);
	DDX_Control(pDX, IDC_SLIDERB1, b1);
	DDX_Control(pDX, IDC_SLIDERB2, b2);
	DDX_Control(pDX, IDC_SLIDERB3, b3);
	DDX_Control(pDX, IDC_SLIDERAlpha, Calpha);
	DDX_Control(pDX, IDC_SLIDERImportance, Cimportance);
	DDX_Control(pDX, IDC_SLIDERRefraction, Crefraction);
}
BEGIN_MESSAGE_MAP(CTabPage1, CDialog)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_SetColor, &CTabPage1::OnBnClickedSetcolor)

	ON_CBN_SELCHANGE(IDC_ClassID, &CTabPage1::OnCbnSelchangeClassID)
		
	ON_BN_CLICKED(IDC_LoadTransferConfig, &CTabPage1::OnBnClickedLoadtransferconfig)
	ON_BN_CLICKED(IDC_SaveTransferConfig, &CTabPage1::OnBnClickedSavetransferconfig)

	ON_BN_CLICKED(IDC_Delete, &CTabPage1::OnBnClickedDelete)
	ON_BN_CLICKED(IDC_Add, &CTabPage1::OnBnClickedAdd)
	
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDERB0, &CTabPage1::OnNMCustomdrawSliderb0)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDERB1, &CTabPage1::OnNMCustomdrawSliderb1)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDERB2, &CTabPage1::OnNMCustomdrawSliderb2)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDERB3, &CTabPage1::OnNMCustomdrawSliderb3)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDERAlpha, &CTabPage1::OnNMCustomdrawSlideralpha)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDERImportance, &CTabPage1::OnNMCustomdrawSliderimportance)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDERRefraction, &CTabPage1::OnNMCustomdrawSliderrefraction)
	
	ON_BN_CLICKED(IDC_modifyClassName, &CTabPage1::OnBnClickedmodifyclassname)
END_MESSAGE_MAP()

//函数说明：CTabPage1 初始化对话框窗口
BOOL CTabPage1::OnInitDialog()
{
	CDialog::OnInitDialog();

	//获得静态分割窗口的其他两个子窗口对象
	pMainFrame=(CMainFrame*)AfxGetMainWnd();
	pFuncViews=(CFuncViews *)(pMainFrame->splitter).GetPane(1,0);
	pMFC_For_CUDAView=(CMFC_For_CUDAView *)(pMainFrame->splitterChild).GetPane(0,0);

	InitTabPage1();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}


//************************************************************************************************start:读存XML
/*
//XMLNodeAttrs->get_item(j,&XMLNode);//获得某个属性;
//CString T1 = (char*)(_bstr_t)XMLNode->nodeName;
//CString T2 = (char*)(_bstr_t)XMLNode->text;
http://msdn.microsoft.com/zh-cn/library/microsoft.office.interop.infopath.xml.ixmldomnode_members.aspx
*/
void CTabPage1::OnBnClickedLoadtransferconfig()
{
	CFileDialog fileDlg(TRUE);
	fileDlg.m_ofn.lpstrTitle = "Open XML";
	fileDlg.m_ofn.lpstrFilter = "XML(*.xml)\0*.xml\0All Files(*.*)\0*.*\0\0";

	if(fileDlg.DoModal()==IDOK)
	{
		CString t=fileDlg.GetPathName();
		PathXML=(LPTSTR)(LPCTSTR)t;
		LoadTransferConfig(PathXML);
		
	}else return;
}

bool CTabPage1::LoadTransferConfig(char * PathXML)
{
	::CoInitialize(NULL);
	MSXML2::IXMLDOMDocumentPtr XMLDoc; 
	HRESULT HR = XMLDoc.CreateInstance(__uuidof(MSXML2::DOMDocument30));
	if(!SUCCEEDED(HR))
	{
		MessageBox("HRESULT:faild!!");
		return FALSE;
	}

	if (XMLDoc->load(PathXML)==NULL)
	{
		return FALSE;
	}

	MSXML2::IXMLDOMElementPtr XMLRootNode;
	MSXML2::IXMLDOMNodeListPtr XMLChildNodes; //某个节点的字节点
	MSXML2::IXMLDOMNamedNodeMapPtr XMLNodeAttrs;//某个节点的所有属性;
	MSXML2::IXMLDOMNodePtr XMLNode;

	XMLRootNode = XMLDoc->GetdocumentElement();//获得根节点;
	XMLRootNode->get_childNodes(&XMLChildNodes);//获得根节点的所有子节点;
	long XMLChildNodesNum,AttrsNum;
	XMLChildNodes->get_length(&XMLChildNodesNum);//获得所有子节点的个数;

	ClassesNum=XMLChildNodesNum;//分类的数目

	struct ClassesOfTransfer * p1,* p2=NULL;
	p1=new struct ClassesOfTransfer;

	//清空链表和当前类的数据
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

	original_alpha = new float[ClassesNum];
	original_importance = new float[ClassesNum];

	for(int i=0;i<ClassesNum;i++)
	{
		XMLChildNodes->get_item(i,&XMLNode);//获得某个子节点;
		XMLNode->get_attributes(&XMLNodeAttrs);//获得某个节点的所有属性;
		XMLNodeAttrs->get_length(&AttrsNum);//获得所有属性的个数;

		//XMLNodeAttrs->get_item(0,&XMLNode);
		//p1->ID=XMLNode->nodeValue;

		//if (p1->ID > InitIDForAdd)
		//{
		//	InitIDForAdd=p1->ID;
		//	//CString str;
		//	//str.Format("%d",InitIDForAdd);
		//	//MessageBox(str);
		//}

		XMLNodeAttrs->get_item(0,&XMLNode);
		//XMLNode->nodeValue;//Object
		string s=(XMLNode->text);//string
		p1->name=new char[s.size()+1];
		strcpy(p1->name,s.c_str()); 
		XMLNodeAttrs->get_item(1,&XMLNode);
		p1->r=XMLNode->nodeValue;
		XMLNodeAttrs->get_item(2,&XMLNode);
		p1->g=XMLNode->nodeValue;
		XMLNodeAttrs->get_item(3,&XMLNode);
		p1->b=XMLNode->nodeValue;
		XMLNodeAttrs->get_item(4,&XMLNode);
		p1->controlPointB0=XMLNode->nodeValue;
		XMLNodeAttrs->get_item(5,&XMLNode);
		p1->controlPointB1=XMLNode->nodeValue;
		XMLNodeAttrs->get_item(6,&XMLNode);
		p1->controlPointB2=XMLNode->nodeValue;
		XMLNodeAttrs->get_item(7,&XMLNode);
		p1->controlPointB3=XMLNode->nodeValue;
		XMLNodeAttrs->get_item(8,&XMLNode);
		p1->alpha=XMLNode->nodeValue;
		original_alpha[i] = p1->alpha;
		XMLNodeAttrs->get_item(9,&XMLNode);
		p1->importance=XMLNode->nodeValue;
		original_importance[i] = p1->importance;
		XMLNodeAttrs->get_item(10,&XMLNode);
		p1->refraction=XMLNode->nodeValue;

		if(0==i) ListHead=p1;
		else p2->next=p1;
		p2=p1;
		p1=new struct ClassesOfTransfer;
	}

	delete(p1);

	if(XMLNode!=NULL) XMLNode.Release();
	if(XMLNodeAttrs!=NULL) XMLNodeAttrs.Release();
	if(XMLChildNodes!=NULL) XMLChildNodes.Release();
	if(XMLRootNode!=NULL) XMLRootNode.Release();
	XMLDoc.Release();
	::CoUninitialize();

	//combo 控件初始化
	CString str;
	struct ClassesOfTransfer * p;
	p=ListHead;
	ClassID.ResetContent();
	
	CurrentComboxIndex=0;
	if (ListHead!=NULL)
	{
		do 
		{
			//str.Format("%d",p->ID);
			ClassID.InsertString(CurrentComboxIndex,p->name);
			CurrentComboxIndex++;
			p=p->next;
		} while (p!=NULL);	
	}

	//初始化
	CurrentComboxIndex=0;
	ClassID.SetCurSel(CurrentComboxIndex);
	CurrentClass=ListHead;
	UpdateCurrentClassAttrs(CurrentClass);
	return TRUE;
}

void CTabPage1::OnBnClickedSavetransferconfig()
{
	CFileDialog fileDlg(FALSE);
	fileDlg.m_ofn.lpstrTitle = "Save XML";
	fileDlg.m_ofn.lpstrFilter = "XML(*.xml)\0*.xml\0";

	::CoInitialize(NULL);
	MSXML2::IXMLDOMDocumentPtr XMLDoc;
	MSXML2::IXMLDOMElementPtr XMLRootNode;

	HRESULT HR = XMLDoc.CreateInstance(__uuidof(MSXML2::DOMDocument30));
	if(!SUCCEEDED(HR))
	{
		MessageBox("HRESULT:faild!!");
		return;
	}
	XMLRootNode = XMLDoc->createElement("TransferFunc");

	struct ClassesOfTransfer * p;
	p=ListHead;
	if (ListHead!=NULL)
	{
		XMLDoc->appendChild(XMLRootNode);
		MSXML2::IXMLDOMElementPtr XMLChildNodes;
		do 
		{
			XMLChildNodes = XMLDoc->createElement((_bstr_t)("Class"));
			//XMLChildNodes->setAttribute("ID",p->ID);
			XMLChildNodes->setAttribute("name",p->name);
			XMLChildNodes->setAttribute("R",p->r);
			XMLChildNodes->setAttribute("G",p->g);
			XMLChildNodes->setAttribute("B",p->b);
			XMLChildNodes->setAttribute("controlPointB0",p->controlPointB0);
			XMLChildNodes->setAttribute("controlPointB1",p->controlPointB1);
			XMLChildNodes->setAttribute("controlPointB2",p->controlPointB2);
			XMLChildNodes->setAttribute("controlPointB3",p->controlPointB3);
			XMLChildNodes->setAttribute("alpha",p->alpha);
			XMLChildNodes->setAttribute("importance",p->importance);
			XMLChildNodes->setAttribute("refraction",p->refraction);
			XMLRootNode->appendChild(XMLChildNodes);

			p=p->next;
		} while (p!=NULL);	

		XMLChildNodes.Release();
	}

	if (XMLRootNode!=NULL)
	{
		XMLRootNode.Release();
	}

	if(fileDlg.DoModal()==IDOK)
	{
		CString t=fileDlg.GetPathName()+ ".xml";
		PathXML=(LPTSTR)(LPCTSTR)t;
		XMLDoc->save(PathXML);
	}

	XMLDoc.Release();
	::CoUninitialize();
}
//////////////////////////////////////////////////////////////////////////////////////////////end:读存XML

//*********************************************************start:链表的添加删除操作
void CTabPage1::OnBnClickedAdd()
{
	CDialogForEnterClassName dlgForEnterClassName;
	if(dlgForEnterClassName.DoModal()==IDOK)
	{
		//添加新建类的名字
		CString str=dlgForEnterClassName.GetNewClassName();

		//过滤首尾空格
		str.TrimLeft(' ');
		str.TrimRight(' ');

		//需要判断新建名非空且不存在重复
		if(!VerifyClassName(str))
			return;	

		struct ClassesOfTransfer * p;
		struct ClassesOfTransfer * added=new struct ClassesOfTransfer;

		if (ListHead!=NULL)
		{	
			string s= str.GetBuffer(0); 
			added->name=new char[s.size()+1];
			strcpy(added->name,s.c_str());

			//插入到当前之后
			p=CurrentClass->next;
			CurrentClass->next=added;
			added->next=p;
			CurrentClass=added;

			CurrentComboxIndex++;
			ClassID.InsertString(CurrentComboxIndex,added->name);
		}
		else 
		{
			//当列表为空：添加的项为列表头,combox显示第一项
			ListHead=added;
			
			string s= str.GetBuffer(0); 
			added->name=new char[s.size()+1];
			strcpy(added->name,s.c_str());

			CurrentClass=ListHead;
			CurrentComboxIndex=0;
			ClassID.InsertString(CurrentComboxIndex,added->name);
		}

		ClassID.SetCurSel(CurrentComboxIndex);
		UpdateCurrentClassAttrs(CurrentClass);
		ClassesNum++;
	}
	else 
		return;
}


void CTabPage1::OnBnClickedDelete()
{
	struct ClassesOfTransfer *p1, *p2;
	if (ListHead==NULL)
	{
		return;
	}
	p1=ListHead;
	while(p1->next!=NULL && strcmp(CurrentClass->name,p1->name))//p1指向的不是所要找的结点，并且后面还有结点
	{
		p2=p1;
		p1=p1->next;//p1后移一个结点
	}
	if (!strcmp(CurrentClass->name,p1->name))//找到了
	{
		if (p1==ListHead)
		{
			ListHead=p1->next;//若p1指向的是首节点，把第二个结点地址赋予head
			CurrentClass=ListHead;
			//Combox删除头节点的类名
			ClassID.DeleteString(CurrentComboxIndex);
			CurrentComboxIndex=0;
		}
		else 
		{
			p2->next=p1->next;
			CurrentClass=p2;
			//Combox显示的是删除点前的那个类名
			ClassID.DeleteString(CurrentComboxIndex);
			CurrentComboxIndex--;
		}

		ClassID.SetCurSel(CurrentComboxIndex);
		UpdateCurrentClassAttrs(CurrentClass);

		ClassesNum--;
		
		delete(p1->name);
		delete(p1);
	}
}
////////////////////////////////////////////////////////////////////end:链表的添加删除操作



//**slider说明：以下的函数在初始化的时候就被调用一次
//*****************************************************************************************start:slider控制
void CTabPage1::OnNMCustomdrawSliderb0(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);

	if (CurrentClass!=NULL)
	{
		CurrentClass->controlPointB0=b0.GetPos();
		CString str;
		str.Format("%d",CurrentClass->controlPointB0);
		GetDlgItem(IDC_EDITb0)->SetWindowText(str);

		UpdateTransferViewAndRendering();
	}

	*pResult = 0;
}
void CTabPage1::OnNMCustomdrawSliderb1(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	if (CurrentClass!=NULL)
	{
		CurrentClass->controlPointB1=b1.GetPos();
		CString str;
		str.Format("%d",CurrentClass->controlPointB1);
		GetDlgItem(IDC_EDITb1)->SetWindowText(str);

		UpdateTransferViewAndRendering();
	}

	*pResult = 0;
}
void CTabPage1::OnNMCustomdrawSliderb2(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	if (CurrentClass!=NULL)
	{
		CurrentClass->controlPointB2=b2.GetPos();
		CString str;
		str.Format("%d",CurrentClass->controlPointB2);
		GetDlgItem(IDC_EDITb2)->SetWindowText(str);

		UpdateTransferViewAndRendering();
	}

	*pResult = 0;
}
void CTabPage1::OnNMCustomdrawSliderb3(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	if (CurrentClass!=NULL)
	{
		CurrentClass->controlPointB3=b3.GetPos();
		CString str;
		str.Format("%d",CurrentClass->controlPointB3);
		GetDlgItem(IDC_EDITb3)->SetWindowText(str);

		UpdateTransferViewAndRendering();
	}
	
	*pResult = 0;
}
void CTabPage1::OnNMCustomdrawSlideralpha(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	if (CurrentClass!=NULL)
	{
		CurrentClass->alpha=1.0f-Calpha.GetPos()/100.0f;
		CString str;
		str.Format("%2.2f",CurrentClass->alpha);
		GetDlgItem(IDC_EDITAlpha)->SetWindowText(str);

		UpdateTransferViewAndRendering();
	}

	*pResult = 0;
}
void CTabPage1::OnNMCustomdrawSliderimportance(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	//struct ClassesOfTransfer *p = ListHead;
	//int currentNum = 0;
	//while (p != CurrentClass)
	//{
	//	currentNum++;
	//	p = p->next;
	//}
	//if (CurrentClass!=NULL)
	//{
	//	CurrentClass->importance=1.0f-Cimportance.GetPos()/100.0f;

	//	//添加的代码
	//	CurrentClass->alpha = CurrentClass->importance*(1.0f-CurrentClass->alpha)+original_alpha[currentNum];
	//	struct ClassesOfTransfer *tmp = ListHead;
	//	int i = 0;
	//	while(tmp != NULL)
	//	{
	//		if(tmp != CurrentClass)
	//		{
	//			if(i != currentNum)
	//			{
	//				tmp->importance = 1.0f-CurrentClass->importance;
	//				tmp->alpha = original_alpha[i]-(1.0f-CurrentClass->importance)*tmp->alpha;
	//			}
	//			i++;
	//		}
	//		tmp = tmp->next;
	//	}
	if(CurrentClass != NULL)
	{
		CurrentClass->importance=1.0f-Cimportance.GetPos()/100.0f;
		CurrentClass->alpha = CurrentClass->importance;
		struct ClassesOfTransfer *tmp = ListHead;
		while(tmp != NULL)
		{
			if(tmp != CurrentClass)
			{
				tmp->alpha = 1.0f-CurrentClass->importance;
				if(tmp->alpha == 0.0f)
					tmp->alpha = 0.1f;
			}
			tmp = tmp->next;
		}


		CString str;
		str.Format("%2.2f",CurrentClass->importance);
		GetDlgItem(IDC_EDITImportance)->SetWindowText(str);

		UpdateTransferViewAndRendering();
	}
	
	*pResult = 0;
}
void CTabPage1::OnNMCustomdrawSliderrefraction(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	if (CurrentClass!=NULL)
	{
		CurrentClass->refraction=1.0f-Crefraction.GetPos()/100.0f;
		CString str;
		str.Format("%2.2f",CurrentClass->refraction);
		GetDlgItem(IDC_EDITRefraction)->SetWindowText(str);

		UpdateTransferViewAndRendering();
	}

	*pResult = 0;
}
///////////////////////////////////////////////////////////////////////////////////////////////end:slider控制

//************************************************************************start:文本框显示调色板所选取的颜色
HBRUSH CTabPage1::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	if((pWnd->GetDlgCtrlID()==IDC_EDITColor) && (nCtlColor == CTLCOLOR_EDIT))
	{
		pDC->SetBkColor(colorref);        
		EditBrush = ::CreateSolidBrush(colorref);
		return EditBrush;     //作为约定，返回背景色对应的刷子句柄
	}

	return hbr;
}
void CTabPage1::OnBnClickedSetcolor()
{
	
	if(IDOK==Setcolor.DoModal())
	{
		colorref=Setcolor.GetColor();
		if (ListHead==NULL) 
			return;
		CurrentClass->r=GetRValue(colorref);
		CurrentClass->g=GetGValue(colorref);
		CurrentClass->b=GetBValue(colorref);

		CString str;
		str.Format("%d",CurrentClass->r);
		GetDlgItem(IDC_EDITColorR)->SetWindowText(str);
		str.Format("%d",CurrentClass->g);
		GetDlgItem(IDC_EDITColorG)->SetWindowText(str);
		str.Format("%d",CurrentClass->b);
		GetDlgItem(IDC_EDITColorB)->SetWindowText(str);
		
		GetDlgItem(IDC_EDITColor)->Invalidate();
		GetDlgItem(IDC_EDITColor)->UpdateWindow();

		UpdateTransferViewAndRendering();
	}
}
//////////////////////////////////////////////////////////////////end:文本框显示调色板所选取的颜色

//函数说明：当切换combox，选出当前的类进行一下步操作
void CTabPage1::OnCbnSelchangeClassID()
{
	struct ClassesOfTransfer * p;
	CString str;
	CurrentComboxIndex=ClassID.GetCurSel();
	ClassID.GetLBText(CurrentComboxIndex,str);//获得选中栏的文本内容

	p=ListHead;
	if (ListHead!=NULL)
	{
		do 
		{
			char * theString = (char*)((LPCTSTR)str);

			if (!strcmp(theString,p->name))
			{
				CurrentClass=p;
				UpdateCurrentClassAttrs(CurrentClass);
				return;
			}

			p=p->next;

		} while (p!=NULL);	
	}
}

//要求输入非空且没有重复
bool CTabPage1::VerifyClassName(CString str)
{

	if(str.IsEmpty())
	{
		MessageBox("类名不能为空");
		return false;
	}

	struct ClassesOfTransfer * p;
	p=ListHead;
	if (ListHead!=NULL)
	{
		do 
		{
			char * temp = (char*)((LPCTSTR)str);

			if (!strcmp(str,p->name))
			{
				MessageBox("该类名已被使用");
				return false;
			}
			p=p->next;

		} while (p!=NULL);	
	}

	return true;
}


void CTabPage1::UpdateCurrentClassAttrs(ClassesOfTransfer *Current)
{
	if(Current !=NULL)
	{
		CString str;
		//显示文本框中的内容
		//GetDlgItem(IDC_EDITClassName)->SetWindowText(Current->name);
		str.Format("%d",Current->controlPointB0);
		GetDlgItem(IDC_EDITb0)->SetWindowText(str);
		str.Format("%d",Current->controlPointB1);
		GetDlgItem(IDC_EDITb1)->SetWindowText(str);
		str.Format("%d",Current->controlPointB2);
		GetDlgItem(IDC_EDITb2)->SetWindowText(str);
		str.Format("%d",Current->controlPointB3);
		GetDlgItem(IDC_EDITb3)->SetWindowText(str);
		str.Format("%2.2f",Current->alpha);
		GetDlgItem(IDC_EDITAlpha)->SetWindowText(str);
		str.Format("%2.2f",Current->importance);
		GetDlgItem(IDC_EDITImportance)->SetWindowText(str);
		str.Format("%2.2f",Current->refraction);
		GetDlgItem(IDC_EDITRefraction)->SetWindowText(str);
		str.Format("%d",Current->r);
		GetDlgItem(IDC_EDITColorR)->SetWindowText(str);
		str.Format("%d",Current->g);
		GetDlgItem(IDC_EDITColorG)->SetWindowText(str);
		str.Format("%d",Current->b);
		GetDlgItem(IDC_EDITColorB)->SetWindowText(str);

		//控制滑块的位置
		//ThresholdMax=255
		b0.SetPos(Current->controlPointB0);
		b1.SetPos(Current->controlPointB1);
		b2.SetPos(Current->controlPointB2);
		b3.SetPos(Current->controlPointB3);
		//20
		//Calpha.SetPos((int)((1.0f-Current->Calpha)*20.0f));//会出错，小于0.25的都变成0.25
		float temp=(1.0f-Current->alpha)*100.0f;
		Calpha.SetPos(temp);
		temp = (1.0f-Current->importance)*100.0f;
		Cimportance.SetPos(temp);
		Crefraction.SetPos((float)((1.0f-Current->refraction)*100.0f));
		colorref=RGB(Current->r,Current->g,Current->b);
		GetDlgItem(IDC_EDITColor)->Invalidate();
		GetDlgItem(IDC_EDITColor)->UpdateWindow();
	}
	else
	{
		ClassID.ResetContent();
		//GetDlgItem(IDC_EDITClassName)->SetWindowText("");
		GetDlgItem(IDC_EDITb0)->SetWindowText("");
		GetDlgItem(IDC_EDITb1)->SetWindowText("");
		GetDlgItem(IDC_EDITb2)->SetWindowText("");
		GetDlgItem(IDC_EDITb3)->SetWindowText("");
		GetDlgItem(IDC_EDITAlpha)->SetWindowText("");
		GetDlgItem(IDC_EDITImportance)->SetWindowText("");
		GetDlgItem(IDC_EDITRefraction)->SetWindowText("");
		GetDlgItem(IDC_EDITColorR)->SetWindowText("");
		GetDlgItem(IDC_EDITColorG)->SetWindowText("");
		GetDlgItem(IDC_EDITColorB)->SetWindowText("");

		b0.SetPos(0);
		b1.SetPos(0);
		b2.SetPos(0);
		b3.SetPos(0);
		Calpha.SetPos(0);
		Cimportance.SetPos(0);
		Crefraction.SetPos(0);
		colorref=RGB(0,0,0);
		GetDlgItem(IDC_EDITColor)->Invalidate();
		GetDlgItem(IDC_EDITColor)->UpdateWindow();
	}
	
	UpdateTransferViewAndRendering();
}


//函数说明：用于更新绘制窗口和传递函数视窗
void CTabPage1::UpdateTransferViewAndRendering()
{
	pFuncViews->DrawTransferView(ListHead);

	//绘制窗口提供刷新的前提是，该窗口已经准备好提供绘制功能了
	if (isReadyForRendering)
	{
		pMFC_For_CUDAView->UpdateRendering();//问题出在了这
	}
}

void CTabPage1::InitTabPage1()
{
	//关于传递函数分类
	ClearList();

	//slider的初始化
	//控制点
	b0.SetRange(0,THRESHOLDMAX);
	b1.SetRange(0,THRESHOLDMAX);
	b2.SetRange(0,THRESHOLDMAX);
	b3.SetRange(0,THRESHOLDMAX);
	//影响因子
	Calpha.SetRange(0,100);
	Cimportance.SetRange(0,100);
	Crefraction.SetRange(0,100);

	CurrentComboxIndex=0;
}


void CTabPage1::ClearList()
{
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
		ListHead = NULL;
	}
	ClassesNum = 0;
}


void CTabPage1::OnBnClickedmodifyclassname()
{
	if(ListHead!=NULL)
	{
		CString oldstr;
		ClassID.GetLBText(CurrentComboxIndex,oldstr);

		CDialogForModifyClassName dlgForModifyClassName(oldstr);
		if(dlgForModifyClassName.DoModal()==IDOK)
		{
			CString str=dlgForModifyClassName.GetModifyClassName();

			//过滤首尾空格
			str.TrimLeft(' ');
			str.TrimRight(' ');

			char *stra = (char*)((LPCTSTR)oldstr);
			char *strb = (char*)((LPCTSTR)str);
			if(strcmp(stra,strb))
			{
				//需要判断新建名非空且不存在重复
				if(VerifyClassName(str))
				{
					ClassID.DeleteString(CurrentComboxIndex);
					ClassID.InsertString(CurrentComboxIndex,str);
					ClassID.SetCurSel(CurrentComboxIndex);

					//更新到列表类名中
					strb=CurrentClass->name;
					string s= str.GetBuffer(0); 
					CurrentClass->name=new char[s.size()+1];
					strcpy(CurrentClass->name,s.c_str());
					free(strb);
				}		
			}
		}
	}
}
