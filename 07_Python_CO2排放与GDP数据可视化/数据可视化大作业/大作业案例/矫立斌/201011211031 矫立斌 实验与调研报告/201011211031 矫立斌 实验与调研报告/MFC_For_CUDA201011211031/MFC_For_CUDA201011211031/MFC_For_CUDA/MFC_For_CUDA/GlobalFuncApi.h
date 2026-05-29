#ifndef _GLOBALFUNCAPI_H_
#define _GLOBALFUNCAPI_H_

#include <GL/glew.h>
#include <GL/glut.h>
#include <gl/gl.h> 
#include <gl/glu.h>

#include <cutil_inline.h>
#include <cutil_gl_inline.h>
#include <cutil_math.h>

//Device
//#include <HL/hl.h>
//#include <HD/hd.h>
//#include <HLU/hlu.h>
//#include <HDU/hduError.h>
//#include <HDU/hduVector.h>

#include "math.h"
#include <iostream>
using namespace std;

typedef unsigned int uint;

//注明：更改类型 后工程必须重新清理  否则出错
typedef unsigned char voxelBytes;				//体素的字节数 ：8 bit
#define THRESHOLDMAX	255						//无符号整形 8 bit:体素阈值的最大值
#define DISPLAYRANGE	255

//typedef unsigned short voxelBytes;			//体素的字节数 ：16 bit
//#define THRESHOLDMAX	4095					//一般16位中有效数据位12bit:体素阈值的最大值
//#define DISPLAYRANGE	2047

//结构体
struct  ClassesOfTransfer
{
	//int ID;
	char * name;//初始化为空
	int r;
	int g;
	int b;
	int controlPointB0;
	int controlPointB1;
	int controlPointB2;
	int controlPointB3;
	float alpha;
	float importance;
	float refraction;
	struct  ClassesOfTransfer *next;

	//结构体默认初始化的值
	ClassesOfTransfer():name(NULL),r(0),g(0),b(0),
		controlPointB0(1),controlPointB1(1),controlPointB2(1),controlPointB3(1),
		alpha(1.0f),importance(1.0f),refraction(1.0f),next(NULL){}
};

//struct DeviceData
//{
//	HDboolean buttonState;
//	HLfloat affineMatrix[16];
//};
//extern struct DeviceData gServoDeviceData;


//*****************************************************************************
extern float h_transferOffset;
extern float h_transferScale;


//关于传递函数分类
extern struct ClassesOfTransfer * ListHead;// 链表
extern struct ClassesOfTransfer * CurrentClass;
extern int ClassesNum;

extern float4 * h_transferMemory;
extern float4 * h_filterTransferMemory;

extern bool stateChanged;					//控制端有状态改变
extern bool isReadyForRendering;

//**********************常用模块**********************
extern uint h_BackgroundColor;//背景色
extern bool ShowCoordinate;//true：显示物体坐标系  false：不显示
extern float h_brightness;//全局亮度
extern float h_density;//全局密度
extern bool colorAccuMode;//true：为关联色  false：非关联
extern bool h_graAccuMode;//true：中心差分  false：26邻域
extern bool h_preIntegrate;//true：预积分  false：不用预积分
extern bool Display2DOr3D;//true：红蓝3D  false：2D
extern float disOfLR;//视差

//MIDA
extern bool h_mida;//MIDA
//end

//**********************传递函数模块**********************


//**********************渲染模式模块**********************
//Phong
extern bool h_SwitchOfLight;//灯开关
extern float3 h_LightPosition;//灯位置：水平、竖直、里外
extern float4 h_Coefficient_Phong;	//灯系数：ka环境光，kd漫反射，ks镜面反射，n高光区
//NPR
//Toneshading
extern bool h_SwitchOfToneShading;
extern float3 h_VirtualLightOfNPR;
extern float4 h_Params_ToneShading;	//w:Kta（环境）, z:Ktd（漫）; x y 未用
extern float3 h_Wcolor_ToneShading;//Kty（暖色调）
extern float3 h_Ccolor_ToneShading;//Ktb（冷色调）
//轮廓增强
extern float4 h_Params_SilhouetteEnhance;
extern bool h_SwitchOfSilhouetteEnhance;
//深度增强
extern bool h_SwitchOfBoundaryEnhance;
extern float4 h_Params_BoundaryEnhance;

//**********************交互模块**********************
extern int h_stateOfInteraction;
extern bool h_SwitchOfInteraction;
extern bool h_ViewMouseForTransformModel;
extern float3 h_ClipCore;//中心
extern float3 h_ClipNormal; // 法线
extern float3 h_SuperquadricParams; //e、n和超二次曲面围成物体的大小
extern uint3 h_MagicLantern; // view中象素表示

extern float4 testParams;
extern bool ShowInteractTool;
extern bool PhantomOrMouseKey;


//视点变换
extern float3 viewRotation;
extern float3 viewTranslation;

extern float3 toolRotation;
extern float3 toolTranslation;
///////////////////////////////////////////////////////////////////////////////


//函数
//*****************************************************************************
//CUDA GPU端
extern "C" void updateTransFunc(float4 *h_transferMemory,size_t Threshold);
extern "C" void initTransFunc(float4 *h_transferMemory,size_t Threshold);
extern "C" void updateFilterTransFunc(float4 *h_filterTransferMemory,size_t Threshold);
extern "C" void initFilterTransFunc(float4 *h_filterTransferMemory,size_t Threshold);
extern "C" void freeCudaBuffers();
extern "C" void copyParams(float * h_Params,int NumOfParams, bool h_SwitchOfLight, bool h_SwitchOfToneShading);
extern "C" void copyInvViewMatrix(float *invViewMatrix, size_t sizeofMatrix);
extern "C" void copyInvViewMatrix3D(float *invViewMatrixL, float * invViewMatrixR, size_t sizeofMatrix);
extern "C" void initCuda(voxelBytes *h_volume, cudaExtent volumeSize);
extern "C" void render_kernel(dim3 gridSize, dim3 blockSize, uint *d_output, uint h_imageW, uint h_imageH,
							uint h_backgroundColor,
							bool h_preIntegrate,
						    bool h_graAccuMode,
							float h_brightness, float h_density, float h_transferOffset, float h_transferScale, 
							bool h_SwitchOfLight, float3 h_LightPosition, float4 h_Coefficient_Phong, 
							bool h_SwitchOfToneShading, float3 h_VirtualLightOfNPR, float4 h_Params_ToneShading, float3 h_Wcolor_ToneShading, float3 h_Ccolor_ToneShading,
							bool h_SwitchOfSilhouetteEnhance, float4 h_Params_SilhouetteEnhance, 
							bool h_SwitchOfBoundaryEnhance, float4 h_Params_BoundaryEnhance,
							bool h_SwitchOfInteraction, float3 h_ClipCore, float3 h_ClipNormal, float3 h_SuperquadricParams,
							uint3 h_MagicLantern,
							int h_stateOfInteraction,float4 h_testParams, bool h_mida);

extern "C" void render3D_kernel(dim3 gridSize, dim3 blockSize, uint *d_output, uint h_imageW, uint h_imageH,
							uint h_backgroundColor,
							bool h_preIntegrate,
							float h_brightness, float h_density, float h_transferOffset, float h_transferScale);

extern "C" void render_mida_kernel(dim3 gridSize, dim3 blockSize, uint *d_output, uint h_imageW, uint h_imageH,
								   uint h_backgroundColor,
								   bool h_preIntegrate,
								   float h_brightness, float h_density,float h_transferOffset, float h_transferScale);

//CPU端
int iDivUp(int a, int b);
voxelBytes *loadRawFile(char *filename, int length_x, int width_y, int height_z, float add_x, float add_y, float add_z);
void graCentralDiffer(voxelBytes *data, float4 *dataGra, int length_x, int width_y, int height_z);
void gra26Neighbour(voxelBytes *data, float4 *dataGra, int length_x, int width_y, int height_z);
float4 * loadGradientFile(char *gradientFileName, voxelBytes *data, int length_x, int width_y, int height_z);
///////////////////////////////////////////////////////////////////////////////

#endif