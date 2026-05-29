// MainFrm.h : interface of the CMainFrame class
//
//#include "GlobalFuncApi.h"

#pragma once

class CMainFrame : public CFrameWnd
{
	
protected: // create from serialization only
	CMainFrame();
	DECLARE_DYNCREATE(CMainFrame)

// Attributes
public:
	CSplitterWnd splitter;
	CSplitterWnd splitterChild;
	BOOL isSplitter;

protected:
	CString Path;
	CString FileName;
	CString RawDataPath;
	CString DefaultTransferFuncPath;
	CString TransferFuncPath;
	CString ConfigcPath;

	float ratio;

	bool flagForfreeCudaBuffers;

// Operations

// Overrides
public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	

// Implementation
public:
	virtual ~CMainFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:  // control bar embedded members
	CStatusBar  m_wndStatusBar;
	CToolBar    m_wndToolBar;

// Generated message map functions
protected:
	void ReInit();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	DECLARE_MESSAGE_MAP()
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	
public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnFileOpen();

	afx_msg void OnDestroy();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnExitSizeMove();
};


