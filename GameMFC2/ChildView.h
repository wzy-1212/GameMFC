
// ChildView.h: CChildView 类的接口
//


#pragma once


// CChildView 窗口

class CChildView : public CWnd
{
// 构造
public:
	CChildView();

// 特性
public:

	struct Hero
	{
		CImage hero;     //保存英雄的图像
		int x;             //保存英雄的位置
		int y;
		int direct;        //英雄的方向
		int frame;         //运动到第几张图片
		int yMove;          //每秒y方向走多少
		int gravity;       //重力加速度
		int width;          //图片的宽度，用于障碍物的碰撞判定
		int height;         //高度
		int Xcenter;        //
		int Ycenter;
		int v0;
	}MyHero;
	struct Mushrooom
	{
		CImage mushroom;     //保存图像
		int x;             //保存位置
		int y;
		int direct;
		int frame;         //运动到第几张图片
		int width;          //图片的宽度，用于障碍物的碰撞判定
		int height;         //高度
		int Xcenter;        //
		int Ycenter;
	}mushroom;
	struct Coin
	{
		CImage coinpic;     //保存金币的图像
		int x;             //保存金币的位置
		int y;
		int width;          //图片的宽度
		int height;         //高度
		int Xcenter;        
		int Ycenter;
		int frame;
	}coin[3];
	struct score
	{
		int score;
	}Score;
	struct direct
	{
		int direct;
	}Direct;
	CRect m_client;     //保存客户区大小
	CImage m_bg;     //背景图片
	CImage m_bgblack; //背景蒙版图

	CSize m_sClient;//客户区大小
	CString m_score;
	CString m_scores;

	int m_xMapStart;     //x方向上地图的起始点
	int m_yMapStart;
	int m_mapWidth;      //背景地图的宽度
	int m_mapHeight;

	CDC m_cacheDC;   //缓冲DC
	CBitmap m_cacheCBitmap;//缓冲位图
// 操作
public:

// 重写
	protected:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

// 实现
public:
	virtual ~CChildView();

	// 生成的消息映射函数
protected:
	afx_msg void OnPaint();
	DECLARE_MESSAGE_MAP()
public:
	void DrawString(CDC&);
	bool CanCatchSide();
	bool CanCatch();
	bool CanBounce();
	bool CanUp();
	bool CanJump();
	bool CanDrop();
	bool CanPass();
	void JumpHero();
	void GetMapStartX();
	void GetMapStartY();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
};

