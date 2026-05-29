// DialogForModifyClassName.cpp : 实现文件
//

#include "stdafx.h"
#include "MFC_For_CUDA.h"
#include "DialogForModifyClassName.h"
#include "TabPage1.h"


// CDialogForModifyClassName 对话框

IMPLEMENT_DYNAMIC(CDialogForModifyClassName, CDialog)

CDialogForModifyClassName::CDialogForModifyClassName(CString initString,CWnd* pParent /*=NULL*/)
	: CDialog(CDialogForModifyClassName::IDD, pParent)
{
	modifyClassName=initString;
}

CDialogForModifyClassName::~CDialogForModifyClassName()
{
}

void CDialogForModifyClassName::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDialogForModifyClassName, CDialog)
	ON_BN_CLICKED(IDOK, &CDialogForModifyClassName::OnBnClickedOk)
END_MESSAGE_MAP()


// CDialogForModifyClassName 消息处理程序

void CDialogForModifyClassName::OnBnClickedOk()
{
	GetDlgItem(IDC_modifyClassName)->GetWindowText(modifyClassName);
	OnOK();
}

BOOL CDialogForModifyClassName::OnInitDialog()
{
	CDialog::OnInitDialog();

	SetDlgItemText(IDC_modifyClassName, _T(modifyClassName));

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

CString CDialogForModifyClassName::GetModifyClassName()
{
	return modifyClassName;
}