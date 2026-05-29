// MFC_For_CUDAView.h : interface of the CMFC_For_CUDAView class
//

#include "GlobalFuncApi.h"
#include "MFC_For_CUDADoc.h"

#pragma once


class CMFC_For_CUDAView : public CView
{
protected: // create from serialization only
	CMFC_For_CUDAView();
	DECLARE_DYNCREATE(CMFC_For_CUDAView)

	CPoint mousePoint;//控制鼠标位置是否变化

public:
	enum{ IDD = IDD_MFC_FOR_CUDA};

public:
	CMFC_For_CUDADoc* GetDocument() const;

	// Implementation
public:
	virtual ~CMFC_For_CUDAView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif


protected:
	GLuint coordinate;//保存的显示列表

	HGLRC m_hRC;    //Rendering Context
	CDC* m_pDC;        //Device Context

	GLuint pbo;     // OpenGL pixel buffer object
	struct cudaGraphicsResource *cuda_pbo_resource; 

	uint width;
	uint height;

	float invViewMatrix[12];

	//红蓝3D 左右眼
	float invViewMatrixL[12];
	float invViewMatrixR[12];
	
	uint timer;

protected:
	BOOL InitializeOpenGL();    //Initialize OpenGL
	BOOL SetupPixelFormat();    //Set up the Pixel Format
	void RenderScene();            //Render the Scene

	void InitPixelBuffer();
	void DisplayFPS();
	void SetTransfer();
	
	float3 ModelCoordinateToViewWindow(float3 point, float3 viewTranslation, GLfloat M[16]);
	float3 LMulMatrix(float M[16], float3 point);
	float3 LMulMatrixNoTranslate(float M[16], float3 point);
public:
	void OnRendering();
	void UpdateRendering();


// 重载Overrides
public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	DECLARE_MESSAGE_MAP()

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnInitialUpdate(); // called first time after construct
	virtual void OnDraw(CDC* /*pDC*/);
	
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnDestroy();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
};

#ifndef _DEBUG  // debug version in MFC_For_CUDAView.cpp
inline CMFC_For_CUDADoc* CMFC_For_CUDAView::GetDocument() const
   { return reinterpret_cast<CMFC_For_CUDADoc*>(m_pDocument); }
#endif


















