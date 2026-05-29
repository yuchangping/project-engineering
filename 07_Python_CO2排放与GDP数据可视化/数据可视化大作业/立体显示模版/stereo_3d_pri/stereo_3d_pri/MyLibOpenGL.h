#pragma once

class CMyLibOpenGL
{
public:
	CDC*	m_pDC;
	HGLRC	m_hRC;
	CMap<CString, LPCTSTR, GLuint,GLuint>	m_mTextures;

public:
	CMyLibOpenGL(void);
	~CMyLibOpenGL(void);

	virtual BOOL	InitGLRender();//对opengl进行初始化,包括颜色,开启和关闭一些开关
	BOOL	CreateOpenGLRC(CDC* pDC);//创建rc
	virtual void	RenderScene();//渲染场景,在ondraw中调用
	BOOL	LoadTexture(CString filename,CString texturename);
	virtual void	Destroy();
	virtual void	SetSize(int x, int y);
	//显示位图文字
	//void	BuildBitmapFontList(void);//创建96个字体显示列表
	//void	KillBitmapFontList();//删除96个显示列表
	//void	glPrintBitmapFont(const char* fmt, ...);//输出字体函数
	//显示轮廓文字
	//void	BuildOutlineFontList();
	//void	KillOutlineFontList();
	//void	glPrintOutlineFont(const char* fmt, ...);
private:
	BOOL	SetupPixelFormat();//选择匹对的像素格式
	
public:
	//void SetFog(void);
};

