#include "stdafx.h"
#include "GlobalFuncApi.h"
#include "cutil.h"


//全局变量
//*****************************************************************************
float4 testParams = make_float4(0.0f);
float4 * h_transferMemory =NULL;
float4 * h_filterTransferMemory =NULL;

bool stateChanged = false;
bool isReadyForRendering = false;
bool ShowCoordinate = false;
bool ShowInteractTool = false;
bool Display2DOr3D = false;
bool h_preIntegrate = false;
bool PhantomOrMouseKey = false;

bool h_SwitchOfLight = false;
bool h_SwitchOfToneShading = false;
bool h_SwitchOfSilhouetteEnhance = false;
bool h_SwitchOfBoundaryEnhance = false;

bool colorAccuMode = true;
bool h_graAccuMode = true;

bool h_ViewMouseForTransformModel = true;
bool h_SwitchOfInteraction = false;

//MIDA实验添加的代码
bool h_mida = false;
//end

//|3：h_SwitchOfBoundaryEnhance|2：h_SwitchOfSilhouetteEnhance|1：h_SwitchOfToneShading|0：h_SwitchOfLight|
uint h_Switch = 0;//用二进制的形式存储Bool类型的控制变量
uint h_BackgroundColor = 256; //默认为黑色

float disOfLR=0.02f;
float h_brightness = 1.0f; 
float h_density=0.10f;
float h_transferOffset = 0.0f;
float h_transferScale = 1.0f;
float4 h_Coefficient_Phong = make_float4(0.60f, 0.80f, 1.0f, 0.9f);
float3 h_LightPosition = make_float3(0.0f, 0.0f, 0.0);// 水平、竖直、里外

//基本交互
int h_stateOfInteraction =-1;
float3 h_ClipCore = make_float3(0.5f, 0.5f, 0.5f); 
float3 h_ClipNormal = make_float3(1.0f, 0.0f, 0.0f);//(0.3f, 0.3f, 0.4f)
float3 h_SuperquadricParams = make_float3(1.0f,1.0f,0.06f);//e、n和超二次曲面围成物体的大小

uint3 h_MagicLantern  = make_uint3(323, 323, 80);//在view中的象素位置和半径

float3 h_VirtualLightOfNPR = make_float3(1.1f, 1.1f, 1.1f);

float4 h_Params_ToneShading = make_float4(0.50f, 0.11f, 0.50f, 0.60f);
float4 h_Params_SilhouetteEnhance = make_float4(0.50f, 0.0f, 0.0f, 0.0f);
float4 h_Params_BoundaryEnhance = make_float4(0.6f, 0.0f, 0.0f, 0.0f);

float3 h_Wcolor_ToneShading = make_float3(0.0f, 0.0f, 0.0f);
float3 h_Ccolor_ToneShading = make_float3(0.0f, 0.0f, 0.0f);

struct ClassesOfTransfer *ListHead = NULL;
struct ClassesOfTransfer * CurrentClass = NULL;
int ClassesNum = 0;

//struct DeviceData gServoDeviceData ={false,{1.0f,0.0f,0.0f,0.0f,
//											0.0f,1.0f,-0.5f,66.0f,
//											0.0f,0.5f,1.0f,90.0f,
//											0.0f,0.0f,0.0f,1.0f,
//											}};

//物体模型不变，同时控制视点的变化模拟物体运动
float3 viewTranslation = make_float3(0.0f, 0.0f, -4.0f);
float3 viewRotation = make_float3(0.0f, 0.0f, 0.0f);

//交互工具的运动
float3 toolRotation = make_float3(0.0f, 0.0f, 0.0f);
float3 toolTranslation = make_float3(0.0f, 0.0f, 0.0f);
///////////////////////////////////////////////////////////////////////////////


//项目的全局函数
//*****************************************************************************
int iDivUp(int a, int b)
{
	return (a % b != 0) ? (a / b + 1) : (a / b);
}


voxelBytes * loadRawFile(char *filename, int length_x, int width_y, int height_z, float add_x, float add_y, float add_z){
	FILE *fp = fopen(filename, "rb");

	if (!fp) {
		fprintf(stderr, "Error opening file '%s'\n", filename);
		return 0;
	}

	size_t Osize = length_x * width_y * height_z;
	size_t size = (length_x+2*add_x) * (width_y+2*add_y) * (height_z+2*add_z);

	voxelBytes *dataCopy = (voxelBytes *) malloc(Osize*sizeof(voxelBytes));
	fread(dataCopy, sizeof(voxelBytes), Osize, fp);
	//fread(dataCopy, 1, Osize*sizeof(voxelBytes), fp);
	fclose(fp);

	voxelBytes *data = (voxelBytes *) malloc(size*sizeof(voxelBytes));
	memset(data,0,sizeof(voxelBytes)*size);
	
	//可用于填充原数据:先X后Y再Z
	for(int i=0;i<length_x*width_y*height_z;i++){
		//先X后Y再Z
		int pos_z=i/(width_y*length_x);
		int pos_x=i%length_x;  
		int pos_y=i/length_x-pos_z*width_y;

		//归一化后的位置 ：pos_z*y*x + pos_x +(pos_y*x)
		int index=(pos_z+add_z)*(width_y+add_y*2)*(length_x+add_x*2) + (pos_x+add_x) +(pos_y+add_y)*(length_x+add_x*2);
		
		data[index]=dataCopy[i];
	}
	
	delete dataCopy;
		
	return data;
}


/*
void graCentralDiffer(voxelBytes *data, float4 *dataGra, int length_x, int width_y, int height_z)
{
	//采用的是中心差分法
	for(int i=0;i<length_x*width_y*height_z;i++){
		//先X后Y再Z
		int pos_z=i/(width_y*length_x);
		int pos_x=i%length_x;  
		int pos_y=i/length_x-pos_z*width_y;
		//pos_z*y*x + pos_x +(pos_y*x)
		if(pos_z>0 && pos_z<height_z-1 && pos_x>0 && pos_x <length_x-1 && pos_y>0 && pos_y<width_y-1){
			dataGra[i].x=(data[pos_z*width_y*length_x + pos_x+1 +pos_y*length_x]-data[pos_z*width_y*length_x + pos_x-1 +pos_y*length_x])/2;
			dataGra[i].y=(data[pos_z*width_y*length_x + pos_x +(pos_y+1)*length_x]-data[pos_z*width_y*length_x + pos_x +(pos_y-1)*length_x])/2;
			dataGra[i].z=(data[(pos_z+1)*width_y*length_x + pos_x +pos_y*length_x]-data[(pos_z-1)*width_y*length_x + pos_x +pos_y*length_x])/2;
			dataGra[i].w=1.0f;
		}else dataGra[i]=make_float4(0.5f,0.5f,0.5f,1.0f);//将包围盒最外层的像素梯度设置为(1.0f,1.0f,1.0f)
	}
}*/


void gra26Neighbour(voxelBytes *data, float4 *dataGra, int length_x, int width_y, int height_z)
{
	float d0=0.0f, d1=1.0f, d2=1/sqrt(2.0f), d3=1/sqrt(3.0f);

	//先X后Y再Z
	//float WkTemplate[]={d3,d2,d3,d2,d1,d2,d3,d2,d3,
	//					d2,d1,d2,d1,d0,d1,d2,d1,d2,
	//					d3,d2,d3,d2,d1,d2,d3,d2,d3};
	
	float WkTemplate_x[]={-d3,d0,d3,-d2,d0,d2,-d3,d0,d3,
							-d2,d0,d2,-d1,d0,d1,-d2,d0,d2,
							-d3,d0,d3,-d2,d0,d2,-d3,d0,d3};
	float WkTemplate_y[]={-d3,-d2,-d3,d0,d0,d0,d3,d2,d3,
							-d2,-d1,-d2,d0,d0,d0,d2,d1,d2,
							-d3,-d2,-d3,d0,d0,d0,d3,d2,d3};
	float WkTemplate_z[]={-d3,-d2,-d3,-d2,-d1,-d2,-d3,-d2,-d3,
							d0,d0,d0,d0,d0,d0,d0,d0,d0,
							d3,d2,d3,d2,d1,d2,d3,d2,d3};

	// int支持2的32, 具体求梯度的函数 
	//先X后Y再Z, 利用pos_z*y*x + pos_x +(pos_y*x)定位  
	int h;//26邻域相对位置
	int index;//三维坐标对应在梯度空间的位置
	int graIndex;//某三维坐标点的26邻域在原始数据的相对索引值;
	for(int pos_z=1;pos_z<height_z-1;pos_z++)
	{
		for(int pos_y=1;pos_y<width_y-1;pos_y++)
		{
			for(int pos_x=1;pos_x<length_x-1;pos_x++)
			{
				//pos_z*y*x + pos_x +(pos_y*x)
				index=pos_z*width_y*length_x + pos_x +(pos_y*length_x);
				for (int k_z=0;k_z<3;k_z++)//z方向
				{
					for (int k_y=0;k_y<3;k_y++)//y方向
					{
						for (int k_x=0;k_x<3;k_x++)//x方向
						{	
							h=k_z*9+k_y*3+k_x;//h从0-26
							graIndex=(pos_z-1+k_z)*width_y*length_x + pos_x+k_x-1 +(pos_y-1+k_y)*length_x;
							dataGra[index].x+=data[graIndex]*WkTemplate_x[h];
							dataGra[index].y+=data[graIndex]*WkTemplate_y[h];
							dataGra[index].z+=data[graIndex]*WkTemplate_z[h];
						}
					}
				}
				//归一化，并将梯度幅值存在第四维的项上
				dataGra[index].w = length(dataGra[index]);
				dataGra[index].x=dataGra[index].x/dataGra[index].w;
				dataGra[index].y=dataGra[index].y/dataGra[index].w;
				dataGra[index].z=dataGra[index].z/dataGra[index].w;
			}
		}
	}

	//6个临界面
	//X
	for(int i=0;i<width_y*height_z;i++){
		int pos_y=i%width_y;
		int pos_z=i/width_y;
		//pos_x=0面
		dataGra[pos_z*width_y*length_x + pos_y*length_x]
			=dataGra[pos_z*width_y*length_x + 1 + pos_y*length_x];
		//pos_x=length_x-1面
		dataGra[pos_z*width_y*length_x + length_x-1 + pos_y*length_x]
			=dataGra[pos_z*width_y*length_x + length_x-2 + pos_y*length_x];
	}

	//Y
	for(int i=0;i<length_x*height_z;i++){
		int pos_x=i%length_x;
		int pos_z=i/length_x;
		//pos_y=0面
		dataGra[pos_z*width_y*length_x + pos_x]
			=dataGra[pos_z*width_y*length_x + pos_x + length_x];
		//pos_y=width_y-1面
		dataGra[pos_z*width_y*length_x + pos_x + (width_y-1)*length_x]
			=dataGra[pos_z*width_y*length_x + pos_x + (width_y-2)*length_x];
	}

	//Z
	for(int i=0;i<length_x*width_y;i++){
		int pos_x=i%length_x;
		int pos_y=i/length_x;
		//pos_z=0面
		dataGra[pos_x + pos_y*length_x]
			=dataGra[width_y*length_x + pos_x + pos_y*length_x];
		//pos_z=height_z-1面
		dataGra[(height_z-1)*width_y*length_x + pos_x + pos_y*length_x]
			=dataGra[(height_z-2)*width_y*length_x + pos_x + pos_y*length_x];
	}
}


float4 * loadGradientFile(char *gradientFilePath, voxelBytes *data, int length_x, int width_y, int height_z){
	FILE *fp = fopen(gradientFilePath, "rb");

	int dataSize=length_x*width_y*height_z;
	float4 *dataGra = (float4 *) malloc(dataSize*sizeof(float4));
	//为梯度空间清空 处理
	memset(dataGra,0.0f,sizeof(float4)*dataSize);

	if (!fp) 
	{
		//若目录下没有文件则根据原数据计算其梯度:26邻域
		gra26Neighbour(data, dataGra, length_x, width_y, height_z);

		//存储
		if((fp=fopen(gradientFilePath,"wb"))!=NULL)
		{
			fwrite(dataGra, 1, sizeof(float4)*length_x*width_y*height_z, fp);
			fclose(fp);
		}
		
	}
	else
	{
		//从文件中读取梯度信息
		fread(dataGra, 1, sizeof(float4)*length_x*width_y*height_z, fp);
		fclose(fp);	
	}

	return dataGra;
}
///////////////////////////////////////////////////////////////////////////////