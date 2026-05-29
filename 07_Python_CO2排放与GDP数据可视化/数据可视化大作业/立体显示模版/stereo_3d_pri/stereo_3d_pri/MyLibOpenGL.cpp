#include "stdafx.h"
#include "MyLibOpenGL.h"
#include <algorithm>
using namespace std;
#include <stdarg.h>


CMyLibOpenGL::CMyLibOpenGL(void)
{
	m_hRC = NULL;
	m_pDC = NULL;
	//m_baseBitmap = 0;
	//m_baseOutline = 0;
}


CMyLibOpenGL::~CMyLibOpenGL(void)
{
}


BOOL CMyLibOpenGL::InitGLRender()
{
	/*BuildBitmapFontList();
	BuildOutlineFontList();*/

	glEnable(GL_TEXTURE_2D);
	CString filename("box.bmp");
	CString key("box");
	LoadTexture(filename, key);
	glBindTexture(GL_TEXTURE_2D, m_mTextures[key]);

	glShadeModel(GL_SMOOTH);					// 启用阴影平滑
	glClearColor(0.0f, 0.0f, 0.0f, 0.5f);			// 黑色背景
	glEnable(GL_TEXTURE_2D);				//开启纹理
	glShadeModel(GL_SMOOTH);				//阴影平滑
	glClearDepth(1.0f);					// 设置深度缓存
	glEnable(GL_DEPTH_TEST);					// 启用深度测试
	glDepthFunc(GL_LEQUAL);					// 所作深度测试的类型
	//glEnable(GL_LIGHTING);					// 使用光照
	//glEnable(GL_LIGHT0);					// 使用第0号灯
	glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);		// 告诉系统对透视进行修正
	
	//glPolygonMode(GL_BACK, GL_LINE);
	//glPolygonMode(GL_FRONT, GL_LINE);
	//glColor4f(1.0f,1.0f,1.0f,0.5f);
	//glBlendFunc(GL_SRC_ALPHA,GL_ONE);
	//glEnable(GL_BLEND);
	//SetFog();
	::glutInitDisplayMode(GLUT_DOUBLE | GLUT_ACCUM | GLUT_RGB | GLUT_DEPTH);


	return TRUE;
}

BOOL CMyLibOpenGL::CreateOpenGLRC( CDC* pDC)
{
	m_pDC = pDC;//初始化m_pDC


	if(m_pDC == NULL)
	{
		MessageBox(NULL,TEXT("Error Obtaining DC"),TEXT("错误"),MB_OK|MB_ICONEXCLAMATION);
		return FALSE;
	}
	if(!SetupPixelFormat())
		return FALSE;

	if(!(m_hRC = ::wglCreateContext(m_pDC->GetSafeHdc())))
	{
		MessageBox(NULL,TEXT("不能创建OpenGL渲染描述表"),TEXT("错误"),MB_OK|MB_ICONEXCLAMATION);
		return FALSE;	
	}

	if(!wglMakeCurrent(m_pDC->GetSafeHdc(),m_hRC))						// 尝试激活着色描述表
	{
		MessageBox(NULL,TEXT("不能激活当前的OpenGL渲然描述表"),TEXT("错误"),MB_OK|MB_ICONEXCLAMATION);
		return FALSE;							// 返回 FALSE
	}

	return TRUE;	
}

BOOL CMyLibOpenGL::SetupPixelFormat()
{
	GLuint		PixelFormat;
	static PIXELFORMATDESCRIPTOR pfd = 
    {
        sizeof(PIXELFORMATDESCRIPTOR),  // size of this pfd
        1,                              // version number
        PFD_DRAW_TO_WINDOW |            // support window
        PFD_SUPPORT_OPENGL |            // support OpenGL
        PFD_DOUBLEBUFFER,                // double buffered
        PFD_TYPE_RGBA,                  // RGBA type
        24,                             // 24-bit color depth
        0, 0, 0, 0, 0, 0,               // color bits ignored
        0,                              // no alpha buffer
        0,                              // shift bit ignored
        0,                              // no accumulation buffer
        0, 0, 0, 0,                     // accum bits ignored
        16,                             // 16-bit z-buffer
        0,                              // no stencil buffer
        0,                              // no auxiliary buffer
        PFD_MAIN_PLANE,                 // main layer
        0,                              // reserved
        0, 0, 0                         // layer masks ignored
    };
	if(!(PixelFormat = ChoosePixelFormat(m_pDC->GetSafeHdc(),&pfd)))
	{
		MessageBox(NULL,TEXT("不能设置像素格式"),TEXT("错误"),MB_OK|MB_ICONEXCLAMATION);
		return FALSE;	
	}
	if(!SetPixelFormat(m_pDC->GetSafeHdc(),PixelFormat,&pfd))
	{
		MessageBox(NULL,TEXT("不能设置像素格式"),TEXT("错误"),MB_OK|MB_ICONEXCLAMATION);
		return FALSE;	
	}
	return TRUE;
}

void CMyLibOpenGL::RenderScene()
{
	
	::glPushMatrix();
	//////////////////////// ADD DRAWING CODE HERE//////////////////////////////////////////
	glBegin(GL_QUADS);							// 开始绘制四边形
	// 前侧面
		glNormal3f( 0.0f, 0.0f, 1.0f);					// 法线指向观察者
		glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, -1.0f,  1.0f);	
		glTexCoord2f(1.0f, 0.0f); glVertex3f( 1.0f, -1.0f,  1.0f);	
		glTexCoord2f(1.0f, 1.0f); glVertex3f( 1.0f,  1.0f,  1.0f);	
		glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f,  1.0f,  1.0f);	
		// 后侧面
		glNormal3f( 0.0f, 0.0f,-1.0f);					// 法线背向观察者
		glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.0f, -1.0f, -1.0f);	
		glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.0f,  1.0f, -1.0f);	
		glTexCoord2f(0.0f, 1.0f); glVertex3f( 1.0f,  1.0f, -1.0f);	
		glTexCoord2f(0.0f, 0.0f); glVertex3f( 1.0f, -1.0f, -1.0f);	
		// 顶面
		glNormal3f( 0.0f, 1.0f, 0.0f);					// 法线向上
		glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f,  1.0f, -1.0f);	
		glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f,  1.0f,  1.0f);	
		glTexCoord2f(1.0f, 0.0f); glVertex3f( 1.0f,  1.0f,  1.0f);	
		glTexCoord2f(1.0f, 1.0f); glVertex3f( 1.0f,  1.0f, -1.0f);	
		// 底面
		glNormal3f( 0.0f,-1.0f, 0.0f);					// 法线朝下
		glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.0f, -1.0f, -1.0f);	
		glTexCoord2f(0.0f, 1.0f); glVertex3f( 1.0f, -1.0f, -1.0f);	
		glTexCoord2f(0.0f, 0.0f); glVertex3f( 1.0f, -1.0f,  1.0f);	
		glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.0f, -1.0f,  1.0f);	
		// 右侧面
		glNormal3f( 1.0f, 0.0f, 0.0f);					// 法线朝右
		glTexCoord2f(1.0f, 0.0f); glVertex3f( 1.0f, -1.0f, -1.0f);	
		glTexCoord2f(1.0f, 1.0f); glVertex3f( 1.0f,  1.0f, -1.0f);	
		glTexCoord2f(0.0f, 1.0f); glVertex3f( 1.0f,  1.0f,  1.0f);	
		glTexCoord2f(0.0f, 0.0f); glVertex3f( 1.0f, -1.0f,  1.0f);	
		// 左侧面
		glNormal3f(-1.0f, 0.0f, 0.0f);					// 法线朝左
		glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, -1.0f, -1.0f);	
		glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.0f, -1.0f,  1.0f);	
		glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.0f,  1.0f,  1.0f);	
		glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f,  1.0f, -1.0f);	
	glEnd();	
	::glPopMatrix();
	::glFinish();
}

BOOL CMyLibOpenGL::LoadTexture(CString filename, CString texturename)
{
	AUX_RGBImageRec* textureImage;
	GLuint texture;
	if( textureImage = auxDIBImageLoad(filename) )
	{
		glGenTextures(1,&texture);
		glBindTexture(GL_TEXTURE_2D,texture);
		glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
		gluBuild2DMipmaps(GL_TEXTURE_2D, 3,
					textureImage->sizeX, textureImage->sizeY,
					GL_RGB, GL_UNSIGNED_BYTE,textureImage->data);//这个速度较快 
		m_mTextures[texturename] = texture;//插入到map中
		free(textureImage->data);
		free(textureImage);
		return true;
	}
	else
		MessageBox(NULL,TEXT("载入纹理失败"),TEXT("错误"),MB_OK|MB_ICONEXCLAMATION);
	return false;
}

void CMyLibOpenGL::Destroy()
{
	if(m_hRC)
	{
		wglMakeCurrent(NULL,NULL);
			//MessageBox(NULL,TEXT("断开 DC与RC关系失败 "),TEXT("关闭错误"),MB_OK | MB_ICONINFORMATION);
		if(!wglDeleteContext(m_hRC))
			MessageBox(NULL,TEXT("释放RC失败。"),TEXT("关闭错误"),MB_OK | MB_ICONINFORMATION);
		m_hRC = NULL;
	}
	//在这里不进行DC的释放,这个工作应有mfc来进行,所以这里只是设为null
    m_pDC = NULL;

	m_mTextures.RemoveAll();

	//KillBitmapFontList();
}

void CMyLibOpenGL::SetSize(int x,int y)
{
	glViewport(0,0,x,y);

	GLfloat aspect_ratio = (GLfloat)x/(GLfloat)y;
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(45.0f, aspect_ratio, 0.1f, 1000.0f);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

//void CMyLibOpenGL::BuildBitmapFontList(void)
//{
//	CFont font;
//	m_baseBitmap = glGenLists(96);// 创建96个显示列表
//	BOOL suc = font.CreateFontW(-24,0//如果为0则会按照比率自动匹对
//		,0,0,FW_BOLD,FALSE,FALSE,FALSE,ANSI_CHARSET,OUT_TT_PRECIS,CLIP_DEFAULT_PRECIS,
//		ANTIALIASED_QUALITY,FF_DONTCARE|DEFAULT_PITCH,TEXT("Courier New"));
//	if(!suc)
//	{
//		MessageBox(NULL,TEXT("创建字体失败"),TEXT("关闭错误"),MB_OK | MB_ICONINFORMATION);
//	}
//	CFont* oldfont = m_pDC->SelectObject(&font);
//	wglUseFontBitmaps(m_pDC->GetSafeHdc(),32,96,m_baseBitmap);// 创建96个显示列表，绘制从ASCII码为32-128的字符
//	m_pDC->SelectObject(oldfont);
//	font.DeleteObject();//删除字体
//}


//void CMyLibOpenGL::KillBitmapFontList()
//{
//	glDeleteLists(m_baseBitmap,96);
//}
//
//void CMyLibOpenGL::glPrintBitmapFont(const char* fmt, ...)
//{
//	char text[256];//存字符传
//	memset(text,0,sizeof(char)*256);
//	va_list ap; //指向一个变量列表的指针 
//	if(NULL == fmt)
//		return;
//
//	va_start(ap,fmt);
//	vsprintf(text,fmt,ap);
//	va_end(ap);
//
//	glPushAttrib(GL_LIST_BIT);//把显示列表属性压入属性堆栈,它会防止glListBase影响到我们的程序中的其它显示列表。
//	glListBase(m_baseBitmap - 32);//设置显示列表的基础值.set the display-list m_baseBitmap for glCallLists ,baseSpecifies an integer offset that will be added to glCallLists offsets to generate display-list names. 
//	glCallLists(strlen(text),GL_UNSIGNED_BYTE,text);//调用显示列表绘制字符串.  注意:glListBase中的m_baseBitmap参数只是个偏移量,当调用glCallLists时,glCallLists的第三个参数lists(Specifies the address of an array of name offsets in the display list)中的变量(数组中的内容)将会加上glListBase所设置的m_baseBitmap,即当打印空格(32)时,偏移量的计算应为32 + m_baseBitmap - 32.......
//	glPopAttrib();
//
//}
//
//void CMyLibOpenGL::BuildOutlineFontList()
//{
//	CFont font;
//	m_baseOutline = glGenLists(256);// 创建256个显示列表
//	BOOL suc = font.CreateFontW(-12,0//如果为0则会按照比率自动匹对
//		,0,0,FW_BOLD,FALSE,FALSE,FALSE,SYMBOL_CHARSET,OUT_TT_PRECIS,CLIP_DEFAULT_PRECIS,
//		ANTIALIASED_QUALITY,FF_DONTCARE|DEFAULT_PITCH,TEXT("Wingdings"));
//	if(!suc)
//	{
//		MessageBox(NULL,TEXT("创建字体失败"),TEXT("关闭错误"),MB_OK | MB_ICONINFORMATION);
//	}
//	CFont* oldfont = m_pDC->SelectObject(&font);
//	wglUseFontOutlines(m_pDC->GetSafeHdc()//设置当前窗口设备描述表的句柄
//				,0					//第一个ASCII码值
//				,255				//字符数
//				,m_baseOutline		//第一个显示列表的名称
//				,0.0f				// 字体的光滑度，越小越光滑，0.0为最光滑的状态
//				,0.2f				// 在z方向突出的距离
//				,WGL_FONT_POLYGONS		// 使用多边形来生成字符，每个顶点具有独立的法线
//				,gmf);	
//	m_pDC->SelectObject(oldfont);
//	font.DeleteObject();//删除字体
//}
//
//void CMyLibOpenGL::KillOutlineFontList()
//{
//	glDeleteLists(m_baseOutline,256);
//}
//
//void CMyLibOpenGL::glPrintOutlineFont(const char* fmt, ...)
//{
//	float	length = 0.0;//字符串的长度
//	char	text[256];//保存字符串
//	memset(text,0,sizeof(char)*256);
//	va_list	ap;//变量列表指针
//	if( NULL == fmt)
//	{
//		return;
//	}
//	va_start(ap, fmt);//使ap指向可变变量的首位置
//	vsprintf(text, fmt, ap);//把参数写进text字符数组
//	va_end(ap);
//	TRACE(text);
//	for( int loop = 0; loop<(strlen(text)); loop++) //计算整个字符串的长度
//	{
//		length += gmf[text[loop]].gmfCellIncX;
//	}
//	TRACE("%f",length);
//	glTranslatef(-length/2, 0.0f, 0.0f);//为的是字符居中显示
//	glPushAttrib(GL_LIST_BIT);	//把显示列表属性压入属性堆栈
//	glListBase(m_baseOutline);  //把m_baseOutline设为基本偏移量，当调用glCallLists将会调用m_baseOutline + text[0...n]的显示列表;若不调用这句，text地址并不是显示列表地址，会出错
//	glCallLists(strlen(text), GL_UNSIGNED_BYTE, text);
//	glPopAttrib();
//}
//
//void CMyLibOpenGL::SetFog(void)
//{
//	GLfloat fogColor[4]= {0.5f, 0.5f, 0.5f, 1.0f};
//	glClearColor(0.5f,0.5f,0.5f,1.0f);			// 设置背景的颜色为雾气的颜色
//	
//	glFogi(GL_FOG_MODE,GL_EXP2);
//	glFogfv(GL_FOG_COLOR,fogColor);
//	glFogf(GL_FOG_DENSITY,0.7F);
//	glHint(GL_FOG_HINT, GL_DONT_CARE);
//	glFogf(GL_FOG_START, 0.0F);
//	glFogf(GL_FOG_END, 5.0F);
//
//	glEnable(GL_FOG);
//}
