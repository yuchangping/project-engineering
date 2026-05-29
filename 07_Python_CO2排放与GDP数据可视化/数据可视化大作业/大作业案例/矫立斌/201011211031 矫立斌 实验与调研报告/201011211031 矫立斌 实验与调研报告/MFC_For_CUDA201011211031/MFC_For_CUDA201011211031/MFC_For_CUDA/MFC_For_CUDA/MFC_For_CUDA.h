// MFC_For_CUDA.h : main header file for the MFC_For_CUDA application
//
#pragma once

#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"       // main symbols


// CMFC_For_CUDAApp:
// See MFC_For_CUDA.cpp for the implementation of this class
//

class CMFC_For_CUDAApp : public CWinApp
{
public:
	CMFC_For_CUDAApp();


// Overrides
public:
	virtual BOOL InitInstance();

// Implementation
	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()
};

extern CMFC_For_CUDAApp theApp;