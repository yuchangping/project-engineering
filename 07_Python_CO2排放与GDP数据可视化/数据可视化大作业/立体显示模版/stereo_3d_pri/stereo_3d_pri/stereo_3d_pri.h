
// stereo_3d_pri.h : main header file for the stereo_3d_pri application
//
#pragma once

#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"       // main symbols


// Cstereo_3d_priApp:
// See stereo_3d_pri.cpp for the implementation of this class
//

class Cstereo_3d_priApp : public CWinAppEx
{
public:
	Cstereo_3d_priApp();


// Overrides
public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

// Implementation
	BOOL  m_bHiColorIcons;

	virtual void PreLoadState();
	virtual void LoadCustomState();
	virtual void SaveCustomState();

	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()
};

extern Cstereo_3d_priApp theApp;
