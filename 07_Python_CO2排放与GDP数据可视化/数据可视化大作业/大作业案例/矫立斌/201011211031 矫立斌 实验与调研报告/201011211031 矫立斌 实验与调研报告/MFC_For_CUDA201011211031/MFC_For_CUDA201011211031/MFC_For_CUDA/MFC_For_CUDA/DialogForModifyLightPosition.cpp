// DialogForModifyLightPosition.cpp : 实现文件
//

#include "stdafx.h"
#include "MFC_For_CUDA.h"
#include "DialogForModifyLightPosition.h"


// CDialogForModifyLightPosition 对话框

IMPLEMENT_DYNAMIC(CDialogForModifyLightPosition, CDialog)

CDialogForModifyLightPosition::CDialogForModifyLightPosition(float3 pos, CWnd* pParent /*=NULL*/)
	: CDialog(CDialogForModifyLightPosition::IDD, pParent)
{
	enterPos=pos;
}

CDialogForModifyLightPosition::~CDialogForModifyLightPosition()
{
}

void CDialogForModifyLightPosition::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDialogForModifyLightPosition, CDialog)
	ON_BN_CLICKED(IDOK, &CDialogForModifyLightPosition::OnBnClickedOk)
END_MESSAGE_MAP()


// CDialogForModifyLightPosition 消息处理程序

float3 CDialogForModifyLightPosition::GetPos()
{
	return enterPos;
}

void CDialogForModifyLightPosition::OnBnClickedOk()
{
	CString str;
	GetDlgItem(IDC_enterPos_X)->GetWindowText(str);
	enterPos.x=atof((LPCSTR)str);
	GetDlgItem(IDC_enterPos_Y)->GetWindowText(str);
	enterPos.y=atof((LPCSTR)str);
	GetDlgItem(IDC_enterPos_Z)->GetWindowText(str);
	enterPos.z=atof((LPCSTR)str);

	OnOK();
}

void CDialogForModifyLightPosition::PreInitDialog()
{
	CString str;
	str.Format( "%2.2f ",enterPos.x);
	SetDlgItemText(IDC_enterPos_X, _T(str));
	str.Format( "%2.2f ",enterPos.y);
	SetDlgItemText(IDC_enterPos_Y, _T(str));
	str.Format( "%2.2f ",enterPos.z);
	SetDlgItemText(IDC_enterPos_Z, _T(str));

	CDialog::PreInitDialog();
}
