// MFC_For_CUDAView.cpp : implementation of the CMFC_For_CUDAView class


#include "stdafx.h"
#include "MFC_For_CUDA.h"
#include "MFC_For_CUDADoc.h"
#include "MFC_For_CUDAView.h"
#include "MainFrm.h"
#include "ControlView.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CMFC_For_CUDAView 初始化部分

IMPLEMENT_DYNCREATE(CMFC_For_CUDAView, CView)

BEGIN_MESSAGE_MAP(CMFC_For_CUDAView, CView)
	
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_ERASEBKGND()
	ON_WM_DESTROY()

	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MBUTTONDOWN()
	ON_WM_MBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSEWHEEL()
END_MESSAGE_MAP()

// CMFC_For_CUDAView 构造函数
//1
CMFC_For_CUDAView::CMFC_For_CUDAView()
{
	//cuda绘制缓冲区的大小以及标号
	width = 800;
	height = 800;
	cuda_pbo_resource = 0;//cuda
	pbo = 0;//opengl

	//用于计算帧率fps
	timer = 0;				// 计算cuda运行并行核心函数所用的时间
}


//CMFC_For_CUDAView 析构函数
CMFC_For_CUDAView::~CMFC_For_CUDAView()
{
}

//6
void CMFC_For_CUDAView::DoDataExchange(CDataExchange* pDX)
{
	CView::DoDataExchange(pDX);
}

//2
BOOL CMFC_For_CUDAView::PreCreateWindow(CREATESTRUCT& cs)
{
	//  the CREATESTRUCT cs
	//cs.style |= WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
	return CView::PreCreateWindow(cs);
}


//5
void CMFC_For_CUDAView::OnInitialUpdate()
{
	CView::OnInitialUpdate();

	GetParentFrame()->RecalcLayout();
	//ResizeParentToFit();

	cudaGLSetGLDevice(cutGetMaxGflopsDeviceId());
	
	
}


// CMFC_For_CUDAView 诊断
#ifdef _DEBUG

void CMFC_For_CUDAView::AssertValid() const
{
	CView::AssertValid();
}

void CMFC_For_CUDAView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CMFC_For_CUDADoc* CMFC_For_CUDAView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CMFC_For_CUDADoc)));
	return (CMFC_For_CUDADoc*)m_pDocument;
}
#endif //_DEBUG


// CMFC_For_CUDAView 
BOOL CMFC_For_CUDAView::InitializeOpenGL()
{
	//Get a DC for the Client Area
	m_pDC = new CClientDC(this);
	//Failure to Get DC
	if(m_pDC == NULL)
	{
		MessageBox("Error Obtaining DC");
		return FALSE;
	}
	//Failure to set the pixel format
	if(!SetupPixelFormat())
	{
		return FALSE;
	}
	//Create Rendering Context
	m_hRC = ::wglCreateContext (m_pDC->GetSafeHdc());
	//Failure to Create Rendering Context
	if(m_hRC == 0)
	{
		MessageBox("Error Creating RC");
		return FALSE;
	}
	//Make the RC Current
	if(::wglMakeCurrent (m_pDC->GetSafeHdc(), m_hRC)==FALSE)
	{
		MessageBox("Error making RC Current");
		return FALSE;
	}
	//Specify Black as the clear color
	::glClearColor(0.0f,0.0f,0.0f,1.0f);
	//Specify the back of the buffer as clear depth
	::glClearDepth(1.0f);
	//Enable Depth Testing

	::glEnable(GL_DEPTH_TEST);
	return TRUE;
}

//3
int CMFC_For_CUDAView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;
	InitializeOpenGL();

	//pbo重要
	glewInit();

	cutilCheckError( cutCreateTimer(&timer));

	return 0;
}


//Setup Pixel Format

/*

现在我们可以看一看Describe-PixelFormat提供有哪几种像素格式，并对代码进行一些解释： 

PIXELFORMATDESCRIPTOR包括了定义像素格式的全部信息。 

DWFlags定义了与像素格式兼容的设备和接口。 

通常的OpenGL发行版本并不包括所有的标志(flag)。wFlags能接收以下标志： 

PFD_DRAW_TO_WINDOW 使之能在窗口或者其他设备窗口画图； 

PFD_DRAW_TO_BITMAP 使之能在内存中的位图画图； 

PFD_SUPPORT_GDI 使之能调用GDI函数（注：如果指定了PFD_DOUBLEBUFFER，这个选项将无效）； 

PFD_SUPPORT_OpenGL 使之能调用OpenGL函数； 

PFD_GENERIC_FORMAT 假如这种象素格式由Windows GDI函数库或由第三方硬件设备驱动程序支持，则需指定这一项； 

PFD_NEED_PALETTE 告诉缓冲区是否需要调色板，本程序假设颜色是使用24或 32位色，并且不会覆盖调色板； 

PFD_NEED_SYSTEM_PALETTE 这个标志指明缓冲区是否把系统调色板当作它自身调色板的一部分； 

PFD_DOUBLEBUFFER 指明使用了双缓冲区（注：GDI不能在使用了双缓冲区的窗口中画图）； 

PFD_STEREO 指明左、右缓冲区是否按立体图像来组织。 

PixelType定义显示颜色的方法。PFD_TYPE_RGBA意味着每一位(bit)组代表着红、绿、蓝各分量的值。PFD_TYPE_COLORINDEX 意味着每一位组代表着在彩色查找表中的索引值。本例都是采用了PFD_TYPE_RGBA方式。 

● cColorBits定义了指定一个颜色的位数。对RGBA来说，位数是在颜色中红、绿、蓝各分量所占的位数。对颜色的索引值来说，指的是表中的颜色数。 

● cRedBits、cGreenBits、cBlue-Bits、cAlphaBits用来表明各相应分量所使用的位数。 
● cRedShift、cGreenShift、cBlue-Shift、cAlphaShift用来表明各分量从颜色开始的偏移量所占的位数。 

一旦初始化完我们的结构，我们就想知道与要求最相近的系统象素格式。我们可以这样做： 

m_hGLPixelIndex = ChoosePixelFormat(hDC, &pixelDesc); 

ChoosePixelFormat接受两个参数：一个是hDc，另一个是一个指向PIXELFORMATDESCRIPTOR结构的指针& pixelDesc；该函数返回此像素格式的索引值。如果返回0则表示失败。假如函数失败，我们只是把索引值设为1并用 DescribePixelFormat得到像素格式描述。假如你申请一个没得到支持的像素格式，则Choose-PixelFormat将会返回与你要 求的像素格式最接近的一个值。一旦我们得到一个像素格式的索引值和相应的描述，我们就可以调用SetPixelFormat设置像素格式，并且只需设置一 次。 


*/
BOOL CMFC_For_CUDAView::SetupPixelFormat()
{
	static PIXELFORMATDESCRIPTOR pfd = 
	{
		sizeof(PIXELFORMATDESCRIPTOR),  // size of this pfd
		2.0,                              // version number
		PFD_DRAW_TO_WINDOW |            // support window
		PFD_SUPPORT_OPENGL |            // support OpenGL
		PFD_DOUBLEBUFFER,                // double buffered
		PFD_TYPE_RGBA,                  // RGBA type
		32,                             // 32-bit color depth
		0, 0, 0, 0, 0, 0,               // color bits ignored
		0,                              // no alpha buffer
		0,                              // shift bit ignored
		0,                              // no accumulation buffer
		0, 0, 0, 0,                     // accum bits ignored
		32,                             // 32-bit z-buffer
		0,                              // no stencil buffer
		0,                              // no auxiliary buffer
		PFD_MAIN_PLANE,                 // main layer
		0,                              // reserved
		0, 0, 0                         // layer masks ignored
	};
	int m_nPixelFormat = ::ChoosePixelFormat(m_pDC->GetSafeHdc(), &pfd);
	if ( m_nPixelFormat == 0 )
	{
		return FALSE;
	}
	if ( ::SetPixelFormat(m_pDC->GetSafeHdc(), m_nPixelFormat, &pfd) == FALSE)
	{
		return FALSE;
	}
	return TRUE;
}

//4、7
void CMFC_For_CUDAView::OnSize(UINT nType, int cx, int cy)
{
	
	CView::OnSize(nType, cx, cy);
	
	width = cx;
	height = cy;

	h_MagicLantern  = make_uint3(width/2, height/2, 80);

	glViewport(0,0,cx,cy);

	// switch back to the modelview matrix and clear it
	::glMatrixMode(GL_MODELVIEW);
	::glLoadIdentity();
	// compute the aspect ratio
	// this will keep all dimension scales equal
	// select the projection matrix and clear it
	::glMatrixMode(GL_PROJECTION);
	::glLoadIdentity();

	//视锥体glOrtho(left, right, bottom, top, near, far)
	//left表示视景体左面的坐标，right表示右面的坐标，bottom表示下面的，top表示上面的
	//是由点(0,0,0)与(1,1,1)的围成的长方体
	glOrtho(0.0, 1.0, 0.0, 1.0, 0.0, 1.0);
}

//8
BOOL CMFC_For_CUDAView::OnEraseBkgnd(CDC* pDC)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	return CView::OnEraseBkgnd(pDC);

	//return TRUE;
}


void CMFC_For_CUDAView::InitPixelBuffer()
{
	if (pbo) {
		// unregister this buffer object from CUDA C
		cutilSafeCall(cudaGraphicsUnregisterResource(cuda_pbo_resource));

		// delete old buffer
		glDeleteBuffersARB(1, &pbo);
	}

	// create pixel buffer object for display
	glGenBuffersARB(1, &pbo);
	glBindBufferARB(GL_PIXEL_UNPACK_BUFFER_ARB, pbo);

	//缓存
	glBufferDataARB(GL_PIXEL_UNPACK_BUFFER_ARB, width*height*sizeof(GLubyte)*4, NULL, GL_STREAM_DRAW_ARB);
	glBindBufferARB(GL_PIXEL_UNPACK_BUFFER_ARB, 0);

	// register this buffer object with CUDA
	cutilSafeCall(cudaGraphicsGLRegisterBuffer(&cuda_pbo_resource, pbo, cudaGraphicsMapFlagsWriteDiscard));	
}


void CMFC_For_CUDAView::RenderScene()
{
	//::glClearColor(1.0f,0.0f,0.0f,1.0f);
	
	// map PBO to get CUDA device pointer
	cutilSafeCall(cudaGraphicsMapResources(1, &cuda_pbo_resource, 0));

	uint *d_output;
	size_t num_bytes; 

	cudaGraphicsResourceGetMappedPointer((void **)&d_output, &num_bytes, cuda_pbo_resource);
	/*
	cudaError_t cudaMemset ( void *  devPtr, int  value, size_t  count) 			
	Fills the first count bytes of the memory area pointed to by devPtr with the constant 
	byte value value
	*/
	cutilSafeCall(cudaMemset(d_output, 0, width*height*sizeof(uint)));
	
	cudaThreadSynchronize();

	//cuda kernel 出错：too many resources requested for launch.
	//问题原因：多由于block中的寄存器不够用，说明一个block的线程过多
	//即blockSize.x = 13, blockSize.y = 13;gridSize.x; gridSize.y
	dim3 blockSize(16,16);
	dim3 gridSize = dim3(iDivUp(width, blockSize.x), iDivUp(height, blockSize.y));

	SetTransfer();

	cutilCheckError(cutStartTimer(timer)); 
	// call CUDA kernel, writing results to PBO
	if(Display2DOr3D)
		render3D_kernel(gridSize, blockSize, d_output,width, height,
					h_BackgroundColor,
					h_preIntegrate,
					h_brightness, h_density, h_transferOffset, h_transferScale);
	else
	{
		//if(h_mida)
		/*	render_mida_kernel(gridSize, blockSize, d_output, width, height,
			h_BackgroundColor,
			h_preIntegrate,
			h_brightness, h_density, h_transferOffset, h_transferScale)*/;
		//else
			render_kernel(gridSize, blockSize, d_output,width, height,
			h_BackgroundColor,
			h_preIntegrate,
			h_graAccuMode,
			h_brightness, h_density, h_transferOffset, h_transferScale,
			h_SwitchOfLight, h_LightPosition, h_Coefficient_Phong, 
			h_SwitchOfToneShading, h_VirtualLightOfNPR, h_Params_ToneShading, h_Wcolor_ToneShading, h_Ccolor_ToneShading,
			h_SwitchOfSilhouetteEnhance, h_Params_SilhouetteEnhance,
			h_SwitchOfBoundaryEnhance, h_Params_BoundaryEnhance,
			h_SwitchOfInteraction, h_ClipCore, h_ClipNormal, h_SuperquadricParams,
			h_MagicLantern,
			h_stateOfInteraction, testParams, h_mida);
	}

	cudaThreadSynchronize();
	cutilCheckError(cutStopTimer(timer));
	//MessageBox("");
	cutilCheckMsg("Error: render_kernel() execution FAILED");
	cutilSafeCall(cudaThreadSynchronize());

	//Unmap the CUDA stream
	cutilSafeCall(cudaGraphicsUnmapResources(1, &cuda_pbo_resource, 0));
	
	// draw image from PBO
	glDisable(GL_DEPTH_TEST);
	glRasterPos2i(0, 0);
	glBindBufferARB(GL_PIXEL_UNPACK_BUFFER_ARB, pbo);

	glDrawPixels(width, height, GL_RGBA, GL_UNSIGNED_BYTE, 0);

	glBindBufferARB(GL_PIXEL_UNPACK_BUFFER_ARB, 0);

	// Now Swap the buffers
	::SwapBuffers( m_pDC->GetSafeHdc() );
}


void CMFC_For_CUDAView::DisplayFPS()
{
	//计算帧率
	float fps = 1.f / (cutGetAverageTimerValue(timer) / 1000.f);  

	//在状态栏显示帧率
	CStatusBar *pStatusBar = (CStatusBar *)AfxGetMainWnd()->GetDescendantWindow(AFX_IDW_STATUS_BAR) ;
	CString str ;
	str.Format(_T("Volume Render: %f fps"), fps) ;
	int nIndex=pStatusBar->CommandToIndex(ID_SEPARATOR);  
	pStatusBar->SetPaneText(nIndex,str);  

	//重置
	cutilCheckError(cutResetTimer(timer));
}

//变换:包括视点变换和交互模型变换理解
float3 CMFC_For_CUDAView::ModelCoordinateToViewWindow(float3 point, float3 viewTranslation, GLfloat M[16])
{
	//point从坐标系(0,0,0)(1,1,1)转换到世界坐标系(-1,-1,-1)(1,1,1)
	float4 p =make_float4((point.x-0.5f)*2,(point.y-0.5f)*2,(point.z-0.5f)*2,1.0f);	//(齐次坐标)进行平移旋转:左×是先旋转后平移

	float3 temp;
	temp.x = p.x*M[0]+p.y*M[4]+p.z*M[8] +viewTranslation.x;
	temp.y = p.x*M[1]+p.y*M[5]+p.z*M[9] + viewTranslation.y;
	temp.z = p.x*M[2]+p.y*M[6]+p.z*M[10] + viewTranslation.z +4.0f;

	//temp 是旋转平移后的点的坐标
	//投影到投影平面:Z=2 :4-2从.cu中分析得,视点到该平面的距离为2
	float3 result;
	result.x = (2.0*temp.x /(4.0f - temp.z)+1.0f)/2.0f;
	result.y = temp.y /(4.0f - temp.z)+0.5f;
	result.z = 0.0f;
	
	return result;
}

float3 CMFC_For_CUDAView::LMulMatrix(float M[16], float3 point)
{
    float3 result;
	float temp = M[3]*point.x+M[7]*point.y+M[11]*point.z+M[15]*1.0f;
    result.x = (M[0]*point.x+M[4]*point.y+M[8]*point.z+M[12]*1.0f)/temp;
    result.y = (M[1]*point.x+M[5]*point.y+M[9]*point.z+M[13]*1.0f)/temp;
    result.z = (M[2]*point.x+M[6]*point.y+M[10]*point.z+M[14]*1.0f)/temp;
    return result;
}
float3 CMFC_For_CUDAView::LMulMatrixNoTranslate(float M[16], float3 point)
{
	float3 result;
    result.x = M[0]*point.x+M[4]*point.y+M[8]*point.z;
    result.y = M[1]*point.x+M[5]*point.y+M[9]*point.z;
    result.z = M[2]*point.x+M[6]*point.y+M[10]*point.z;
    return result;
}

//9该函数运行完一遍就黑，说明其中一句话运行完 过一会儿就变黑
void CMFC_For_CUDAView::OnDraw(CDC* /*pDC*/)
{
	// TODO: 在此添加专用代码和/或调用基类
	CMFC_For_CUDADoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	if (stateChanged && isReadyForRendering){

		InitPixelBuffer();
			
		// Clear out the color & depth buffers
		::glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

		glMatrixMode(GL_MODELVIEW);

		GLfloat modelRatate[16];
		glPushMatrix();
		glLoadIdentity();
		glRotatef(viewRotation.y, 0.0, 1.0, 0.0);
		glRotatef(viewRotation.x, 1.0, 0.0, 0.0);
		glGetFloatv(GL_MODELVIEW_MATRIX, modelRatate);
		glPopMatrix();

		//视点仿射变换：模拟模型运动
		GLfloat modelView[16];
		glPushMatrix();
		glLoadIdentity();

		glRotatef(-viewRotation.x, 1.0, 0.0, 0.0);
		glRotatef(-viewRotation.y, 0.0, 1.0, 0.0);
		glTranslatef(-viewTranslation.x, -viewTranslation.y, -viewTranslation.z);
		glGetFloatv(GL_MODELVIEW_MATRIX, modelView);
		glPopMatrix();

		if(Display2DOr3D)
		{
			//红蓝3D:左右眼的仿射变换矩阵
 			GLfloat mModelViewL[16];
 			GLfloat mModelViewR[16];
			
			glPushMatrix();
			glLoadIdentity();
			glRotatef(-viewRotation.x, 1.0, 0.0, 0.0);
			glRotatef(-viewRotation.y, 0.0, 1.0, 0.0);
			glTranslatef(-viewTranslation.x+disOfLR, -viewTranslation.y, -viewTranslation.z);
			glGetFloatv(GL_MODELVIEW_MATRIX, mModelViewL);
			glPopMatrix();
		 
 			glPushMatrix();
 			glLoadIdentity();
 			glRotatef(-viewRotation.x, 1.0, 0.0, 0.0);
 			glRotatef(-viewRotation.y, 0.0, 1.0, 0.0);
 			glTranslatef(-viewTranslation.x-disOfLR, -viewTranslation.y, -viewTranslation.z);
 			glGetFloatv(GL_MODELVIEW_MATRIX, mModelViewR);
 			glPopMatrix();

			//ViewMatrixL
			invViewMatrixL[0] = mModelViewL[0]; invViewMatrixL[1] = mModelViewL[4]; invViewMatrixL[2] = mModelViewL[8]; invViewMatrixL[3] = mModelViewL[12];
			invViewMatrixL[4] = mModelViewL[1]; invViewMatrixL[5] = mModelViewL[5]; invViewMatrixL[6] = mModelViewL[9]; invViewMatrixL[7] = mModelViewL[13];
			invViewMatrixL[8] = mModelViewL[2]; invViewMatrixL[9] = mModelViewL[6]; invViewMatrixL[10] = mModelViewL[10]; invViewMatrixL[11] = mModelViewL[14];
			//ViewMatrixR
			invViewMatrixR[0] = mModelViewR[0]; invViewMatrixR[1] = mModelViewR[4]; invViewMatrixR[2] = mModelViewR[8]; invViewMatrixR[3] = mModelViewR[12];
			invViewMatrixR[4] = mModelViewR[1]; invViewMatrixR[5] = mModelViewR[5]; invViewMatrixR[6] = mModelViewR[9]; invViewMatrixR[7] = mModelViewR[13];
			invViewMatrixR[8] = mModelViewR[2]; invViewMatrixR[9] = mModelViewR[6]; invViewMatrixR[10] = mModelViewR[10]; invViewMatrixR[11] = mModelViewR[14];

			copyInvViewMatrix3D(invViewMatrixL, invViewMatrixR, sizeof(float4)*3);
		}
		else
		{
			invViewMatrix[0] = modelView[0]; invViewMatrix[1] = modelView[4]; invViewMatrix[2] = modelView[8]; invViewMatrix[3] = modelView[12];
			invViewMatrix[4] = modelView[1]; invViewMatrix[5] = modelView[5]; invViewMatrix[6] = modelView[9]; invViewMatrix[7] = modelView[13];
			invViewMatrix[8] = modelView[2]; invViewMatrix[9] = modelView[6]; invViewMatrix[10] = modelView[10]; invViewMatrix[11] = modelView[14];

			copyInvViewMatrix(invViewMatrix, sizeof(float4)*3);
		}

		float3 projectionX=make_float3(modelView[0],modelView[1],modelView[2]);
		float3 projectionY=make_float3(modelView[4],modelView[5],modelView[6]);
		float3 projectionZ=make_float3(modelView[8],modelView[9],modelView[10]);

		//if(PhantomOrMouseKey)
		//{
		//	float3 storeClipNormal=h_ClipNormal;
		//	float3 storeClipCore=h_ClipCore;
		//	h_ClipCore +=projectionX*(gServoDeviceData.affineMatrix[12])/100.0f+projectionY*(gServoDeviceData.affineMatrix[13]+66.0f)/88.0f;//+projectionZ*toolTranslation.z;

		//	GLfloat DeviceMove[16];
		//	glPushMatrix();
		//	glLoadIdentity();
		//	glTranslatef(-h_ClipCore.x, -h_ClipCore.y, -h_ClipCore.z);
		//	glMultMatrixf(gServoDeviceData.affineMatrix);
		//	glTranslatef(h_ClipCore.x, h_ClipCore.y, h_ClipCore.z);
		//	glGetFloatv(GL_MODELVIEW_MATRIX, DeviceMove);
		//	glPopMatrix();

		//	h_ClipNormal = LMulMatrixNoTranslate(gServoDeviceData.affineMatrix, h_ClipNormal);
		//	
		//	RenderScene();
		//	//Tell OpenGL to flush its pipeline
		//	::glFinish();

		//	//用于显示控制坐标
		//	glPushMatrix();
		//	glLoadIdentity();

		//	if(ShowInteractTool)
		//	{
		//		//法线
		//		//当切面为平面时用于显示
		//		float3 r1 = ModelCoordinateToViewWindow(h_ClipCore, viewTranslation, modelRatate);//平面的中心也是法线的初始点
		//		float3 n = ModelCoordinateToViewWindow(h_ClipCore + 0.2f*normalize(h_ClipNormal), viewTranslation, modelRatate);//法线矢量
		//		//法线
		//		glBegin(GL_LINES);
		//		glColor3f(1.0,1.0,1.0);	
		//		glVertex3f(r1.x,r1.y,r1.z);
		//		glVertex3f(n.x,n.y,n.z);
		//		glEnd();
		//	}

		//	glPopMatrix();

		//	h_ClipCore = storeClipCore;
		//	h_ClipNormal = storeClipNormal;
		//}
		//else
		//{
			
		if(h_stateOfInteraction%10==1)//当切平面时交互工具的平移 x y
			h_ClipCore +=projectionX*toolTranslation.x+projectionY*toolTranslation.y;
		
		if(h_stateOfInteraction%10==2)//当超二次曲面 时交互工具的平移 x y    其中z用于内外移动
			h_ClipCore +=projectionX*toolTranslation.x+projectionY*toolTranslation.y+projectionZ*toolTranslation.z;

			toolTranslation=make_float3(0.0f, 0.0f, 0.0f);//或者在+=之前重新初始原始h_ClipCore = make_float3(0.5f, 0.5f, 0.5f)

			//旋转
			GLfloat ToolMove[16];
			glPushMatrix();
			glLoadIdentity();
			glTranslatef(-h_ClipCore.x, -h_ClipCore.y, -h_ClipCore.z);
			glRotatef(toolRotation.x, projectionX.x, projectionX.y, projectionX.z);
			glRotatef(toolRotation.y, projectionY.x, projectionY.y, projectionY.z);
			glTranslatef(h_ClipCore.x, h_ClipCore.y, h_ClipCore.z);
			glGetFloatv(GL_MODELVIEW_MATRIX, ToolMove);
			glPopMatrix();
			h_ClipNormal = LMulMatrix(ToolMove, h_ClipNormal);
			toolRotation = make_float3(0.0f, 0.0f, 0.0f);

			RenderScene();
			//Tell OpenGL to flush its pipeline
			::glFinish();

			//用于显示控制坐标
			//glPushMatrix();
			//glLoadIdentity();

			//if(ShowInteractTool)
			//{
			//	//法线
			//	//当切面为平面时用于显示
			//	float3 r1 = ModelCoordinateToViewWindow(h_ClipCore, viewTranslation, modelRatate);//平面的中心也是法线的初始点
			//	float3 n = ModelCoordinateToViewWindow(h_ClipCore + 0.2f*normalize(h_ClipNormal), viewTranslation, modelRatate);//法线矢量
			//	//法线
			//	glBegin(GL_LINES);
			//	glColor3f(1.0,1.0,1.0);	
			//	glVertex3f(r1.x,r1.y,r1.z);
			//	glVertex3f(n.x,n.y,n.z);
			//	glEnd();
			//}

			//glPopMatrix();

		//}

		//用于显示控制坐标
		glPushMatrix();
		glLoadIdentity();

		/*if(ShowCoordinate)
		{*/
			//绘制世界坐标系
			float3 coordinates_O=ModelCoordinateToViewWindow(make_float3(0.0,0.0,0.0), viewTranslation, modelRatate);
			float3 coordinates_X=ModelCoordinateToViewWindow(make_float3(1.0,0.0,0.0), viewTranslation, modelRatate);
			float3 coordinates_Y=ModelCoordinateToViewWindow(make_float3(0.0,1.0,0.0), viewTranslation, modelRatate);
			float3 coordinates_Z=ModelCoordinateToViewWindow(make_float3(0.0,0.0,1.0), viewTranslation, modelRatate);
			
			glBegin(GL_LINES);

			glColor3f(1.0,0.0,0.0);	
			glVertex3f(0.0,0.0,0.0);
			glVertex3f(1.0,1.0,0.0);

			//glColor3f(1.0,0.0,0.0);	
			//glVertex3f(coordinates_O.x,coordinates_O.y,coordinates_O.z);
			//glVertex3f(coordinates_X.x,coordinates_X.y,coordinates_X.z);
			//glColor3f(0.0,1.0,0.0);	
			//glVertex3f(coordinates_O.x,coordinates_O.y,coordinates_O.z);
			//glVertex3f(coordinates_Y.x,coordinates_Y.y,coordinates_Y.z);
			//glColor3f(0.0,0.0,1.0);	
			//glVertex3f(coordinates_O.x,coordinates_O.y,coordinates_O.z);
			//glVertex3f(coordinates_Z.x,coordinates_Z.y,coordinates_Z.z);
			glEnd();
		//}

		glPopMatrix();

		
		
		DisplayFPS();

		stateChanged=false;
	}
}

//以下三句话在程序退出时会产生指针异常，说明顺序或者是调用的地方有问题

	//cudaThreadExit();
	//cutilSafeCall(cudaGraphicsUnregisterResource(cuda_pbo_resource));
	//glDeleteBuffersARB(1, &pbo);


void CMFC_For_CUDAView::OnDestroy()
{
	CView::OnDestroy();

	//Make the RC non-current
	if(::wglMakeCurrent (0,0) == FALSE)
	{
		MessageBox("Could not make RC non-current");
	}

	//Delete the rendering context
	if(::wglDeleteContext (m_hRC)==FALSE)
	{
		MessageBox("Could not delete RC");
	}
	//Delete the DC
	if(m_pDC)
	{
		delete m_pDC;
	}
	//Set it to NULL
	m_pDC = NULL;

	if (h_transferMemory!=NULL)
		free(h_transferMemory);

	if (h_filterTransferMemory!=NULL)
		free(h_filterTransferMemory);

	//glDeleteLists(coordinate,0); 内存溢出
	cutilCheckError(cutDeleteTimer(timer));
}


void CMFC_For_CUDAView::OnRendering()
{	
	stateChanged=true;
	Invalidate(FALSE);
	isReadyForRendering=true;
}



//确定一下 是否正确
void CMFC_For_CUDAView::SetTransfer(){

	float thresholdMax=THRESHOLDMAX*1.0f;

	//为传递函数清空 处理
	memset(h_transferMemory,0,sizeof(float4)*(THRESHOLDMAX+1));

	struct ClassesOfTransfer * p;
	p=ListHead;
	if (ListHead!=NULL)
	{
		if(colorAccuMode)//关联
		{
			do
			{
				if(0.0f!=p->alpha)
				{
					for (int i=p->controlPointB0;i<p->controlPointB1;i++)
					{
						//ratio 0->1
						float ratio=(1.0f*(i-p->controlPointB0))/(1.0f*(p->controlPointB1-p->controlPointB0));//x
						float CoefficientOfColor=(3.0f-2*ratio)*pow(ratio,2);//y比例：三次函数

						h_transferMemory[i].w += p->alpha * CoefficientOfColor;
						h_transferMemory[i].x += (float)p->r * h_transferMemory[i].w / 255.0;
						h_transferMemory[i].y += (float)p->g * h_transferMemory[i].w / 255.0;
						h_transferMemory[i].z += (float)p->b * h_transferMemory[i].w / 255.0;
					}
					for (int i=p->controlPointB1;i<=p->controlPointB2;i++)
					{
						h_transferMemory[i].w = p->alpha;
						h_transferMemory[i].x += (float)p->r * h_transferMemory[i].w / 255.0;
						h_transferMemory[i].y += (float)p->g * h_transferMemory[i].w / 255.0;
						h_transferMemory[i].z += (float)p->b * h_transferMemory[i].w / 255.0;
					}
					for (int i=p->controlPointB2+1;i<p->controlPointB3;i++)
					{
						float ratio = (1.0f*(p->controlPointB3-i))/(1.0f*(p->controlPointB3-p->controlPointB2));
						float CoefficientOfColor = (3.0f-2*ratio)*pow(ratio,2);

						h_transferMemory[i].w += (float)p->alpha * CoefficientOfColor;
						h_transferMemory[i].x += (float)p->r * h_transferMemory[i].w / 255.0;
						h_transferMemory[i].y += (float)p->g * h_transferMemory[i].w / 255.0;
						h_transferMemory[i].z += (float)p->b * h_transferMemory[i].w / 255.0;
					}
				}
				p=p->next;

			} while (p!=NULL);	
		}
		else //非关联
		{
			do
			{
				if(0.0f!=p->alpha)
				{
					for (int i=p->controlPointB0;i<p->controlPointB1;i++)
					{
						float ratio=(1.0f*(i-p->controlPointB0))/(1.0f*(p->controlPointB1-p->controlPointB0));//x
						float CoefficientOfColor=(3.0f-2*ratio)*pow(ratio,2);//y比例：三次函数

						h_transferMemory[i].w = 1.0f;
						h_transferMemory[i].x += (float)p->r * p->alpha * CoefficientOfColor / 255.0;
						h_transferMemory[i].y += (float)p->g * p->alpha * CoefficientOfColor / 255.0;
						h_transferMemory[i].z += (float)p->b * p->alpha * CoefficientOfColor / 255.0;
					}
					for (int i=p->controlPointB1;i<=p->controlPointB2;i++)
					{
						h_transferMemory[i].w = 1.0f;
						h_transferMemory[i].x += (float)p->r * p->alpha / 255.0;
						h_transferMemory[i].y += (float)p->g * p->alpha / 255.0;
						h_transferMemory[i].z += (float)p->b * p->alpha / 255.0;
					}
					for (int i=p->controlPointB2+1;i<p->controlPointB3;i++)
					{
						float ratio = (1.0f*(p->controlPointB3-i))/(1.0f*(p->controlPointB3-p->controlPointB2));
						float CoefficientOfColor = (3.0f-2*ratio)*pow(ratio,2);

						h_transferMemory[i].w = 1.0f;
						h_transferMemory[i].x += (float)p->r * p->alpha * CoefficientOfColor / 255.0;
						h_transferMemory[i].y += (float)p->g * p->alpha * CoefficientOfColor / 255.0;
						h_transferMemory[i].z += (float)p->b * p->alpha * CoefficientOfColor / 255.0;
					}
				}
				p=p->next;

			} while (p!=NULL);
		}	
	}

	updateTransFunc(h_transferMemory, THRESHOLDMAX+1);
}


void CMFC_For_CUDAView::UpdateRendering()
{
	stateChanged=true;
	Invalidate(FALSE);
}
//****************************start:控制交互工具的平移旋转********************
void CMFC_For_CUDAView::OnLButtonDown(UINT nFlags, CPoint point)
{
	mousePoint = point;
	SetCapture();

	CView::OnLButtonDown(nFlags, point);
}

void CMFC_For_CUDAView::OnLButtonUp(UINT nFlags, CPoint point)
{
	mousePoint = CPoint(0,0);
	ReleaseCapture();

	CView::OnLButtonUp(nFlags, point);
}

void CMFC_For_CUDAView::OnMButtonDown(UINT nFlags, CPoint point)
{
	mousePoint = point;
	SetCapture();

	CView::OnMButtonDown(nFlags, point);
}

void CMFC_For_CUDAView::OnMButtonUp(UINT nFlags, CPoint point)
{
	mousePoint = CPoint(0,0);
	ReleaseCapture();

	CView::OnMButtonUp(nFlags, point);
}

void CMFC_For_CUDAView::OnMouseMove(UINT nFlags, CPoint point)
{
	CPoint dp;
	dp = point - mousePoint;

	if(!h_ViewMouseForTransformModel)
	{
		if (GetCapture()==this)
		{
			int state = h_stateOfInteraction%10;
			//切平面 超二次曲面
			if(MK_MBUTTON==nFlags)
			{
				//上下绕x轴 左右绕y轴
				if(1==state)
				{
					//第一种 平面交互
					toolRotation.x += dp.y/12.0f;
					toolRotation.y += dp.x/12.0f;
				}
				if(2==state)
				{
					//第二种 超二次曲面交互
					toolTranslation.z += dp.y/500.0f;
				}
			}
			if(MK_LBUTTON==nFlags)
			{
				if(1==state || 2==state)
				{
					////切平面 超二次曲面
					//左右平移x方向、上下平移y方向
					toolTranslation.x += dp.x/500.0f;
					toolTranslation.y -= dp.y/500.0f;
				}
				if(3==state)
				{
					//滤镜
					h_MagicLantern.x += dp.x;
					h_MagicLantern.y -= dp.y;
				}
			}
			
			mousePoint = point;
			UpdateRendering();
		}
	}
	else
	{
		if (GetCapture()==this)
		{
			if (MK_MBUTTON==nFlags)//ture :表明中间按下，对应响应平移
			{
				viewTranslation.x += dp.x / 100.0;
				viewTranslation.y -= dp.y / 100.0;
			}
			if(MK_LBUTTON==nFlags)
			{//:表明左间按下，对应响应旋转
				viewRotation.x += dp.y / 5.0;
				viewRotation.y += dp.x / 5.0;
			}
				
			mousePoint = point;
			UpdateRendering();
			
		}

	}


	CView::OnMouseMove(nFlags, point);
}
/////////////////////////////////////////////////////////////////////end:

BOOL CMFC_For_CUDAView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	if(h_ViewMouseForTransformModel)
	{
		viewTranslation.z += zDelta/ 2000.0;
		UpdateRendering();
	}
	else
	{
		if(3==h_stateOfInteraction%10)
		{
			//滤镜
			h_MagicLantern.z += zDelta/ 20.0;
			UpdateRendering();
		}
	}
	return CView::OnMouseWheel(nFlags, zDelta, pt);
}
