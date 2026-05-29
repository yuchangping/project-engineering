#include "MainFrm.h"
#include "MFC_For_CUDAView.h"
#pragma once


// CDialogForModifyLightPosition 对话框

class CDialogForModifyLightPosition : public CDialog
{
	DECLARE_DYNAMIC(CDialogForModifyLightPosition)

public:
	CDialogForModifyLightPosition(float3 pos, CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CDialogForModifyLightPosition();

// 对话框数据
	enum { IDD = IDD_DialogForModifyLightPosition };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()

protected:
	float3 enterPos;
public:
	float3 GetPos();
public:
	afx_msg void OnBnClickedOk();
protected:
	virtual void PreInitDialog();
};
