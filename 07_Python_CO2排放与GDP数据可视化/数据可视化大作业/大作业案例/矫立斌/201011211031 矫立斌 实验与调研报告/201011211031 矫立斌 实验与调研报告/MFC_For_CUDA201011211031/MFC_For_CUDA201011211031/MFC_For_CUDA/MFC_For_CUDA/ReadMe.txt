//*****************************************************************start:
		//CMainFrame*   pMainFrame=(CMainFrame*)AfxGetApp()-> GetMainWnd();
		//CControlView *pControlView=(CControlView *)(pMainFrame->splitterChild).GetPane(0,1);
		//
		//CTabPage0 * pTabPage0=(CTabPage0 *)pControlView->GetControlTab0();
		//((CButton *)pTabPage0->GetDlgItem(IDC_Showcoordinate))->GetCheck()
/////////////////////////////////////////////////////////////////////end:

问题：
	1.在传递函数中更改设置颜色时经常出现异常，访问错误？具体原因不详
	
	
	
	
	
	
						if((pos_z-1+k_z)<0 || (pos_z-1+k_z)> height_z-1
						|| (pos_x+k_x-1)<0 || (pos_x+k_x-1)> length_x-1
						|| (pos_y-1+k_y)<0 || (pos_y-1+k_y)> width_y-1) 
							continue;





void gra26Neighbour(voxelBytes *data, float4 *dataGra, int length_x, int width_y, int height_z)
{
	float d1=1.0f, d2=1/sqrt(2.0f), d3=1/sqrt(3.0f);

	//d0=0.0f
	//float WkTemplate[]={d3,d2,d3,d2,d1,d2,d3,d2,d3,
	//					d2,d1,d2,d1,d0,d1,d2,d1,d2,
	//					d3,d2,d3,d2,d1,d2,d3,d2,d3};
	
	float WkTemplate_x[]={-d3,0.0f,d3,-d2,0.0f,d2,-d3,0.0f,d3,
							-d2,0.0f,d2,-d1,0.0f,d1,-d2,0.0f,d2,
							-d3,0.0f,d3,-d2,0.0f,d2,-d3,0.0f,d3};
	float WkTemplate_y[]={-d3,-d2,-d3,0.0f,0.0f,0.0f,d3,d2,d3,
							-d2,-d1,-d2,0.0f,0.0f,0.0f,d2,d1,d2,
							-d3,-d2,-d3,0.0f,0.0f,0.0f,d3,d2,d3};
	float WkTemplate_z[]={-d3,-d2,-d3,-d2,-d1,-d2,-d3,-d2,-d3,
							0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,
							d3,d2,d3,d2,d1,d2,d3,d2,d3};

	// 具体求梯度的函数 int支持2的32
	for(int i=0;i<length_x*width_y*height_z;i++){
		//先X后Y再Z
		int pos_z=i/(width_y*length_x);
		int pos_x=i%length_x;  
		int pos_y=i/length_x-pos_z*width_y;
		if(pos_z>0 && pos_z<height_z-1 && pos_x>0 && pos_x <length_x-1 && pos_y>0 && pos_y<width_y-1){
			//pos_z*y*x + pos_x +(pos_y*x)
			for (int k_z=0;k_z<3;k_z++)//z方向
			{
				for (int k_y=0;k_y<3;k_y++)//y方向
				{
					for (int k_x=0;k_x<3;k_x++)//x方向
					{	
						int h=k_z*9+k_y*3+k_x;//h从0-26
						int index=(pos_z-1+k_z)*width_y*length_x + pos_x+k_x-1 +(pos_y-1+k_y)*length_x;
						dataGra[i].x+=data[index]*WkTemplate_x[h];
						dataGra[i].y+=data[index]*WkTemplate_y[h];
						dataGra[i].z+=data[index]*WkTemplate_z[h];
					}
				}
			}
		}
	}

	//8个临界面
	//先X后Y再Z， 利用pos_z*y*x + pos_x +(pos_y*x)定位  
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




__device__
float3 realtime26DomainGra(float3 pos)
{
    float3 r;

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
				if( pox_x<0.0f || pox_x> 1.0f
						|| pox_y<0.0f || pox_y> 1.0f
						|| pox_z<0.0f || pox_z> 1.0f) 
					continue;
				r.x += tex3D(tex, pox_x, pox_y, pox_z)*d_WkTemplate_x[h];
				r.y += tex3D(tex, pox_x, pox_y, pox_z)*d_WkTemplate_y[h];
				r.z += tex3D(tex, pox_x, pox_y, pox_z)*d_WkTemplate_z[h];
			}
		}
	}

    return r;
}



