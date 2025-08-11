
// VcadView.h: CVcadView 类的接口
//

#pragma once

class CVcadView : public CView
{
protected: // 仅从序列化创建
	CVcadView() noexcept;
	DECLARE_DYNCREATE(CVcadView)

// 特性
public:
	CVcadDoc* GetDocument() const;
	struct point {
		float x;
		float y;
	};
	struct rectangle {
		int left;
		int right;
		int top;
		int bottom;
	};
	struct Polygon {
		point* pionts;
		int numPoints;
	};

// 操作
public:

// 重写
public:
	virtual void OnDraw(CDC* pDC);  // 重写以绘制该视图
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// 实现
public:
	virtual ~CVcadView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 生成的消息映射函数
protected:
	DECLARE_MESSAGE_MAP()
public:
	// 在指定位置（x，y）按指定颜色（color）点亮像素
	void SetPixel(int x, int y, COLORREF color);
	// 返回指定位置(x,y)像素的颜色
	COLORREF GetPixel(int x, int y);
	// 用DDA算法划线
	void DDA_Line(int x0, int y0, int x1, int y1, COLORREF color);
	afx_msg void OnDrawDdaline();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	// 中点划线算法
	void Midpoint_Line(int x0, int y0, int x1, int y1, COLORREF color);
	// Bresenham划线算法
	void Bresenham_Line(int x0, int y0, int x1, int y1, COLORREF color);
	// 中点划线算法划线
	void Midpoint_Circle(int x, int y, int r, COLORREF color);
	void Midpoint_Ellipse(int x, int y, int a, int b, COLORREF color);
	// 无斜率限制的划线算法
	void New_Midpoint_Line(int x0, int y0, int x1, int y1, COLORREF color);
	bool PointInPoly(point test, point* p);
	bool InPoly(point test, point* p, int n);
	int x_intersect(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4);
	int y_intersect(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4);
	int clipping(point* p, int poly_size, int left, int right, int top, int bottom);
};

#ifndef _DEBUG  // VcadView.cpp 中的调试版本
inline CVcadDoc* CVcadView::GetDocument() const
   { return reinterpret_cast<CVcadDoc*>(m_pDocument); }
#endif
