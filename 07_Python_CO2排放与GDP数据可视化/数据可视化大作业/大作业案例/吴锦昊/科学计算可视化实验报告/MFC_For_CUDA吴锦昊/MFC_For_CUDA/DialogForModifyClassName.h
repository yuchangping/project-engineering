#include "MainFrm.h"
#include "MFC_For_CUDAView.h"

#pragma once


// CDialogForModifyClassName 对话框

class CDialogForModifyClassName : public CDialog
{
	DECLARE_DYNAMIC(CDialogForModifyClassName)

public:
	CDialogForModifyClassName(CString initString,CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CDialogForModifyClassName();

// 对话框数据
	enum { IDD = IDD_DialogForModifyClassName };
public:
	CString GetModifyClassName();
	
protected:
	CString modifyClassName;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();
};
