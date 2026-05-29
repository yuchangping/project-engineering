// DialogForEnterClassName.cpp : 实现文件
//

#include "stdafx.h"
#include "MFC_For_CUDA.h"
#include "DialogForEnterClassName.h"


// CDialogForEnterClassName 对话框

IMPLEMENT_DYNAMIC(CDialogForEnterClassName, CDialog)

CDialogForEnterClassName::CDialogForEnterClassName(CWnd* pParent /*=NULL*/)
	: CDialog(CDialogForEnterClassName::IDD, pParent)
{

}

CDialogForEnterClassName::~CDialogForEnterClassName()
{
}

void CDialogForEnterClassName::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDialogForEnterClassName, CDialog)
	ON_BN_CLICKED(IDOK, &CDialogForEnterClassName::OnBnClickedOk)
END_MESSAGE_MAP()


// CDialogForEnterClassName 消息处理程序
void CDialogForEnterClassName::OnBnClickedOk()
{
	GetDlgItem(IDC_enterNewClassName)->GetWindowText(newClassName);
	OnOK();
}

BOOL CDialogForEnterClassName::OnInitDialog()
{
	CDialog::OnInitDialog();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

CString CDialogForEnterClassName::GetNewClassName()
{
	return newClassName;
}