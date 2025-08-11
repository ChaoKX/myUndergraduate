
// VcadView.cpp: CVcadView 类的实现
//

#include "pch.h"
#include "framework.h"
#include <iostream>
// SHARED_HANDLERS 可以在实现预览、缩略图和搜索筛选器句柄的
// ATL 项目中进行定义，并允许与该项目共享文档代码。
#ifndef SHARED_HANDLERS
#include "Vcad.h"
#endif

#include "VcadDoc.h"
#include "VcadView.h"
#include "math.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#define PI 3.1415926

#define LEFT_EDGE 1
#define RIGHT_EDGE 2
#define BOTTOM_EDGE 4
#define TOP_EDGE 8

struct point {
	point(const CVcadView::point& p) {
		// 初始化代码
		float x;
		float y;
	}
};


struct Polygon {
	point* pionts;
	int numPoints;
};


// CVcadView
IMPLEMENT_DYNCREATE(CVcadView, CView)

BEGIN_MESSAGE_MAP(CVcadView, CView)
	// 标准打印命令
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	ON_COMMAND(ID_DRAW_DDALINE, &CVcadView::OnDrawDdaline)
	ON_WM_LBUTTONDBLCLK()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
END_MESSAGE_MAP()

// CVcadView 构造/析构

CVcadView::CVcadView() noexcept
{
	// TODO: 在此处添加构造代码

}

CVcadView::~CVcadView()
{
}

BOOL CVcadView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: 在此处通过修改
	//  CREATESTRUCT cs 来修改窗口类或样式

	return CView::PreCreateWindow(cs);
}

// CVcadView 绘图
void CVcadView::OnDraw(CDC* pDC)
{
	CVcadDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;
	
	// TODO: 在此处为本机数据添加绘制代码
	int i;
	for (i = 0; i < 1000; i++)
	{
		pDC->MoveTo(0, i * 10);
		pDC->LineTo(6000, i * 10);
	}
	for (i = 0; i < 1000; i++)
	{
		pDC->MoveTo(i * 10, 0);
		pDC->LineTo(i * 10, 6000);
	}
	COLORREF color;
	int x, y,r,b,a;//坐标原点
	a = 25; b = 30;
	x = 95; y = 50; r = 30;
	color = RGB(0, 0, 255);
	a = b + 2 * r;
	Midpoint_Circle(x, y, r, color);//圆
	Midpoint_Ellipse(x, y, a, b, color);//椭圆

	
	//求五角星点坐标
	float r_min = r * sin(double(18 * PI / 180.0)) / sin(double(126 * PI / 180.0));//凹点半径
	point peak[5];//顶点
	point valley[5];//凹点
	//已知五角星一个顶点坐标
	peak[0].x = x;
	peak[0].y = y-r+1; //angle* M_PI / 180.0
	peak[1].x = x + r*sin(double(72 * PI / 180.0))-1;
	peak[1].y = y - r*cos(double(72 * PI / 180.0));
	peak[2].x = x + r*cos(double(54 * PI / 180.0));
	peak[2].y = y + r*sin(double(54 * PI / 180.0));
	for ( i = 3; i < 5; i++)
	{
		peak[i].x = x * 2 - peak[5 - i].x;
		peak[i].y = peak[5 - i].y;
	}
	peak[2].y -= 1;
	peak[3].y -= 1;
	peak[4].x += 1;
	valley[0].x = x + r_min * sin(double(36 * PI / 180.0));
	valley[0].y = y - r_min * cos(double(36 * PI / 180.0));
	valley[1].x = x + r_min * cos(double(36 * PI / 180.0));
	valley[1].y = y + r_min * sin(double(36 * PI / 180.0));
	valley[2].x = x;
	valley[2].y = y + r_min;
	for ( i = 3; i < 5; i++)
	{
		valley[i].x = 2 * x - valley[4 - i].x;
		valley[i].y = valley[4 - i].y;
	}
	//顶点与凹点依次相连，绘制出五角星
	color = RGB(255, 0, 0);
    for (int i = 0; i < 5; i++)
	{
		New_Midpoint_Line(peak[i].x, peak[i].y, valley[i].x, valley[i].y,color);
	}
	for (int i = 0; i < 4; i++)
	{
		New_Midpoint_Line(valley[i].x, valley[i].y, peak[i + 1].x, peak[i + 1].y, color);
	}
	New_Midpoint_Line(valley[4].x, valley[4].y, peak[0].x, peak[0].y, color);

	


	//将五角星的顶点和凹点都输入同一个数组,并从最高顶点顺时针不分凹凸记录
	point vertice[100];
	for (i = 0; i < 10; i++)
	{
		if (i % 2 == 0)
			vertice[i] = peak[i / 2];
		else
			vertice[i] = valley[i / 2];
	}
	int y_max = 0, y_min = 1000, x_min = 1000, x_max = 0;
	for (i = 0; i < 10; i++)
	{
		if (y_max < vertice[i].y)y_max = vertice[i].y;
		if (y_min > vertice[i].y)y_min = vertice[i].y;
		if (x_max < vertice[i].x)x_max = vertice[i].x;
		if (x_min > vertice[i].x)x_min = vertice[i].x;
	}
	point test;//判断点是否在五角星内部

	for (test.x = x_min; test.x <= x_max; test.x++)
	{
		for (test.y = y_min; test.y <= y_max; test.y++)
		{
			if(InPoly(test,vertice,10))
			SetPixel(test.x,test.y,color);
		}
	}

	//正方形
	int t = sqrt(2) * r / 2;
	//color = RGB(255, 0, 0);
	color = RGB(0, 255, 0);
	DDA_Line(x - t, y + t, x + t, y + t, color);
	DDA_Line(x - t, y - t, x + t, y - t, color);
	for (i = y - t; i <= y + t; i++)
		SetPixel(x - t, i, color);
	for (i = y - t; i <= y + t; i++)
		SetPixel(x + t, i, color);
	
	int left = x - t;
	int right = x + t;
	int top = y - t;
	int bottom = y + t;
	int n=clipping(vertice, 10, left, right, top, bottom);
	y_max = 0, y_min = 1000, x_min = 10000, x_max = 0;
	for (i = 0; i < n; i++)
	{
		if (y_max < vertice[i].y)y_max = vertice[i].y;
		if (y_min > vertice[i].y)y_min = vertice[i].y;
		if (x_max < vertice[i].x)x_max = vertice[i].x;
		if (x_min > vertice[i].x)x_min = vertice[i].x;
	}
	for (test.x = x_min; test.x <= x_max; test.x++)
	{
		for (test.y = y_min; test.y <= y_max; test.y++)
		{
			if (InPoly(test, vertice, n))
				SetPixel(test.x, test.y, color);
		}
	}

}


// CVcadView 打印

BOOL CVcadView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// 默认准备
	return DoPreparePrinting(pInfo);
}

void CVcadView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加额外的打印前进行的初始化过程
}

void CVcadView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加打印后进行的清理过程
}


// CVcadView 诊断

#ifdef _DEBUG
void CVcadView::AssertValid() const
{
	CView::AssertValid();
}

void CVcadView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CVcadDoc* CVcadView::GetDocument() const // 非调试版本是内联的
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CVcadDoc)));
	return (CVcadDoc*)m_pDocument;
}
#endif //_DEBUG


// CVcadView 消息处理程序


// 在指定位置（x，y）按指定颜色（color）点亮像素
void CVcadView::SetPixel(int x, int y, COLORREF color)
{
	// TODO: 在此处添加实现代码.
	CClientDC dc(this);
	CBrush newbrush;
	newbrush.CreateSolidBrush(color);

	CBrush* oldbrush = dc.SelectObject(&newbrush);

	dc.Rectangle(x * 10, y * 10, x * 10 + 10, y * 10 + 10);

	dc.SelectObject(oldbrush);
	return;
}


// 返回指定位置(x,y)像素的颜色
COLORREF CVcadView::GetPixel(int x, int y)
{
	// TODO: 在此处添加实现代码
	CClientDC dc(this);
	COLORREF color = dc.GetPixel(x * 10 + 5, y * 10 + 5);
	return color;
	return COLORREF();
}


// 用DDA算法划线
void CVcadView::DDA_Line(int x0, int y0, int x1, int y1, COLORREF color)
{
	// TODO: 在此处添加实现代码.
		int x;
		float k, y;
		y = y0;
		k = (y1 - y0) / (x1 - x0);
		for(x = x0; x <= x1; x++)
		{
			SetPixel(x, int(y + 0.5), color);
			y += k;
		}
}


void CVcadView::OnDrawDdaline()
{
	// TODO: 在此添加命令处理程序代码
	COLORREF color;
	color = RGB(255, 0, 0);
	
	int x0, x1, y0, y1;
	x0 = 10; y0 = 10;
	x1 = 100; y1 = 30;
	DDA_Line(x0, y0, x1, y1,color);
}


void CVcadView::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值

	CView::OnLButtonDown(nFlags, point);
}


void CVcadView::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值

	CView::OnLButtonUp(nFlags, point);
}


// 中点划线算法
void CVcadView::Midpoint_Line(int x0, int y0, int x1, int y1, COLORREF color)
{
	// TODO: 在此处添加实现代码.
	int x, y, d1, d2, d, a, b; 
		x = x0; y = y0;
	a = y0 - y1;
	b = x1 - x0;
	d = 2 * a + b;
	d1 = 2 * a + 2 * b;
	d2 = 2 * a;
	SetPixel(x, y, color);  
	while(x < x1)
	{
		if(d < 0)
		{
			x++;
			y++;
			d += d1;
		}
		else{
		x++;
		d += d2; }
		SetPixel(x, y, color);
	}
}


// Bresenham划线算法
void CVcadView::Bresenham_Line(int x0, int y0, int x1, int y1, COLORREF color)
{
	// TODO: 在此处添加实现代码.
	int x, y;
	float k, e;
	x = x0; y = y0;
	k = (y1 - y0) / (x1 - x0); e = -0.5;
	for(int i = 0; i <= x1 - x0; i++)
	{
		SetPixel(x, y, color);
		x++;
		e = e + k;
		if(e >= 0)
		{
			y++;
			e -= 1;
		}
	}
}


// 中点划圆算法划线


void CVcadView::Midpoint_Circle(int x, int y, int r, COLORREF color)//x,y为圆心坐标
{
	// TODO: 在此处添加实现代码.
	int dx = 0, dy = r, d = 1 - r;

	while (dx <= dy)
	{
		SetPixel(x + dx, y + dy, color);
		SetPixel(x + dx, y - dy, color);
		SetPixel(x - dx, y + dy, color);
		SetPixel(x - dx, y - dy, color);
		SetPixel(x + dy, y + dx, color);
		SetPixel(x + dy, y - dx, color);
		SetPixel(x - dy, y + dx, color);
		SetPixel(x - dy, y - dx, color);

		if (d < 0)
			d += 2 * dx + 3;
		else
		{
			d += 2 * (dx - dy) + 5;
			dy--;
		}

		dx++;
	}

}


void CVcadView::Midpoint_Ellipse(int x, int y, int a, int b, COLORREF color)
{
	// TODO: 在此处添加实现代码.
	int dx, dy,t;
	float d1, d2;
	dx = 0; dy = b;
	t = y;
	d1 = b * b + a * a * (-b + 0.25);
	SetPixel(x + dx, y+dy,color);
	SetPixel(x - dx, y - dy, color);
	SetPixel(x + dx, y - dy, color);
	SetPixel(x - dx, y + dy, color);
	while (b * b * (dx + 1) < a * a * (dy - 0.5))
	{
			if (d1 < 0) {
				d1 += b * b * (2 * dx + 3);
				dx++;
			}
			else {
				d1 += (b * b * (2 * dx + 3) + a * a * (-2 * dy + 2));
				dx++; dy--;
			}
			t += dy;
			SetPixel(x + dx, y + dy, color);
			SetPixel(x - dx, y - dy, color);
			SetPixel(x + dx, y - dy, color);
			SetPixel(x - dx, y + dy, color);
	}
	d2 = sqrt(b * (dx + 0.5)) + sqrt(a * (dy - 1) - sqrt(a * b));
	while (dy>0)
	{
		if (d2 < 0)
		{
			d2 += b * b * (2 * dx + 2) + a * a * (-2 * dy + 3);
			dx++; dy--;
		}
		else {
			d2 += a * a * (-2 * dy + 3);
			dy--;
		}
		SetPixel(x + dx, y + dy, color);
		SetPixel(x - dx, y - dy, color);
		SetPixel(x + dx, y - dy, color);
		SetPixel(x - dx, y + dy, color);
	}
}


// 无斜率限制的划线算法
void CVcadView::New_Midpoint_Line(int x0, int y0, int x1, int y1, COLORREF color)
{
	// TODO: 在此处添加实现代码.
	int x, y, d1, d2, d, a, b;
	float k;
	//确保x0位于x1左侧
	int t;
	if (x0 > x1)
	{
		t = x0; x0 = x1; x1 = t;
		t = y0; y0 = y1; y1 = t;
	}
	a = y0 - y1;
	b = x1 - x0;
	k = (float)a / (x0 - x1);
	x = x0; y = y0;
	SetPixel(x, y, color);
	if (b == 0)
		k = -1 * a * 100;
	else
		k = (float)a / (x0 - x1);
	if (k > 0 && k <= 1)//斜率在(0,1]
	{
		d = 2 * a + b;
		d1 = 2 * a + 2 * b;
		d2 = 2 * a;
		while (x < x1)
		{
			if (d < 0)
			{
				x++;
				y++;
				d += d1;
			}
			else {
				x++;
				d += d2;
			}
			SetPixel(x, y, color);
		}
	}
	else if (k <= 0 && k > -1)//斜率(-1,0]
	{
		d = 2 * a - b;
		d1 = 2 * a - 2 * b;
		d2 = 2 * a;
		while (x<x1)
		{
			if (d < 0)
			{
				x++;
				d += d2;
			}
			else {
				
				x++;
				y--;
				d += d1;
			}
			SetPixel(x, y, color);
		}
	}
	else if (k > 1)//斜率>1
	{
		d = a + 2 * b;
		d2 = 2 * a + 2 * b;
		d1 = 2 * b;
		while (y < y1)
		{
			if (d <= 0)
			{
				y++;
				d += d1;
			}
			else {
				x++; y++;
				d += d2;
			}
			SetPixel(x, y, color);
		}
	}
	else//斜率<-1
	{
		d = a - 2 * b;
		d1 = 2 * a - 2 * b;
		d2 = -2 * b;
		while (y > y1)
		{
			if (d <= 0)
			{
				x++;
				y--;
				d += d1;
			}
			else {
				y--;
				d += d2;
			}
			SetPixel(x, y, color);
		}
	}
}



bool CVcadView::PointInPoly(point test, point* p)
{
	// TODO: 在此处添加实现代码.
	bool inside = false;
	int j = 9;
	for (int i = 0; i < 10; i++)
	{
		// 点在边上，直接true
			if ((p[i].x == test.x && p[i].y == test.y) ||(p[j].x == test.x && p[j].y == test.y)) 
		{
			return true;
		}
		
		// 检查射线与多边形边的交点
		if ((p[i].y - test.y) * (p[j].y - test.y) <= 0 &&
			test.x <= (p[j].x - p[i].x) * (test.y - p[i].y) / (p[j].y - p[i].y) + p[i].x)
		{
			inside = !inside;
		}
		j = i; // 移动到下一个边
	}
	return inside;
	
}



bool CVcadView::InPoly(point test, point* p, int n)
{
	// TODO: 在此处添加实现代码.
	if (n < 3) return false; // 如果顶点数少于3个，多边形不成立

	bool inside = false;
	for (int i = 0; i < n; i++) // 使用顶点数量作为循环条件
	{
		int j = (i + 1) % n;
		// 检查点是否在边上
		if ((test.x == p[i].x && test.y == p[i].y) || (test.x == p[j].x && test.y == p[j].y))
		{
			return true;
		}
		float k = (p[j].y - p[i].y) / (p[j].x - p[i].x);
		// 检查射线与多边形边的交点
		if (p[i].y < test.y && p[j].y >= test.y || p[j].y < test.y && p[i].y >= test.y)
		{
			if (test.x <= (p[j].x - p[i].x) * (test.y - p[i].y) / (p[j].y - p[i].y) + p[i].x+0.5*k)
			{
				inside = !inside;
			}
		}
	}
	return inside;
}




int CVcadView::x_intersect(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4)
{
	// TODO: 在此处添加实现代码.
	int num = (x1 * y2 - y1 * x2) * (x3 - x4) -
		(x1 - x2) * (x3 * y4 - y3 * x4);
	int den = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);
	return num / den;
}



int CVcadView::y_intersect(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4)
{
	// TODO: 在此处添加实现代码.
	int num = (x1 * y2 - y1 * x2) * (y3 - y4) -
		(y1 - y2) * (x3 * y4 - y3 * x4);
	int den = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);
	return num / den;
}

int CVcadView::clipping(point* p, int poly_size, int left, int right, int top, int bottom)
{
	// TODO: 在此处添加实现代码.
	point new_poly[1000];
	int new_poly_size = 0;
	for (int i = 0; i < poly_size; i++)
	{
		int k = (i + 1) % poly_size;
		int code0 = 0;
		int code1 = 0;
		
		if (p[i].x < left) code0 += 1;
		else if (p[i].x > right) code0 += 2;
		if (p[i].y > bottom) code0 += 4;
		else if (p[i].y < top) code0 += 8;

		if (p[k].x < left) code1 += 1;
		else if (p[k].x > right) code1 += 2;
		if (p[k].y > bottom) code1 += 4;
		else if (p[k].y < top) code1 += 8;

		if ((code0 | code1) == 0)
		{
			new_poly[new_poly_size].x = p[i].x;
			new_poly[new_poly_size].y = p[i].y;
			new_poly_size++;
			new_poly[new_poly_size].x = p[k].x;
			new_poly[new_poly_size].y = p[k].y;
			new_poly_size++;
		}
		else if ((code0 & code1) != 0)
		{
			break;
		}
		else
		{
			point outPoint;
			int outCode;
			if (code0 != 0)
			{
				outPoint = p[i];
				outCode = code0;
				//new_poly[new_poly_size].x = p[k].x;
				//new_poly[new_poly_size].y = p[k].y;
				//new_poly_size++;
			}
			else
			{
				outPoint = p[k];
				outCode = code1;
				new_poly[new_poly_size].x = p[i].x;
				new_poly[new_poly_size].y = p[i].y;
				new_poly_size++;
			}
			if (outCode & 1) // 在窗口左侧
			{
				outPoint.y = y_intersect(p[i].x, p[i].y, p[k].x, p[k].y, left, top, left, bottom);
				outPoint.x = left;
			}
			else if (outCode & 2) // 在窗口右侧
			{
				outPoint.y = y_intersect(p[i].x, p[i].y, p[k].x, p[k].y, right, top, right, bottom);
				outPoint.x = right;
			}
			else if (outCode & 4) // 在窗口下方
			{
				outPoint.x = x_intersect(p[i].x, p[i].y, p[k].x, p[k].y, left, bottom, right, bottom);
				outPoint.y = bottom;
			}
			else if(outCode & 8) // 在窗口上方
			{
				outPoint.x = x_intersect(p[i].x, p[i].y, p[k].x, p[k].y, left, top, right, top);
				outPoint.y = top;
			}
			new_poly[new_poly_size].x = outPoint.x;
			new_poly[new_poly_size].y = outPoint.y;
			new_poly_size++;
		}
	}
	poly_size = new_poly_size;
	for (int i = 0; i < poly_size; i++)
	{
		p[i].x = new_poly[i].x;
		p[i].y = new_poly[i].y;
	}
	return poly_size;
}
