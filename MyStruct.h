#pragma once
class MyStruct
{
	struct point {
		float x;
		float y;
	};
	
	struct Edge //创建边表结构体
	{
		double x;
		int dx;
		double y_max;
		Edge* next;
	};
};

