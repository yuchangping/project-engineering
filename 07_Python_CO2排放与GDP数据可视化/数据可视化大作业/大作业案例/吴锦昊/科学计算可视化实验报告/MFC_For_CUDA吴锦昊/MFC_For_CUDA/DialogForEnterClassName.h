#include "MainFrm.h"
#include "MFC_For_CUDAView.h"

#pragma once


// CDialogForEnterClassName 对话框

class CDialogForEnterClassName : public CDialog
{
	DECLARE_DYNAMIC(CDialogForEnterClassName)

public:
	CDialogForEnterClassName(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CDialogForEnterClassName();

// 对话框数据
	enum { IDD = IDD_DialogForEnterClassName };

protected:
	CString newClassName;
public:
	CString GetNewClassName();

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();
};
