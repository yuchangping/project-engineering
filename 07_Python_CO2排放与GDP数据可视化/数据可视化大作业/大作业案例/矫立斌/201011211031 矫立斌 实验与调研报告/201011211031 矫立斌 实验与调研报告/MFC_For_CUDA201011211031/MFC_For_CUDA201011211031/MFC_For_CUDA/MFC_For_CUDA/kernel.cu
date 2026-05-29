#ifndef _KERNEL_CU_                                                                                                                                                                                                                                                                                                                                                                                                                                        
#define _KERNEL_CU_


#include "GlobalFuncApi.h"

cudaArray *d_volumeArray = 0;
cudaArray *d_transferFuncArray;
cudaArray *d_filterTransFuncArray;

texture<voxelBytes,  3, cudaReadModeNormalizedFloat> tex;         // 3D texture
//传递函数的纹理 未进行转换，与CPU端的完全相同
texture<float4, 1, cudaReadModeElementType>     transferTex; // 1D transfer function texture
texture<float4, 1, cudaReadModeElementType>     filterTransferTex; // 1D transfer function texture
//******************************************************************************start:添加纹理梯度
//texture<Type, Dim, ReadMode> texRef;
//ReadMode 等于cudaReadModeNormalizedFloat 或cudaReadModeElementType；如果它是
//cudaReadModeNormalizedFloat 且Type 是16 位或者8 位整形，实际返回值是浮点类
//型，对于无符号整型，整形全范围被映射到[0.0，1.0]，对于有符号整型，映射成
//[-1.0，1.0]；例如，无符号八位值为0xff 的纹理元素映射为1；如果ReadMode 是
//cudaReadModeElementType，不会进行转换；ReadMode 是个可选参数，默认为
//cudaReadModeElementType 
//////////////////////////////////////////////////////////////////////////////////end:添加纹理梯度

typedef struct {
    float4 m[3];
} float3x4;

__device__ float offsetVT;

__constant__ float3x4 c_invViewMatrix;  // inverse view matrix

//模拟红蓝3D
__constant__ float3x4 c_invViewMatrixL;
__constant__ float3x4 c_invViewMatrixR;

//数据格式归一化的间隔
__constant__ float3 interval; 

//26邻域模板
__constant__ float d_WkTemplate_x[27];  
__constant__ float d_WkTemplate_y[27];  
__constant__ float d_WkTemplate_z[27];  

struct Ray {
	float3 o;
	float3 d;
};

__device__
int intersectBox(Ray r, float3 boxmin, float3 boxmax, float *tnear, float *tfar)
{
    float3 invR = make_float3(1.0f) / r.d;
    float3 tbot = invR * (boxmin - r.o);
    float3 ttop = invR * (boxmax - r.o);

    float3 tmin = fminf(ttop, tbot);
    float3 tmax = fmaxf(ttop, tbot);

    float largest_tmin = fmaxf(fmaxf(tmin.x, tmin.y), fmaxf(tmin.x, tmin.z));
    float smallest_tmax = fminf(fminf(tmax.x, tmax.y), fminf(tmax.x, tmax.z));

	*tnear = largest_tmin;
	*tfar = smallest_tmax;

	return smallest_tmax > largest_tmin;
}

__device__
float3 mul(const float3x4 &M, const float3 &v)
{
    float3 r;
    r.x = dot(v, make_float3(M.m[0]));//丢弃M.m[0]的w项,没有平移
    r.y = dot(v, make_float3(M.m[1]));
    r.z = dot(v, make_float3(M.m[2]));
    return r;
}

__device__
float4 mul(const float3x4 &M, const float4 &v)
{
    float4 r;
    r.x = dot(v, M.m[0]);
    r.y = dot(v, M.m[1]);
    r.z = dot(v, M.m[2]);
    r.w = 1.0f;
    return r;
}

__device__ uint rgbaFloatToInt(float4 rgba)
{
	// 截断[0.0, 1.0]
    rgba.x = __saturatef(rgba.x);   
    rgba.y = __saturatef(rgba.y);
    rgba.z = __saturatef(rgba.z);
    rgba.w = __saturatef(rgba.w);

	//<< 左移
	return (uint(rgba.w*255)<<24) | (uint(rgba.z*255)<<16) | (uint(rgba.y*255)<<8) | uint(rgba.x*255);
}

__device__
float4 realtimeCentralGra(float3 pos)
{
	float4 r=make_float4(0.0f);

	if(pos.x-interval.x<0.0f) pos.x +=interval.x;
	if(pos.x+interval.x>1.0f) pos.x -=interval.x;
	if(pos.x-interval.y<0.0f) pos.y +=interval.y;
	if(pos.x+interval.y>1.0f) pos.y -=interval.y;
	if(pos.x-interval.z<0.0f) pos.z +=interval.z;
	if(pos.x+interval.z>1.0f) pos.z -=interval.z;

	float x_1=tex3D(tex, pos.x+interval.x, pos.y, pos.z);
	float x_2=tex3D(tex, pos.x-interval.x, pos.y, pos.z);
	float y_1=tex3D(tex, pos.x, pos.y+interval.y, pos.z);
	float y_2=tex3D(tex, pos.x, pos.y-interval.y, pos.z);
	float z_1=tex3D(tex, pos.x, pos.y, pos.z+interval.z);
	float z_2=tex3D(tex, pos.x, pos.y, pos.z-interval.z);

	r.x = (x_1-x_2)/2;
	r.y = (y_1-y_2)/2;
	r.z = (z_1-z_2)/2;
	r.w = length(make_float3(r.x, r.y, r.z));
	
	return r;
}

__device__
float4 realtime26DomainGra(float3 pos)
{
    float4 r=make_float4(0.0f);

	if(pos.x-interval.x<0.0f) pos.x +=interval.x;
	if(pos.x+interval.x>1.0f) pos.x -=interval.x;
	if(pos.x-interval.y<0.0f) pos.y +=interval.y;
	if(pos.x+interval.y>1.0f) pos.y -=interval.y;
	if(pos.x-interval.z<0.0f) pos.z +=interval.z;
	if(pos.x+interval.z>1.0f) pos.z -=interval.z;
	for (int k_z=0;k_z<3;k_z++)//z方向
	{
		for (int k_y=0;k_y<3;k_y++)//y方向
		{
			for (int k_x=0;k_x<3;k_x++)//x方向
			{	
				int h=k_z*9+k_y*3+k_x;//h从0-26
				float pox_x=pos.x+(k_x-1)*interval.x;
				float pox_y=pos.y+(k_y-1)*interval.y;
				float pox_z=pos.z+(k_z-1)*interval.z;
	
				r.x += tex3D(tex, pox_x, pox_y, pox_z)*d_WkTemplate_x[h];
				r.y += tex3D(tex, pox_x, pox_y, pox_z)*d_WkTemplate_y[h];
				r.z += tex3D(tex, pox_x, pox_y, pox_z)*d_WkTemplate_z[h];
			}
		}
	}

	r.w = length(make_float3(r.x, r.y, r.z));

    return r;
}

//由于体素和传递函数都被规整至【0.0,1.0】，当每个体素位数和传递函数的大小未必统一，需补偿映射
__device__ void VolbyteOffsetTrans()
{
	offsetVT = pow((float)2.0,(int)(sizeof(voxelBytes)*8))/(float)(THRESHOLDMAX+1);
}

__device__ float DisToClipArea(float3 d_ClipCore, float3 d_ClipNormal, float3 pos)
{
	//AX+BY+CZ+D=0 面 d_ClipNormal传入时已规范化
	float result = dot(pos,d_ClipNormal) -(d_ClipNormal.x*d_ClipCore.x + d_ClipNormal.y*d_ClipCore.y + d_ClipNormal.z*d_ClipCore.z);
	return result;
}

//求点是否在超二次曲面内部
__device__ bool IsInSuperquadric(float3 SuperquadricParams, float3 d_ClipCore, float3 pos) 
{   
	//SuperquadricParams e、n和超二次曲面围成物体的大小
	float temp_x=pos.x-d_ClipCore.x;
	float temp_y=pos.y-d_ClipCore.y;
	float temp_z=pos.z-d_ClipCore.z;
	float temp=pow((pow(temp_x,2/SuperquadricParams.x)+pow(temp_y,2/SuperquadricParams.x)),SuperquadricParams.x/SuperquadricParams.y)
		+pow(temp_z,2/SuperquadricParams.y)-SuperquadricParams.z;
	
	if(temp<0.0f)
		return TRUE;
	return FALSE; 
}

__device__ bool IsInMagicLantern(uint3 MagicLanternParams, uint x, uint y)
{
	uint temp = (MagicLanternParams.x-x)*(MagicLanternParams.x-x) + (MagicLanternParams.y-y)*(MagicLanternParams.y-y);
	if(temp < MagicLanternParams.z*MagicLanternParams.z)
		return TRUE;
	else return FALSE;
}

//********************************************************start:具体的绘制函数
__device__
float4 preIntegrateFilter(float sf, float sb)//sf  sb是归一化的标量阈值
{
	float4 col = make_float4(0.0f);

	float smin = fminf(sf, sb);
	float smax = fmaxf(sf, sb);

	if(smin == smax)
		return tex1D(filterTransferTex, smin);

	int n = 8;

	float d = (smax - smin)/n;

	float4 temp = make_float4(0.0f);

	float4 tsb = tex1D(filterTransferTex, smax);
	float4 tsf = tex1D(filterTransferTex, smin);

	for(int i = 0; i < n; i++)
	{
		float s = smin + (float)i * d;
		float4 rgba = tex1D(filterTransferTex, s);
		temp += rgba;
	}

	col.w = 1-exp((-d/(smax-smin))*temp.w);
	col.x = (d/(smax-smin))*temp.x;
	col.y = (d/(smax-smin))*temp.y;
	col.z = (d/(smax-smin))*temp.z;
	return col;
}

__device__
float4 preIntegrate(float sf, float sb)//sf  sb是归一化的标量阈值
{
	/*
	if(sf==sb)
		return tex1D(transferTex, sf);

	float d = 0.0005;

	float4 col = make_float4(0.0f);
	float smin=fminf(sf, sb);
	float sfb =abs(sf-sb);

	int n = sfb/d;
	for(int i = 0; i < n; i++)
	{
		col += tex1D(transferTex, smin + (float)i * d);
	}

	col.w = 1-exp(-(d/sfb)*col.w);
	col.x = (d/sfb)*col.x;
	col.y = (d/sfb)*col.y;
	col.z = (d/sfb)*col.z;

	return col;
	*/
	float4 col = make_float4(0.0f);

	float smin = fminf(sf, sb);
	float smax = fmaxf(sf, sb);

	if(smin == smax)
		return tex1D(transferTex, smin);

	int n = 8;

	float d = (smax - smin)/n;

	float4 temp = make_float4(0.0f);

	float4 tsb = tex1D(transferTex, smax);
	float4 tsf = tex1D(transferTex, smin);

	for(int i = 0; i < n; i++)
	{
		float s = smin + (float)i * d;
		float4 rgba = tex1D(transferTex, s);
		temp += rgba;
	}

	col.w = 1-exp((-d/(smax-smin))*temp.w);
	col.x = (d/(smax-smin))*temp.x;
	col.y = (d/(smax-smin))*temp.y;
	col.z = (d/(smax-smin))*temp.z;
	return col;
}

__global__ void
d_render( uint *d_output, uint h_imageW, uint h_imageH,
		 uint d_backgroundColor,
			bool d_preIntegrate,
			float d_brightness, float d_density,float d_transferOffset, float d_transferScale, bool d_mida)
{
	VolbyteOffsetTrans();
    int    maxSteps = 500;
    float  tstep = 0.01f;
    float3 boxMin = make_float3(-1.0f, -1.0f, -1.0f);
    float3 boxMax = make_float3(1.0f, 1.0f, 1.0f);

	//计算出来的x、y，就是代表现在在这个点的结果储存在输出画面的哪个点上
	uint  x = __umul24(blockIdx.x, blockDim.x) + threadIdx.x;
    uint  y = __umul24(blockIdx.y, blockDim.y) + threadIdx.y;

	//计算u、v的值，就是将[0, imageW]和[0, imageH]转换到[-1, 1]上
    float u = (x / (float) h_imageW)*2.0f-1.0f;
    float v = (y / (float) h_imageH)*2.0f-1.0f;

    Ray eyeRay;
    eyeRay.o = make_float3(mul(c_invViewMatrix, make_float4(0.0f, 0.0f, 0.0f, 1.0f)));
    eyeRay.d = normalize(make_float3(u, v, -2.0f));
    eyeRay.d = mul(c_invViewMatrix, eyeRay.d);

	float tnear, tfar;
	int hit = intersectBox(eyeRay, boxMin, boxMax, &tnear, &tfar);
    if (!hit)
	{
		if ((x < h_imageW) && (y < h_imageH)) {
			uint i = __umul24(y, h_imageW) + x;
			d_output[i] = d_backgroundColor;;
		}
	}else
	{
		if (tnear < 0.0f) tnear = 0.0f;
    
		// 从前往后融合
		float4 sum = make_float4(0.0f);
		float t = tnear;

		float preSample;

		if(!d_mida)
		{
			for(int i=0; i<maxSteps; i++) {		
			float3 pos = eyeRay.o + eyeRay.d*t;
			pos = pos*0.5f+0.5f;    // map position to [0, 1] coordinates

			float sample = tex3D(tex, pos.x, pos.y, pos.z)*offsetVT;//修改20120503
			float4 col;
			if(d_preIntegrate)
				col = preIntegrate(sample, preSample);
			else 
				col = tex1D(transferTex, (sample-d_transferOffset)*d_transferScale);
				
			sum.x +=(1-sum.w)*col.x*d_density;
			sum.y +=(1-sum.w)*col.y*d_density;
			sum.z +=(1-sum.w)*col.z*d_density;
			sum.w +=(1-sum.w)*col.w*d_density;

			t += tstep;
			preSample=sample;

			if (t > tfar || sum.w > 1.0f) break;
			}
		}
		else
		{
			//float imax = 0;

			//for(int i=0; i<maxSteps; i++) {		
			//	float3 pos = eyeRay.o + eyeRay.d*t;
			//	pos = pos*0.5f+0.5f;    // map position to [0, 1] coordinates

			//	float sample = tex3D(tex, pos.x, pos.y, pos.z)*offsetVT;//修改20120503
			//	float4 col;
			//	if(d_preIntegrate)
			//		col = preIntegrate(sample, preSample);
			//	else 
			//		col = tex1D(transferTex, (sample-d_transferOffset)*d_transferScale);

			//	float d_beta, d_delta;

			//	if(col.w > imax)
			//	{	
			//		d_delta = col.w-imax;
			//		imax = col.w;
			//	}
			//	else
			//	{
			//		d_delta = 0.0f;
			//	}
			//	
			//	d_beta = 1.0f-d_delta;
			//		
			//	sum.x = sum.x*d_beta+(1-d_beta*sum.w)*col.x*d_density;
			//	sum.y = sum.y*d_beta+(1-d_beta*sum.w)*col.y*d_density;
			//	sum.z = sum.z*d_beta+(1-d_beta*sum.w)*col.z*d_density;
			//	sum.w = sum.w*d_beta+(1-d_beta*sum.w)*col.w*d_density;

			//	t += tstep;
			//	preSample=sample;

			//	if (t > tfar || sum.w > 1.0f) break;
			//	
			//}
			for(int i=0; i<maxSteps; i++) {		
				float3 pos = eyeRay.o + eyeRay.d*t;
				pos = pos*0.5f+0.5f;    // map position to [0, 1] coordinates

				// 不透明值：opacity
				float sample = tex3D(tex, pos.x, pos.y, pos.z)*offsetVT;

				// 根据不透明度(归一化后)查找对应的颜色值
				//col中的颜色值和不透（非关联）
				float4 col;
				if(d_preIntegrate)
					col = preIntegrate(sample, preSample);
				else 
					col = tex1D(transferTex, (sample-d_transferOffset)*d_transferScale);

				float4 originalGra = make_float4(0.0f);
				float3 gradient=make_float3(0.0f);

			
				//if(d_graAccuMode)
				//{
					originalGra = normalize(realtimeCentralGra(pos));
					gradient = -1.0f*make_float3(originalGra.x,originalGra.y,originalGra.z);
				//}
			/*	else
				{
					originalGra = normalize(realtime26DomainGra(pos));
					gradient = -1.0f*make_float3(originalGra.x,originalGra.y,originalGra.z);
				}*/

				//参数均规范化（标准化）
				float3 LightAmbient =  make_float3(0.6f, 0.6f, 0.6f);//漫反射，环境光
				float3 Light =  make_float3(1.0f, 1.0f, 1.0f);

				//Phong光照的直接体绘制：以下所有的参数均为规范单位化
				//Phong模型的公式：I=Ie+Id+Is=Ka*Ia+f(d)*Ip*[Kd*(L点乘N)+Ks*(H点乘N)n次幂] 在此n=2, 由temp2*temp2表明
				float3 light_ray = normalize(d_LightPosition-pos);//光线
				float3 eye_ray = normalize(eyeRay.o-pos);//视线
				float3 H = normalize(light_ray+eye_ray);//L与V的角平分线
				//光衰减后比例
				float attenuateRate = fminf(1.0f/length(d_LightPosition-pos), 1.0f);
				
				float LN = fmaxf(dot(gradient,light_ray),0.0f);//漫反射角度，<0部分是照不到的
				float HN = fmaxf(dot(H,gradient),0.0f); // 镜面反射，<0部分是照不到的

				float3 phong = d_Coefficient_Phong.x*LightAmbient + Light*attenuateRate*(d_Coefficient_Phong.y*LN+d_Coefficient_Phong.z*pow(HN,d_Coefficient_Phong.w));

				sum.x +=(1-sum.w)*(col.x*phong.x)*d_density;
				sum.y +=(1-sum.w)*(col.y*phong.y)*d_density;
				sum.z +=(1-sum.w)*(col.z*phong.z)*d_density;
				sum.w +=(1-sum.w)*col.w*d_density;

				t += tstep;
				preSample=sample;
				if (t > tfar || sum.w > 1.0f) 
					break;
			}
		}
		sum *= d_brightness;

		if ((x < h_imageW) && (y < h_imageH)) {
			uint i = __umul24(y, h_imageW) + x;
			uint c_output = rgbaFloatToInt(sum);
			if(c_output!=0) 
				d_output[i]= c_output;
			else d_output[i] = d_backgroundColor;
		}
	
	}	
}


//MIDA
//__global__ void
//d_render_mida( uint *d_output, uint h_imageW, uint h_imageH,
//		 uint d_backgroundColor,
//			bool d_preIntegrate,
//			float d_brightness, float d_density,float d_transferOffset, float d_transferScale)
//{
//	VolbyteOffsetTrans();
//    int    maxSteps = 500;
//    float  tstep = 0.01f;
//    float3 boxMin = make_float3(-1.0f, -1.0f, -1.0f);
//    float3 boxMax = make_float3(1.0f, 1.0f, 1.0f);
//
//	//计算出来的x、y，就是代表现在在这个点的结果储存在输出画面的哪个点上
//	uint  x = __umul24(blockIdx.x, blockDim.x) + threadIdx.x;
//    uint  y = __umul24(blockIdx.y, blockDim.y) + threadIdx.y;
//
//	//计算u、v的值，就是将[0, imageW]和[0, imageH]转换到[-1, 1]上
//    float u = (x / (float) h_imageW)*2.0f-1.0f;
//    float v = (y / (float) h_imageH)*2.0f-1.0f;
//
//    Ray eyeRay;
//    eyeRay.o = make_float3(mul(c_invViewMatrix, make_float4(0.0f, 0.0f, 0.0f, 1.0f)));
//    eyeRay.d = normalize(make_float3(u, v, -2.0f));
//    eyeRay.d = mul(c_invViewMatrix, eyeRay.d);
//
//	float tnear, tfar;
//	int hit = intersectBox(eyeRay, boxMin, boxMax, &tnear, &tfar);
//    if (!hit)
//	{
//		if ((x < h_imageW) && (y < h_imageH)) {
//			uint i = __umul24(y, h_imageW) + x;
//			d_output[i] = d_backgroundColor;;
//		}
//	}else
//	{
//		if (tnear < 0.0f) tnear = 0.0f;
//    
//		// 从前往后融合
//		float4 sum = make_float4(0.0f);
//		float t = tnear;
//
//		float preSample;
//		float imax = 0;
//
//		for(int i=0; i<maxSteps; i++) {		
//			float3 pos = eyeRay.o + eyeRay.d*t;
//			pos = pos*0.5f+0.5f;    // map position to [0, 1] coordinates
//
//			float sample = tex3D(tex, pos.x, pos.y, pos.z)*offsetVT;//修改20120503
//			float4 col;
//			if(d_preIntegrate)
//				col = preIntegrate(sample, preSample);
//			else 
//				col = tex1D(transferTex, (sample-d_transferOffset)*d_transferScale);
//
//			float d_beta, d_delta;
//
//			if(col.w > imax)
//			{	
//				d_delta = col.w-imax;
//				imax = col.w;
//			}
//			else
//			{
//				d_delta = 0.0f;
//			}
//			
//			d_beta = 1.0f-d_delta;
//				
//			sum.x = sum.x*d_beta+(1-d_beta*sum.w)*col.x*d_density;
//			sum.y = sum.y*d_beta+(1-d_beta*sum.w)*col.y*d_density;
//			sum.z = sum.z*d_beta+(1-d_beta*sum.w)*col.z*d_density;
//			sum.w = sum.w*d_beta+(1-d_beta*sum.w)*col.w*d_density;
//
//			t += tstep;
//			preSample=sample;
//
//			if (t > tfar || sum.w > 1.0f) break;
//			
//		}
//
//		sum *= d_brightness;
//
//		if ((x < h_imageW) && (y < h_imageH)) {
//			uint i = __umul24(y, h_imageW) + x;
//			uint c_output = rgbaFloatToInt(sum);
//			if(c_output!=0) 
//				d_output[i]= c_output;
//			else d_output[i] = d_backgroundColor;
//		}
//	}
//	
//}
//end

__global__ void
d_renderPlane( uint *d_output, uint h_imageW, uint h_imageH, 
					uint d_backgroundColor,
			bool d_preIntegrate,
			float d_brightness, float d_density,float d_transferOffset, float d_transferScale, 
			bool d_SwitchOfInteraction, float3 d_ClipCore, float3 d_ClipNormal, float3 d_SuperquadricParams,
			int d_stateOfInteraction, float4 d_testParams)
{
	
	VolbyteOffsetTrans();
    int    maxSteps = 500;
    float  tstep = 0.01f;
    float3 boxMin = make_float3(-1.0f, -1.0f, -1.0f);
    float3 boxMax = make_float3(1.0f, 1.0f, 1.0f);

	uint  x = __umul24(blockIdx.x, blockDim.x) + threadIdx.x;
    uint  y = __umul24(blockIdx.y, blockDim.y) + threadIdx.y;

    float u = (x / (float) h_imageW)*2.0f-1.0f;
    float v = (y / (float) h_imageH)*2.0f-1.0f;

    Ray eyeRay;
    eyeRay.o = make_float3(mul(c_invViewMatrix, make_float4(0.0f, 0.0f, 0.0f, 1.0f)));//其实只有平移
    eyeRay.d = normalize(make_float3(u, v, -2.0f));
    eyeRay.d = mul(c_invViewMatrix, eyeRay.d);//带旋转不带平移

	float tnear, tfar;
	int hit = intersectBox(eyeRay, boxMin, boxMax, &tnear, &tfar);
    if (!hit)
	{
		if ((x < h_imageW) && (y < h_imageH)) {
			uint i = __umul24(y, h_imageW) + x;
			d_output[i] = d_backgroundColor;;
		}
	}
	else
	{
		uint state;
		if (tnear < 0.0f) tnear = 0.0f;     // clamp to near plane
		float preSample;
		// 从前往后融合
		float4 sum = make_float4(0.0f);
		float t = tnear;
		float ka=0.6f, kd=0.3f, ks=0.1f, ke=3.0f;

		for(int i=0; i<maxSteps; i++) {		
			float3 pos = eyeRay.o + eyeRay.d*t;
			pos = pos*0.5f+0.5f; 

			float InteractPlaneEnhance=0.01f;
			float sample = tex3D(tex, pos.x, pos.y, pos.z)*offsetVT;
			float4 col;
			if(d_preIntegrate)
					col = preIntegrate(sample, preSample);
				else 
					col = tex1D(transferTex, (sample-d_transferOffset)*d_transferScale);

			//默认采用26邻域
			float4 gradient_t= realtime26DomainGra(pos);
			float4 gradient_temp = normalize(gradient_t);
			float3 gradient = -1.0f*normalize(make_float3(gradient_temp.x,gradient_temp.y,gradient_temp.z));
			

			float3 eye_ray = normalize(eyeRay.o-pos);//视线

			if(dot(eyeRay.o,d_ClipNormal)<0)
				d_ClipNormal =-d_ClipNormal;
			
			float dis=DisToClipArea(d_ClipCore, d_ClipNormal, pos);
			float3 LightPosition = d_ClipCore + d_ClipNormal;//视点的位置在切面的单位法线量处
			float3 light_ray = normalize(LightPosition-pos);//光线
			float3 H = normalize(light_ray+eye_ray);//L与V的角平分线
			float w=abs(dis)/InteractPlaneEnhance;//dis为负 w在[0,1]

			if(dis>=-InteractPlaneEnhance && dis<=0.0f)
			{
				//对切面增强:距离切面enhance范围内 关键是如何凸显轮廓

				float LN = fmaxf(dot(gradient,light_ray),0.0f);
				float HN = fmaxf(dot(H,gradient),0.0f); 

				float enhance=ka+kd*LN+ks*pow(HN,ke);

				sum += (1-sum.w)*make_float4(col.x*enhance,col.y*enhance,col.z*enhance,col.w)*col.w*d_density;

				ka +=w*(kd+ke);
				kd *= (1-w);
				ks *= (1-w);
			}

			state = (d_stateOfInteraction%100)/10;
			if(2==state && dis<-InteractPlaneEnhance)
			//剩余部分
			{
				sum += (1-sum.w)*col*col.w*d_density;	
			}
			
			state = (d_stateOfInteraction%1000)/100;
			//保关联
			if(state==2 && dis>0.0f)
			{
				float fn_eyeR=dot(gradient, eye_ray);
				if(fn_eyeR>0.0f)
				{
					float silhoutte_factor =pow(1.0f-fn_eyeR,d_testParams.y)*sin(dis)/d_testParams.z;//*gradient_t.w
					col.w = col.w * silhoutte_factor ;
					sum += (1-sum.w)*col*col.w*d_density;
				}
			}
			t += tstep;
			preSample=sample;
			if (t > tfar || sum.w >= 1.0f) break;
		}

		sum *= d_brightness;

		if ((x < h_imageW) && (y < h_imageH)) {
			uint i = __umul24(y, h_imageW) + x;
			uint c_output = rgbaFloatToInt(sum);
			if(c_output!=0) 
				d_output[i]= c_output;
			else d_output[i] = d_backgroundColor;
		}
	}
}

__global__ void
d_renderSuperquadric( uint *d_output, uint h_imageW, uint h_imageH, 
					uint d_backgroundColor,
					bool d_preIntegrate,
					float d_brightness, float d_density,float d_transferOffset, float d_transferScale, 
					bool d_SwitchOfInteraction, float3 d_ClipCore, float3 d_ClipNormal, float3 d_SuperquadricParams,
					int d_stateOfInteraction, float4 d_testParams)
{
	VolbyteOffsetTrans();
	
    int maxSteps = 1000;
    float tstep = 0.01f;
    float3 boxMin = make_float3(-1.0f, -1.0f, -1.0f);
    float3 boxMax = make_float3(1.0f, 1.0f, 1.0f);

	uint x = __umul24(blockIdx.x, blockDim.x) + threadIdx.x;
    uint y = __umul24(blockIdx.y, blockDim.y) + threadIdx.y;

    float u = (x / (float) h_imageW)*2.0f-1.0f;
    float v = (y / (float) h_imageH)*2.0f-1.0f;

    Ray eyeRay;
    eyeRay.o = make_float3(mul(c_invViewMatrix, make_float4(0.0f, 0.0f, 0.0f, 1.0f)));
    eyeRay.d = normalize(make_float3(u, v, -2.0f));
    eyeRay.d = mul(c_invViewMatrix, eyeRay.d);


	float tnear, tfar;
	int hit = intersectBox(eyeRay, boxMin, boxMax, &tnear, &tfar);
	if (!hit)
	{
		if ((x < h_imageW) && (y < h_imageH)) {
			uint i = __umul24(y, h_imageW) + x;
			d_output[i] = d_backgroundColor;;
		}

	}else
	{
		uint state = (d_stateOfInteraction%100)/10;

		//从后往前融合
		if (tnear < 0.0f) tnear = 0.0f;     // clamp to near plane

		float t = tfar;	
		uint flag=0;//用于标志
		float preSample;

		float4 sum = make_float4(0.0f);
		float InteractPlaneEnhance=d_SuperquadricParams.z/8.0f;
		float3 SuperquadricParams_Cinside=d_SuperquadricParams;
		SuperquadricParams_Cinside.z -=InteractPlaneEnhance;



		for(int i=0; i<maxSteps; i++) 
		{	
			float3 pos = eyeRay.o + eyeRay.d*t;

			pos = pos*0.5f+0.5f;    // map position to [0, 1] coordinates

			//默认采用26邻域
			float4 gradient_t= realtime26DomainGra(pos);
			float4 gradient_temp = normalize(gradient_t);
			float3 gradient = -1.0f*normalize(make_float3(gradient_temp.x,gradient_temp.y,gradient_temp.z));
			float3 eye_ray = normalize(eyeRay.o-pos);//视线

			float ka=0.6f, kd=0.3f, ks=0.1f,ke=3.0f;

			// read from 3D texture
			float sample = tex3D(tex, pos.x, pos.y, pos.z)*offsetVT;; 

			float4 col;
			if(d_preIntegrate)
				col = preIntegrate(sample, preSample);
			else 
				col = tex1D(transferTex, (sample-d_transferOffset)*d_transferScale);

			if(IsInSuperquadric(d_SuperquadricParams, d_ClipCore, pos))
			{
				flag=2;

				if(IsInSuperquadric(SuperquadricParams_Cinside, d_ClipCore, pos))
				{//内部保关联
					if(state==2)
					{
						

						float4 col;
						if(d_preIntegrate)
							col = preIntegrateFilter(sample, preSample);
						else 
							col = tex1D(filterTransferTex, (sample-d_transferOffset)*d_transferScale);
						//引入高斯函数
						sum = lerp(sum, col, col.w*d_density);
					}
				}
				else
				{//半个球切面
					flag=1;

					if(d_SuperquadricParams.y==d_SuperquadricParams.x && d_SuperquadricParams.x==1.0f)
					{
						if(state==1 && dot(d_ClipCore-pos,eye_ray))
						{
							//增强
							float3 LightPosition = d_ClipCore + d_ClipNormal;//视点的位置在切面的单位法线量处
							float3 light_ray = normalize(LightPosition-pos);//光线
							float3 H = normalize(light_ray+eye_ray);//L与V的角平分线
							float w=(d_SuperquadricParams.z-length(d_ClipCore-pos))/InteractPlaneEnhance;//dis为负 w在[0,1]

							float LN = fmaxf(dot(gradient,light_ray),0.0f);
							float HN = fmaxf(dot(H,gradient),0.0f); 

							float enhance=ka+kd*LN+ks*pow(HN,ke);
							enhance *=5.0f;

							sum = lerp(sum, col, col.w*d_density*enhance);

							ka +=w*(kd+ke);
							kd *= (1-w);
							ks *= (1-w);
						}
					}
				}			
			}

			if(flag==0)  
				sum = lerp(sum, col, col.w*d_density);//^-^ lerp(float a, float b, float t) { return a + t*(b-a);

			t -= tstep;
			preSample=sample;
			if (t < tnear) break;
		}

		sum *= d_brightness;

		//用于传回绘制的结果给CPU
		if ((x < h_imageW) && (y < h_imageH)) {
			// write output color
			uint i = __umul24(y, h_imageW) + x;
			uint c_output = rgbaFloatToInt(sum);
			if(c_output!=0) 
				d_output[i]= c_output;
			else d_output[i] = d_backgroundColor;
		}	
	}
	///////////////////////////////////// 
}

//光的衰减函数min[1.0f,(1.0f/c0+c0*dis+c2*dis*dis)]
//__device__ float attenuateFunc(float dis,float3 Params)
//{
//	//参数Params为衰减控制因子
//	float result=1.0f/(Params.x+Params.y*dis+Params.z*dis*dis);
//	if(dis<1.0)
//		return result;
//	else return 1.0f;
//}


__global__ void
d_renderPhong( uint *d_output, uint h_imageW, uint h_imageH,
			  uint d_backgroundColor,
			bool d_preIntegrate,
			bool d_graAccuMode,
			float d_brightness, float d_density,float d_transferOffset, float d_transferScale, 
			bool d_SwitchOfLight, float3 d_LightPosition, float4 d_Coefficient_Phong)
{
	VolbyteOffsetTrans();
    int    maxSteps = 500;
    float  tstep = 0.01f;
    float3 boxMin = make_float3(-1.0f, -1.0f, -1.0f);
    float3 boxMax = make_float3(1.0f, 1.0f, 1.0f);

	uint  x = __umul24(blockIdx.x, blockDim.x) + threadIdx.x;
    uint  y = __umul24(blockIdx.y, blockDim.y) + threadIdx.y;

    float u = (x / (float) h_imageW)*2.0f-1.0f;
    float v = (y / (float) h_imageH)*2.0f-1.0f;

    Ray eyeRay;
    eyeRay.o = make_float3(mul(c_invViewMatrix, make_float4(0.0f, 0.0f, 0.0f, 1.0f)));//其实只有平移
    eyeRay.d = normalize(make_float3(u, v, -2.0f));
    eyeRay.d = mul(c_invViewMatrix, eyeRay.d);//带旋转不带平移

	float tnear, tfar;
	int hit = intersectBox(eyeRay, boxMin, boxMax, &tnear, &tfar);
    if (!hit)
	{
		if ((x < h_imageW) && (y < h_imageH)) {
			uint i = __umul24(y, h_imageW) + x;
			d_output[i] = d_backgroundColor;;
		}
	}else
	{
		if (tnear < 0.0f) tnear = 0.0f;

		float4 sum = make_float4(0.0f);
		float t = tnear;

		float preSample;
		for(int i=0; i<maxSteps; i++) {		
			float3 pos = eyeRay.o + eyeRay.d*t;
			pos = pos*0.5f+0.5f;    // map position to [0, 1] coordinates

			// 不透明值：opacity
			float sample = tex3D(tex, pos.x, pos.y, pos.z)*offsetVT;

			// 根据不透明度(归一化后)查找对应的颜色值
			//col中的颜色值和不透（非关联）
			float4 col;
			if(d_preIntegrate)
				col = preIntegrate(sample, preSample);
			else 
				col = tex1D(transferTex, (sample-d_transferOffset)*d_transferScale);

			float4 originalGra = make_float4(0.0f);
			float3 gradient=make_float3(0.0f);

		
			if(d_graAccuMode)
			{
				originalGra = normalize(realtimeCentralGra(pos));
				gradient = -1.0f*make_float3(originalGra.x,originalGra.y,originalGra.z);
			}
			else
			{
				originalGra = normalize(realtime26DomainGra(pos));
				gradient = -1.0f*make_float3(originalGra.x,originalGra.y,originalGra.z);
			}

			//参数均规范化（标准化）
			float3 LightAmbient =  make_float3(0.6f, 0.6f, 0.6f);//漫反射，环境光
			float3 Light =  make_float3(1.0f, 1.0f, 1.0f);

			//Phong光照的直接体绘制：以下所有的参数均为规范单位化
			//Phong模型的公式：I=Ie+Id+Is=Ka*Ia+f(d)*Ip*[Kd*(L点乘N)+Ks*(H点乘N)n次幂] 在此n=2, 由temp2*temp2表明
			float3 light_ray = normalize(d_LightPosition-pos);//光线
			float3 eye_ray = normalize(eyeRay.o-pos);//视线
			float3 H = normalize(light_ray+eye_ray);//L与V的角平分线
			//光衰减后比例
			float attenuateRate = fminf(1.0f/length(d_LightPosition-pos), 1.0f);
			
			float LN = fmaxf(dot(gradient,light_ray),0.0f);//漫反射角度，<0部分是照不到的
			float HN = fmaxf(dot(H,gradient),0.0f); // 镜面反射，<0部分是照不到的

			float3 phong = d_Coefficient_Phong.x*LightAmbient + Light*attenuateRate*(d_Coefficient_Phong.y*LN+d_Coefficient_Phong.z*pow(HN,d_Coefficient_Phong.w));

			sum.x +=(1-sum.w)*(col.x*phong.x)*d_density;
			sum.y +=(1-sum.w)*(col.y*phong.y)*d_density;
			sum.z +=(1-sum.w)*(col.z*phong.z)*d_density;
			sum.w +=(1-sum.w)*col.w*d_density;

			t += tstep;
			preSample=sample;
			if (t > tfar || sum.w > 1.0f) 
				break;
		}
		    
		sum *= d_brightness;

		//用于传回绘制的结果给CPU
		if ((x < h_imageW) && (y < h_imageH)) 
		{
			uint i = __umul24(y, h_imageW) + x;
			uint c_output = rgbaFloatToInt(sum);
			if(c_output!=0) 
				d_output[i]= c_output;
			else d_output[i] = d_backgroundColor;
		}
	}
}

__global__ void
d_renderNPR( uint *d_output, uint h_imageW, uint h_imageH,
			uint d_backgroundColor,
			bool d_preIntegrate,
			bool d_graAccuMode,
			float d_brightness, float d_density, float d_transferOffset, float d_transferScale, 
			bool d_SwitchOfToneShading, float3 d_VirtualLightOfNPR, float4 d_Params_ToneShading, float3 d_Wcolor_ToneShading, float3 d_Ccolor_ToneShading,
			bool d_SwitchOfSilhouetteEnhance, float4 d_Params_SilhouetteEnhance, 
			bool d_SwitchOfBoundaryEnhance, float4 d_Params_BoundaryEnhance)
{
	VolbyteOffsetTrans();
    int    maxSteps = 500;
    float  tstep = 0.01f;
    float3 boxMin = make_float3(-1.0f, -1.0f, -1.0f);
    float3 boxMax = make_float3(1.0f, 1.0f, 1.0f);

	uint  x = __umul24(blockIdx.x, blockDim.x) + threadIdx.x;
    uint  y = __umul24(blockIdx.y, blockDim.y) + threadIdx.y;

    float u = (x / (float) h_imageW)*2.0f-1.0f;
    float v = (y / (float) h_imageH)*2.0f-1.0f;

    Ray eyeRay;
    eyeRay.o = make_float3(mul(c_invViewMatrix, make_float4(0.0f, 0.0f, 0.0f, 1.0f)));
    eyeRay.d = normalize(make_float3(u, v, -2.0f));
    eyeRay.d = mul(c_invViewMatrix, eyeRay.d);

	float tnear, tfar;
	int hit = intersectBox(eyeRay, boxMin, boxMax, &tnear, &tfar);
    if (!hit)
	{
		if ((x < h_imageW) && (y < h_imageH)) {
			uint i = __umul24(y, h_imageW) + x;
			d_output[i] = d_backgroundColor;;
		}
	}else
	{
		if (tnear < 0.0f) tnear = 0.0f;     

		float4 sum = make_float4(0.0f);
		float t = tfar;

		float preSample;

		for(int i=0; i<maxSteps; i++) {		
			float3 pos = eyeRay.o + eyeRay.d*t;

			pos = pos*0.5f+0.5f;
			float sample = tex3D(tex, pos.x, pos.y, pos.z)*offsetVT;

			float4 col;
			if(d_preIntegrate)
				col = preIntegrate(sample, preSample);
			else 
				col = tex1D(transferTex, (sample-d_transferOffset)*d_transferScale);

			float4 originalGra = make_float4(0.0f);
			float3 gradient=make_float3(0.0f);

		
			if(d_graAccuMode)
			{
				originalGra = normalize(realtimeCentralGra(pos));
				gradient = -1.0f*make_float3(originalGra.x,originalGra.y,originalGra.z);
			}
			else
			{
				originalGra = normalize(realtime26DomainGra(pos));
				gradient = -1.0f*make_float3(originalGra.x,originalGra.y,originalGra.z);
			}

			//NPR
			float4 col_NPR=col;//初始化
			float3 lightRay_NPR = normalize(d_VirtualLightOfNPR-pos);//光线

			float fn_l = dot(gradient,lightRay_NPR);

			if (d_SwitchOfToneShading)
			{
				//Tone shading模型  不对不透明度进行变化
				float3 Ig = make_float3(col.x,col.y,col.z);//物体颜色，包括应用传递函数对应的颜色
				float3 Io = make_float3(0.0f);//直接光照部分和Phong光照模型中漫反射光照部分的计算方法类似
				float3 I = make_float3(1.0f,1.0f,1.0f);//灯光的颜色以及强度

				float3 Cw = d_Wcolor_ToneShading;
				float3 Cc = d_Ccolor_ToneShading;

				float3 It = make_float3(0.0f);

				if(0.5f + fn_l/2.0f>0.0f)
					It= lerp(Cc,Cw,0.5f + fn_l/2.0f);//在两者中间才进行插值

				if(fn_l>0.0f) Io = fn_l*I;//与论文中模型不完全相同，少了个系数Ktd

				float3 col_ToneShading = d_Params_ToneShading.z*Ig + It + d_Params_ToneShading.w*Io;
					
				col_NPR.x = col_ToneShading.x;
				col_NPR.y = col_ToneShading.y;
				col_NPR.z =	col_ToneShading.z;
			}
			
			if(d_SwitchOfSilhouetteEnhance)
			{
				//增加梯度幅值的轮廓增强
				float Ksf=d_Params_SilhouetteEnhance.x;//不参与轮廓增强的比例
				float Kss=d_Params_SilhouetteEnhance.y;//增强量的控制
				float Kse=d_Params_SilhouetteEnhance.z;//控制增强曲线的曲率
				float Ksc=d_Params_SilhouetteEnhance.w;//补偿因子
				
				//实时采用26邻域，但是肯定是 ＜1.0f的?????????????????????????????
				float Gm=fminf(originalGra.w/8.0f,1.0f);
				float w_SilhouetteEnhance = Ksf;
				if(fn_l>0.0f)
					w_SilhouetteEnhance += Kss * Gm * pow(1-fn_l,Kse) + Ksc * (1.0f-Gm);
				col_NPR.w = col_NPR.w * w_SilhouetteEnhance;
			}

			if(d_SwitchOfBoundaryEnhance)
			{
				//还需要修改？？？
				//增加深度距离因子
				float Kf=d_Params_BoundaryEnhance.x;//不参与边界增强部分的比例
				//float Kc=d_Params_BoundaryEnhance.y;//补偿因子:补偿深度较大部分会因为距离太远，不透明度值过小
				float Kd=d_Params_BoundaryEnhance.z;//增强量的控制
				float Ke=d_Params_BoundaryEnhance.w;//控制增强曲线的曲率
				float dis=dot(pos,pos);//距离因子
				
				//实时26邻域 gradient_temp 较大 fminf(Kc*dis,1.0f)
				float w_BoundaryEnhance=Kf + Kd*pow(originalGra.w/8.0f,Ke);
				
				col_NPR.w = col_NPR.w *	w_BoundaryEnhance;
			}

			sum=lerp(sum,col_NPR,col_NPR.w*d_density);
			
			t -= tstep;
			preSample=sample;
			if (t < tnear) break;
		}
		sum *= d_brightness;

		//用于传回绘制的结果给CPU
		if ((x < h_imageW) && (y < h_imageH)) {
			// write output color
			uint i = __umul24(y, h_imageW) + x;
			uint c_output = rgbaFloatToInt(sum);
			if(c_output!=0) 
				d_output[i]= c_output;
			else d_output[i] = d_backgroundColor;
		}
	}
}

__global__ void
d_renderMagicLantern( uint *d_output, uint h_imageW, uint h_imageH, 
					 uint d_backgroundColor,
					 bool d_preIntegrate,
		  float d_brightness, float d_density,float d_transferOffset, float d_transferScale, 
		  uint3 d_MagicLantern)
{
	VolbyteOffsetTrans();
    int    maxSteps = 500;
    float  tstep = 0.01f;
    float3 boxMin = make_float3(-1.0f, -1.0f, -1.0f);
    float3 boxMax = make_float3(1.0f, 1.0f, 1.0f);

	uint  x = __umul24(blockIdx.x, blockDim.x) + threadIdx.x;
    uint  y = __umul24(blockIdx.y, blockDim.y) + threadIdx.y;


    float u = (x / (float) h_imageW)*2.0f-1.0f;
    float v = (y / (float) h_imageH)*2.0f-1.0f;

    // calculate eye ray in world space
    Ray eyeRay;
    eyeRay.o = make_float3(mul(c_invViewMatrix, make_float4(0.0f, 0.0f, 0.0f, 1.0f)));
    eyeRay.d = normalize(make_float3(u, v, -2.0f));
    eyeRay.d = mul(c_invViewMatrix, eyeRay.d);

    // find intersection with box
	float tnear, tfar;
	int hit = intersectBox(eyeRay, boxMin, boxMax, &tnear, &tfar);

///////////////////////////////////////
	
    if (!hit)
	{
		if ((x < h_imageW) && (y < h_imageH)) {
			uint i = __umul24(y, h_imageW) + x;
			d_output[i] = d_backgroundColor;;
		}
	}else
	{
		if (tnear < 0.0f) tnear = 0.0f;
    
		// 从前往后融合
		float4 sum = make_float4(0.0f);
		float t = tnear;

		float sample;
		float preSample;

		for(int i=0; i<maxSteps; i++) {		
			float3 pos = eyeRay.o + eyeRay.d*t;
			pos = pos*0.5f+0.5f;    // map position to [0, 1] coordinates

			sample= tex3D(tex, pos.x, pos.y, pos.z)*offsetVT;
				
			float4 col;

			if(IsInMagicLantern(d_MagicLantern, x, y))
			{
				//在区域内另一种绘制模式
				float4 originalGra = normalize(realtime26DomainGra(pos));
				float3 gradient = -1.0f*make_float3(originalGra.x,originalGra.y,originalGra.z);
				float3 eye_ray = normalize(eyeRay.o-pos);//视线

				if(d_preIntegrate)
					col = preIntegrateFilter(sample, preSample);
				else 
					col = tex1D(filterTransferTex, (sample-d_transferOffset)*d_transferScale);

				sum.x +=(1-sum.w)*col.x*d_density;
				sum.y +=(1-sum.w)*col.y*d_density;
				sum.z +=(1-sum.w)*col.z*d_density;
				sum.w +=(1-sum.w)*col.w*d_density;
			
			}
			else
			{
				//在区域外直接体绘制
				if(d_preIntegrate)
					col = preIntegrate(sample, preSample);
				else 
					col = tex1D(transferTex, (sample-d_transferOffset)*d_transferScale);

				sum.x +=(1-sum.w)*col.x*d_density;
				sum.y +=(1-sum.w)*col.y*d_density;
				sum.z +=(1-sum.w)*col.z*d_density;
				sum.w +=(1-sum.w)*col.w*d_density;
			
			}

			t += tstep;
			preSample=sample;

			if (t > tfar || sum.w > 1.0f) break;
			
		}

		sum *= d_brightness;

		if ((x < h_imageW) && (y < h_imageH)) {
			uint i = __umul24(y, h_imageW) + x;
			uint c_output = rgbaFloatToInt(sum);
			if(c_output!=0) 
				d_output[i]= c_output;
			else d_output[i] = d_backgroundColor;
		}
	}
}


//红蓝3D :注：未进行背景更改
__global__ void
d_render3D( uint *d_output, uint h_imageW, uint h_imageH, 
		   uint d_backgroundColor,
		  bool d_preIntegrate,
		  float d_brightness, float d_density,float d_transferOffset, float d_transferScale)
{
	VolbyteOffsetTrans();
	int    maxSteps = 500;
    float  tstep = 0.01f;
    float3 boxMin = make_float3(-1.0f, -1.0f, -1.0f);
    float3 boxMax = make_float3(1.0f, 1.0f, 1.0f);

	//算出來的 x 和 y，就是代表現在這個點的結果，是要儲存在輸出畫面的哪一點上
	uint  x = __umul24(blockIdx.x, blockDim.x) + threadIdx.x;
    uint  y = __umul24(blockIdx.y, blockDim.y) + threadIdx.y;

	//計算 u, v 的值，就是在把他們由 [0, imageW] 和 [0, imageH] 轉換到 [-1, 1] 的座標定義
    float u = (x / (float) h_imageW)*2.0f-1.0f;
    float v = (y / (float) h_imageH)*2.0f-1.0f;

    // calculate eye ray in world space
    Ray eyeRayL;
    eyeRayL.o = make_float3(mul(c_invViewMatrixL, make_float4(0.0f, 0.0f, 0.0f, 1.0f)));//其实只有平移
    eyeRayL.d = mul(c_invViewMatrixL, normalize(make_float3(u, v, -2.0f)));//带旋转不带平移

	Ray eyeRayR;
    eyeRayR.o = make_float3(mul(c_invViewMatrixR, make_float4(0.0f, 0.0f, 0.0f, 1.0f)));//其实只有平移
    eyeRayR.d = mul(c_invViewMatrixR, normalize(make_float3(u, v, -2.0f)));//带旋转不带平移

    // find intersection with box
	float tnear, tfar;
	int hitL = intersectBox(eyeRayL, boxMin, boxMax, &tnear, &tfar);
	int hitR = intersectBox(eyeRayR, boxMin, boxMax, &tnear, &tfar);
    
	if (tnear < 0.0f) tnear = 0.0f;     // clamp to near plane

    // march along ray from back to front, accumulating color
    float4 sumL = make_float4(0.0f);
    float tL = tnear;	

	if (hitL)
	{
		//左眼： 从前往后融合
		float preSampleL;
		for(int i=0; i<maxSteps; i++) {		
			float3 posL = eyeRayL.o + eyeRayL.d*tL;
			posL = posL*0.5f+0.5f;    // map position to [0, 1] coordinates

			float sampleL = tex3D(tex, posL.x, posL.y, posL.z)*offsetVT;
			float4 colL;
			if(d_preIntegrate)
				colL = preIntegrate(sampleL, preSampleL);
			else 
				colL = tex1D(transferTex, (sampleL-d_transferOffset)*d_transferScale);
			
			sumL += (1-sumL.w)*colL*colL.w*d_density;
			tL += tstep;
			preSampleL=sampleL;
			if (tL > tfar || sumL.w > 1.0f) break;
		}
	}

	sumL *= d_brightness;

	
	float4 sumR = make_float4(0.0f);
	float tR = tnear;
	if(hitR)
	{
		//右眼： 从前往后融合
		float preSampleR;
		for(int i=0; i<maxSteps; i++) {		
			float3 posR = eyeRayR.o + eyeRayR.d*tR;
			posR = posR*0.5f+0.5f;    // map position to [0, 1] coordinates

			float sampleR = tex3D(tex, posR.x, posR.y, posR.z)*offsetVT;
			float4 colR;
			if(d_preIntegrate)
				colR = preIntegrate(sampleR, preSampleR);
			else 
				colR = tex1D(transferTex, (sampleR-d_transferOffset)*d_transferScale);
			
			sumR += (1-sumR.w)*colR*colR.w*d_density;
			tR += tstep;
			preSampleR=sampleR;
			if (tR > tfar || sumR.w > 1.0f) break;
		}
	}

	sumR *= d_brightness;

    if ((x < h_imageW) && (y < h_imageH)) {
        uint i = __umul24(y, h_imageW) + x;
		//sum的第四维没用？？？为啥
		//float4 sum = make_float4(sumL.x*sumL.w,sumR.y*sumR.w,sumR.z*sumR.w,1.0f);
		float4 sum = make_float4(sumR.x*sumR.w, sumL.y*sumL.w, sumL.z*sumL.w, 1.0f);
        uint c_output = rgbaFloatToInt(sum);//+rgbaFloatToInt(sumR);
		if(c_output!=0) 
			d_output[i]= c_output;
		else d_output[i] = d_backgroundColor;
    }
}

//////////////////////////////////////////////////////////end:具体的绘制函数

extern "C"
void initCuda(voxelBytes *h_volume, cudaExtent volumeSize)
{
	float datasize[3]={1.0f/(float)volumeSize.depth, 1.0f/(float)volumeSize.height, 1.0f/(float)volumeSize.width};
	cutilSafeCall(cudaMemcpyToSymbol(interval, datasize, sizeof(datasize)));

	//用于实时计算26领域梯度的模板
	float d1=1.0f, d2=1/sqrt(2.0f), d3=1/sqrt(3.0f);

	float h_WkTemplate_x[27]={-d3,0.0f,d3,-d2,0.0f,d2,-d3,0.0f,d3,
								-d2,0.0f,d2,-d1,0.0f,d1,-d2,0.0f,d2,
								-d3,0.0f,d3,-d2,0.0f,d2,-d3,0.0f,d3};
	float h_WkTemplate_y[27]={-d3,-d2,-d3,0.0f,0.0f,0.0f,d3,d2,d3,
								-d2,-d1,-d2,0.0f,0.0f,0.0f,d2,d1,d2,
								-d3,-d2,-d3,0.0f,0.0f,0.0f,d3,d2,d3};
	float h_WkTemplate_z[27]={-d3,-d2,-d3,-d2,-d1,-d2,-d3,-d2,-d3,
								0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,
								d3,d2,d3,d2,d1,d2,d3,d2,d3};

	cutilSafeCall(cudaMemcpyToSymbol(d_WkTemplate_x, h_WkTemplate_x, sizeof(h_WkTemplate_x)));
	cutilSafeCall(cudaMemcpyToSymbol(d_WkTemplate_y, h_WkTemplate_y, sizeof(h_WkTemplate_y)));
	cutilSafeCall(cudaMemcpyToSymbol(d_WkTemplate_z, h_WkTemplate_z, sizeof(h_WkTemplate_z)));


    // create 3D array
    cudaChannelFormatDesc channelDescVolume = cudaCreateChannelDesc<voxelBytes>();
    
    cutilSafeCall( cudaMalloc3DArray(&d_volumeArray, &channelDescVolume, volumeSize) );

    // copy data to 3D array
    cudaMemcpy3DParms copyParamsVolume = {0};
    copyParamsVolume.srcPtr= make_cudaPitchedPtr((void*)h_volume, volumeSize.width*sizeof(voxelBytes), volumeSize.width, volumeSize.height);
    copyParamsVolume.dstArray= d_volumeArray;
    copyParamsVolume.extent= volumeSize;
    copyParamsVolume.kind= cudaMemcpyHostToDevice;
    cutilSafeCall(cudaMemcpy3D(&copyParamsVolume));

    // set texture parameters
    tex.normalized = true;                      // access with normalized texture coordinates
    tex.filterMode = cudaFilterModeLinear;      // linear interpolation
    tex.addressMode[0] = cudaAddressModeClamp;  // wrap texture coordinates
    tex.addressMode[1] = cudaAddressModeClamp;

    // bind array to 3D texture
    cutilSafeCall(cudaBindTextureToArray(tex, d_volumeArray, channelDescVolume));
}

extern "C"
void initTransFunc(float4 *h_transferMemory, size_t Threshold)
{
	//传递函数的定义是在cpu端 而不是在cuda端，所以调用此函数 需要对cuda 开辟空间
	//http://forums.nvidia.com/index.php?showtopic=83564 cudaCreateChannelDesc<T> T不支持dim3类型
    // create transfer function texture

	cudaChannelFormatDesc channelDesc2 = cudaCreateChannelDesc<float4>();//与下面这条语句作用相同
	//cudaChannelFormatDesc channelDesc2 = cudaCreateChannelDesc(32, 32, 32, 32,cudaChannelFormatKindFloat);
    
	cutilSafeCall(cudaMallocArray( &d_transferFuncArray, &channelDesc2, Threshold, 1));
    cutilSafeCall(cudaMemcpyToArray( d_transferFuncArray, 0, 0, h_transferMemory, sizeof(float4)*Threshold, cudaMemcpyHostToDevice));

	//线性插值
    transferTex.filterMode = cudaFilterModeLinear;

	// 说明纹理坐标进行归一化 在此表示0-阈值：0.0f-1.0f
	//之所以在此的数组最大为阈值：确保不同的阈值都可以对应一个颜色值，基本能够满足变换的需求
    transferTex.normalized = true;    
    transferTex.addressMode[0] = cudaAddressModeClamp;   // wrap texture coordinates

    cutilSafeCall( cudaBindTextureToArray( transferTex, d_transferFuncArray, channelDesc2));	
}

extern "C"
void updateTransFunc(float4 *h_transferMemory, size_t Threshold)
{
	cudaChannelFormatDesc channelDesc2 = cudaCreateChannelDesc<float4>();//与下面这条语句作用相同

    cutilSafeCall(cudaMemcpyToArray( d_transferFuncArray, 0, 0, h_transferMemory, sizeof(float4)*Threshold, cudaMemcpyHostToDevice));

	//线性插值
    transferTex.filterMode = cudaFilterModeLinear;

	// 说明纹理坐标进行归一化 在此表示0-阈值：0.0f-1.0f
	//之所以在此的数组最大为阈值：确保不同的阈值都可以对应一个颜色值，基本能够满足变换的需求
    transferTex.normalized = true;    
    transferTex.addressMode[0] = cudaAddressModeClamp;   // wrap texture coordinates

    cutilSafeCall( cudaBindTextureToArray( transferTex, d_transferFuncArray, channelDesc2));
	
}

extern "C"
void initFilterTransFunc(float4 *h_filterTransferMemory, size_t Threshold)
{
	cudaChannelFormatDesc channelDesc3 = cudaCreateChannelDesc<float4>();//与下面这条语句作用相同
    
	cutilSafeCall(cudaMallocArray( &d_filterTransFuncArray, &channelDesc3, Threshold, 1));
    cutilSafeCall(cudaMemcpyToArray( d_filterTransFuncArray, 0, 0, h_filterTransferMemory, sizeof(float4)*Threshold, cudaMemcpyHostToDevice));

	//线性插值
    filterTransferTex.filterMode = cudaFilterModeLinear;

	// 说明纹理坐标进行归一化 在此表示0-阈值：0.0f-1.0f
	//之所以在此的数组最大为阈值：确保不同的阈值都可以对应一个颜色值，基本能够满足变换的需求
    filterTransferTex.normalized = true;    
    filterTransferTex.addressMode[0] = cudaAddressModeClamp;   // wrap texture coordinates

    cutilSafeCall( cudaBindTextureToArray( filterTransferTex, d_filterTransFuncArray, channelDesc3));	
}

extern "C"
void updateFilterTransFunc(float4 *h_filterTransferMemory, size_t Threshold)
{
	cudaChannelFormatDesc channelDesc3 = cudaCreateChannelDesc<float4>();//与下面这条语句作用相同

    cutilSafeCall(cudaMemcpyToArray( d_filterTransFuncArray, 0, 0, h_filterTransferMemory, sizeof(float4)*Threshold, cudaMemcpyHostToDevice));

	//线性插值
    transferTex.filterMode = cudaFilterModeLinear;

	// 说明纹理坐标进行归一化 在此表示0-阈值：0.0f-1.0f
	//之所以在此的数组最大为阈值：确保不同的阈值都可以对应一个颜色值，基本能够满足变换的需求
    filterTransferTex.normalized = true;    
    filterTransferTex.addressMode[0] = cudaAddressModeClamp;   // wrap texture coordinates

    cutilSafeCall( cudaBindTextureToArray( filterTransferTex, d_filterTransFuncArray, channelDesc3));
}

extern "C" 
void freeCudaBuffers()
{
    cutilSafeCall(cudaFreeArray(d_volumeArray));
    cutilSafeCall(cudaFreeArray(d_transferFuncArray));
	cutilSafeCall(cudaFreeArray(d_filterTransFuncArray));
}

extern "C"
void copyInvViewMatrix(float *invViewMatrix, size_t sizeofMatrix)
{
    cutilSafeCall( cudaMemcpyToSymbol(c_invViewMatrix, invViewMatrix, sizeofMatrix));
}

extern "C"
void copyInvViewMatrix3D(float *invViewMatrixL, float * invViewMatrixR, size_t sizeofMatrix)
{
    cutilSafeCall( cudaMemcpyToSymbol(c_invViewMatrixL, invViewMatrixL, sizeofMatrix) );
	cutilSafeCall( cudaMemcpyToSymbol(c_invViewMatrixR, invViewMatrixR, sizeofMatrix) );
}

//*****************************************************************start:
extern "C"
void render_kernel(dim3 gridSize, dim3 blockSize, uint *d_output, uint h_imageW, uint h_imageH,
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
					int h_stateOfInteraction, float4 h_testParams, bool h_mida)
{						
	if(h_SwitchOfLight)
	{
		//DVR
		d_renderPhong<<<gridSize, blockSize>>>( d_output, h_imageW, h_imageH, 
										h_backgroundColor,
										h_preIntegrate,
										h_graAccuMode,
										h_brightness, h_density, h_transferOffset, h_transferScale, 
										h_SwitchOfLight, h_LightPosition, h_Coefficient_Phong);
									
	}
	else 
		if(h_SwitchOfInteraction)
		{
			uint interactionState=h_stateOfInteraction%10;
			switch(interactionState)
			{
				case 1:
					d_renderPlane<<<gridSize, blockSize>>>( d_output, h_imageW, h_imageH,
										h_backgroundColor,
										h_preIntegrate,
										h_brightness, h_density, h_transferOffset, h_transferScale,
										h_SwitchOfInteraction, h_ClipCore, normalize(h_ClipNormal), h_SuperquadricParams,
										h_stateOfInteraction, h_testParams);
					break;
				case 2:
					d_renderSuperquadric<<<gridSize, blockSize>>>( d_output, h_imageW, h_imageH,
										h_backgroundColor,
										h_preIntegrate,
										h_brightness, h_density, h_transferOffset, h_transferScale,
										h_SwitchOfInteraction, h_ClipCore, normalize(h_ClipNormal), h_SuperquadricParams,
										h_stateOfInteraction, h_testParams);
					break;
				case 3:
					d_renderMagicLantern<<<gridSize, blockSize>>>( d_output, h_imageW, h_imageH, 
												h_backgroundColor,
												h_preIntegrate,
												h_brightness, h_density, h_transferOffset, h_transferScale,
												h_MagicLantern);
					break;
				default:
					;
			}
		}
		else
			if(h_SwitchOfToneShading || h_SwitchOfSilhouetteEnhance || h_SwitchOfBoundaryEnhance)
			{
				//NPR
				d_renderNPR<<<gridSize, blockSize>>>( d_output, h_imageW, h_imageH,
												h_backgroundColor,
												h_preIntegrate,
												h_graAccuMode,
												h_brightness, h_density, h_transferOffset, h_transferScale,
												h_SwitchOfToneShading, h_VirtualLightOfNPR, h_Params_ToneShading, h_Wcolor_ToneShading, h_Ccolor_ToneShading,
												h_SwitchOfSilhouetteEnhance, h_Params_SilhouetteEnhance, 
												h_SwitchOfBoundaryEnhance, h_Params_BoundaryEnhance);
			}
			else d_render<<<gridSize, blockSize>>>( d_output, h_imageW, h_imageH,
										h_backgroundColor,
										h_preIntegrate,
										h_brightness, h_density, h_transferOffset, h_transferScale, h_mida);
}



extern "C"
void render3D_kernel(dim3 gridSize, dim3 blockSize, uint *d_output, uint h_imageW, uint h_imageH,
					 uint h_backgroundColor,
					 bool h_preIntegrate,
					 float h_brightness, float h_density, float h_transferOffset, float h_transferScale)
{						
	d_render3D<<<gridSize, blockSize>>>( d_output, h_imageW, h_imageH, 
										h_backgroundColor,
										h_preIntegrate,
										h_brightness, h_density, h_transferOffset, h_transferScale);
}

extern "C"
void render_mida_kernel(dim3 gridSize, dim3 blockSize, uint *d_output, uint h_imageW, uint h_imageH, 
						uint h_backgroundColor, 
						bool h_preIntegrate, 
						float h_brightness, float h_density,float h_transferOffset, float h_transferScale)
{
	d_render_mida<<<gridSize, blockSize>>>( d_output, h_imageW, h_imageH,
										h_backgroundColor,
										h_preIntegrate,
										h_brightness, h_density, h_transferOffset, h_transferScale);

}

/////////////////////////////////////////////////////////////////////end:

#endif // #ifndef _KERNEL_CU_
