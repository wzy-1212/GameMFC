
// ChildView.cpp: CChildView 类的实现
//

#include "pch.h"
#include "framework.h"
#include "GameMFC2.h"
#include "ChildView.h"
#include "conio.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


//定时器的名称用宏比较清楚
#define TIMER_PAINT 1
#define TIMER_HEROMOVE 2
#define TIMER_HEROJUMP 4

//方向

#define RIGHTSTAND 0
#define LEFTSTAND 1
#define RIGHT 2
#define LEFT 3
#define RIGHTUP 4
#define RIGHTDOWN 5
#define LEFTUP 6
#define LEFTDOWN 7
#define RIGHTCATCH 8
#define LEFTCATCH 9


#define WINDOW_WIDTH 1285	
#define WINDOW_HEIGHT 750
// CChildView

CChildView::CChildView()
{
}

CChildView::~CChildView()
{
}


BEGIN_MESSAGE_MAP(CChildView, CWnd)
	ON_WM_PAINT()
	ON_WM_KEYDOWN()
    ON_WM_LBUTTONDOWN()
	ON_WM_TIMER()
	ON_WM_CREATE()
	ON_WM_KEYUP()
END_MESSAGE_MAP()

//将png贴图透明
void TransparentPNG(CImage* png)
{
	for (int i = 0; i < png->GetWidth(); i++)
	{
		for (int j = 0; j < png->GetHeight(); j++)
		{
			unsigned char* pucColor = reinterpret_cast<unsigned char*>(png->GetPixelAddress(i, j));
			pucColor[0] = pucColor[0] * pucColor[3] / 255;
			pucColor[1] = pucColor[1] * pucColor[3] / 255;
			pucColor[2] = pucColor[2] * pucColor[3] / 255;
		}
	}
}


// CChildView 消息处理程序

BOOL CChildView::PreCreateWindow(CREATESTRUCT& cs) 
{
	if (!CWnd::PreCreateWindow(cs))
		return FALSE;

	cs.dwExStyle |= WS_EX_CLIENTEDGE;
	cs.style &= ~WS_BORDER;
	cs.lpszClass = AfxRegisterWndClass(CS_HREDRAW|CS_VREDRAW|CS_DBLCLKS, 
		::LoadCursor(nullptr, IDC_ARROW), reinterpret_cast<HBRUSH>(COLOR_WINDOW+1), nullptr);

	//加载背景
	m_bg.Load(_T("images/bg.png"));
	m_bgblack.Load(_T("images/bgblack.png"));
	//获取背景地图的宽度
	m_mapWidth = m_bg.GetWidth();
	m_mapHeight = m_bg.GetHeight();
	//加载英雄图片
	MyHero.hero.Load(_T("images/heroMove.png"));
	TransparentPNG(&MyHero.hero);
	//加载蘑菇
	mushroom.mushroom.Load(_T("images/mushroom.png"));
	TransparentPNG(&mushroom.mushroom);


	//初始化英雄状态
	MyHero.direct = RIGHTSTAND;
	MyHero.frame = 0;
	MyHero.gravity = 1;
	MyHero.yMove = 0;
	MyHero.width = 80;
	MyHero.height = 130;
	MyHero.v0 = 6;
	//设置英雄初始位置
	MyHero.x = 55;
	MyHero.y = 650;
	//初始化蘑菇
	mushroom.frame = 0;
	mushroom.direct = 0;
	mushroom.width = 80;
	mushroom.height = 80;
	mushroom.x = 6;
	mushroom.y = 430;
	//设置地图初始从最左端开始显示
	m_xMapStart = 0;
	m_yMapStart = 0;

	//加载金币
	for (int i = 0,a=45,b=154;i < 3;i++) {
		coin[i].coinpic.Load(_T("images/coin.png"));
		TransparentPNG(&coin[i].coinpic);
		coin[i].width = 50;
		coin[i].height = 80;
		coin[i].x = a;
		coin[i].y = b;
		coin[i].frame = 0;
		a += 150;

		m_score = "得分：";
		
		Score.score = 0;
		m_scores.Format(_T("%d"), Score.score);
	}

	return TRUE;
}
  //右上角字体
void CChildView::DrawString(CDC& cdc) {
	CFont font;
	font.CreatePointFont(300, L"华光标题黑_CNKI");
	cdc.SelectObject(font);
	cdc.SetBkMode(TRANSPARENT);

	CSize size1,size2;
	size1 = cdc.GetTextExtent(m_score);
	size1.cx = 500;
	size1.cy = 100;
	size2 = cdc.GetTextExtent(m_scores);
	size2.cx = 500;
	size2.cy = 100;
	CRect rect1(CPoint(920, 20), size1);
	CRect rect2(CPoint(1080, 20), size2);

	cdc.SetTextColor(RGB(52, 41, 35));
	cdc.DrawText(m_score, rect1, DT_WORDBREAK | DT_EDITCONTROL | DT_LEFT);
	cdc.DrawText(m_scores, rect2, DT_WORDBREAK | DT_EDITCONTROL | DT_LEFT);
}


//计算地图左端x开始位置
void CChildView::GetMapStartX()
{
	//如果人物不在最左边和最右边半个屏幕内时，地图的起始坐标是需要根据人物位置计算的。
	if (MyHero.x<m_mapWidth - WINDOW_WIDTH / 2 && MyHero.x>WINDOW_WIDTH / 2)
		m_xMapStart = MyHero.x - WINDOW_WIDTH / 2;
}
void CChildView::GetMapStartY()
{
	if (MyHero.y<m_mapHeight - WINDOW_HEIGHT / 2 && MyHero.y>WINDOW_HEIGHT / 2)
		m_yMapStart = MyHero.y - WINDOW_HEIGHT / 2;
}
//获取人物在屏幕上的坐标
int GetScreenX(int xHero, int mapWidth)

{
	//如果人物不在最左边和最右边半个屏幕内时，那么人物就处在屏幕中间
	if (xHero<mapWidth - WINDOW_WIDTH / 2 && xHero>WINDOW_WIDTH / 2)
		return WINDOW_WIDTH / 2;
	else if (xHero <= WINDOW_WIDTH / 2)     //在最左边半个屏幕时，人物在屏幕上的位置就是自己的x坐标了
		return xHero;
	else
		return WINDOW_WIDTH - (mapWidth - xHero);  //在最右边半个屏幕
}
int GetScreenY(int yHero, int mapHeight)

{
	//如果人物不在最左边和最右边半个屏幕内时，那么人物就处在屏幕中间
	if (yHero<mapHeight - WINDOW_HEIGHT / 2 && yHero>WINDOW_HEIGHT / 2)
		return WINDOW_HEIGHT / 2;
	else if (yHero <= WINDOW_HEIGHT / 2)     //在最左边半个屏幕时，人物在屏幕上的位置就是自己的x坐标了
		return yHero;
	else
		return WINDOW_HEIGHT - (mapHeight - yHero);  //在最右边半个屏幕
}

void CChildView::OnPaint() 
{
	
	CDC* cDC = this->GetDC();    //获得当前窗口的DC
	GetClientRect(&m_client);    //获得窗口的尺寸
	//创建缓冲DC
	m_cacheDC.CreateCompatibleDC(NULL);
	m_cacheCBitmap.CreateCompatibleBitmap(cDC, m_client.Width(), m_client.Height());
	m_cacheDC.SelectObject(&m_cacheCBitmap);
	//计算背景地图起始位置
	GetMapStartX();
	GetMapStartY();
	//贴背景
	m_bg.Draw(m_cacheDC, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, m_xMapStart, m_yMapStart, WINDOW_WIDTH, WINDOW_HEIGHT);
	//贴英雄
	MyHero.hero.Draw(m_cacheDC, GetScreenX(MyHero.x, m_mapWidth), GetScreenY(MyHero.y, m_mapHeight), 80, 130, MyHero.frame * 80, MyHero.direct * 130, 80, 130);
	//贴蘑菇
	mushroom.mushroom.Draw(m_cacheDC, mushroom.x - m_xMapStart, mushroom.y - m_yMapStart, 80, 80,mushroom.frame * 80, mushroom.direct*80, 80, 80);
	//贴硬币
	for(int i=0;i<3;i++){
		coin[i].coinpic.Draw(m_cacheDC, coin[i].x- m_xMapStart, coin[i].y- m_yMapStart, 50, 80, coin[i].frame *50, 0, 50, 80);

		DrawString(m_cacheDC);
	}
	//设置中心
	MyHero.Xcenter = MyHero.x + MyHero.width / 2;
	MyHero.Ycenter = MyHero.y + MyHero.height / 2;
	mushroom.Xcenter = mushroom.x + mushroom.width / 2;
	mushroom.Ycenter = mushroom.y + mushroom.height / 2;
	for (int i = 0;i < 3;i++) {
		coin[i].Xcenter = coin[i].x + coin[i].width / 2;
		coin[i].Ycenter = coin[i].y + coin[i].height / 2;
	}
	for (int i = 0;i < 3;i++) {
		if (coin[i].Xcenter< MyHero.Xcenter + (MyHero.width / 2 + coin[i].width / 2) &&
			coin[i].Xcenter> MyHero.Xcenter - (MyHero.width / 2 + coin[i].width / 2) &&
			coin[i].Ycenter< MyHero.Ycenter + (MyHero.height / 2 + coin[i].height / 2) &&
			coin[i].Ycenter> MyHero.Ycenter - (MyHero.height / 2 + coin[i].height / 2) && coin[i].frame != 1)
		{
			coin[i].frame = 1;
			Score.score+=100;
			m_scores.Format(_T("%d"), Score.score);
		}
	}
	if (mushroom.Xcenter< MyHero.Xcenter + (MyHero.width / 2 + mushroom.width / 2) &&
		mushroom.Xcenter> MyHero.Xcenter - (MyHero.width / 2 + mushroom.width / 2) &&
		mushroom.Ycenter< MyHero.Ycenter + (MyHero.height / 2 + mushroom.height / 2) &&
		mushroom.Ycenter> MyHero.Ycenter - (MyHero.height / 2 + mushroom.height / 2) && mushroom.direct != 1)
	{
		mushroom.direct = 1;
		Score.score += 500;
		m_scores.Format(_T("%d"), Score.score);
	}
	cDC->BitBlt(0, 0, m_client.Width(), m_client.Height(), &m_cacheDC, 0, 0, SRCCOPY);
	
	ValidateRect(&m_client);         //在绘制完图后,使窗口区有效
	m_cacheDC.DeleteDC();            //释放缓冲DC
	m_cacheCBitmap.DeleteObject();   //释放对象
	ReleaseDC(cDC);                  //释放DC 
	// 不要为绘制消息而调用 CWnd::OnPaint()
}


//是否可以通行的判断
bool CChildView::CanPass()
{
	for (int y = MyHero.y;y < MyHero.y + MyHero.height;y++)  //检测的宽度是人物的高度
	{
		if (MyHero.direct == LEFT)   //方向向左时
		{
			if (m_bgblack.GetPixel(MyHero.x +15, y) == RGB(100, 100, 100)  )
				return false;
			else if (m_bgblack.GetPixel(MyHero.x + 15, y) == RGB(200, 0, 0))
				return true;
		}
		else if (MyHero.direct == LEFTUP)   //方向向左时
		{
			if (m_bgblack.GetPixel(MyHero.x + 15, y) == RGB(100, 100, 100) )
				return false;
			else if (m_bgblack.GetPixel(MyHero.x + 15, y) == RGB(200, 0, 0))
				return true;
		}
		else if (MyHero.direct == LEFTDOWN)   //方向向左时
		{
			if (m_bgblack.GetPixel(MyHero.x + 15, y) == RGB(100, 100, 100) )
				return false;
			else if (m_bgblack.GetPixel(MyHero.x + 15, y) == RGB(200, 0, 0))
				return true;
		}
		else if (MyHero.direct == RIGHT)  //方向向右时
		{
			if (m_bgblack.GetPixel(MyHero.x + MyHero.width-15, y) == RGB(100, 100, 100))
				return false;
			else if (m_bgblack.GetPixel(MyHero.x + MyHero.width - 15, y) == RGB(200, 0, 0))
				return false;
		}
		else if (MyHero.direct == RIGHTUP)  //方向向右时
		{
			if (m_bgblack.GetPixel(MyHero.x + MyHero.width-15, y) == RGB(100, 100, 100) )
				return false;
			else if (m_bgblack.GetPixel(MyHero.x + MyHero.width - 15, y) == RGB(200, 0, 0))
				return false;
		}
		else if (MyHero.direct == RIGHTDOWN)  //方向向右时
		{
			if (m_bgblack.GetPixel(MyHero.x + MyHero.width-15, y) == RGB(100, 100, 100) )
				return false;
			else if (m_bgblack.GetPixel(MyHero.x + MyHero.width - 15, y) == RGB(200, 0, 0))
				return false;
		}
		
	}

	return true;
}
//判断是否能抓住墙体
bool CChildView::CanCatch()
{
	for (int y = MyHero.y;y < MyHero.y + MyHero.height;y++)  //检测的宽度是人物的高度
	{
		if (Direct.direct == LEFT)   //方向向左时
		{
			if (m_bgblack.GetPixel(MyHero.x +15, y) == RGB(100, 100, 0)) {
				MyHero.direct = LEFTCATCH;
				return false;
			}
		}
		
		else if (Direct.direct == RIGHT)  //方向向右时
		{
			if (m_bgblack.GetPixel(MyHero.x + MyHero.width-15, y) == RGB(100, 100, 0)) {
				MyHero.direct = RIGHTCATCH;
				return false;
			}
		}

	}

	return true;
}
//判断是否在能抓住的墙体旁边
bool CChildView::CanCatchSide()
{
	for (int y = MyHero.y;y < MyHero.y + MyHero.height;y++)  //检测的宽度是人物的高度
	{
		if (Direct.direct == RIGHT)   
		{
			if (m_bgblack.GetPixel(MyHero.x +5, y) == RGB(100, 100, 0)) {

				return true;
			}
		}

		else if (Direct.direct == LEFT)  
		{
			if (m_bgblack.GetPixel(MyHero.x + MyHero.width-5, y) == RGB(100, 100, 0)) {

				return true;
			}
		}

	}

	return false;
}
//判断是否能继续向上跳跃
bool CChildView::CanUp()
{
		for (int x = MyHero.x + 30;x < MyHero.x + MyHero.width - 30;x++)  //检测的宽度是人物的高度
		{
			if (MyHero.direct == LEFTUP)   //方向向左时
			{
				if (m_bgblack.GetPixel(x, MyHero.y ) == RGB(100, 100, 100)) {
					return false;
				}//遇到黑色像素返回false
			}
			else if (MyHero.direct == RIGHTUP)  //方向向右时
			{
				if (m_bgblack.GetPixel(x, MyHero.y) == RGB(100, 100, 100)) {
					return false;
				}//遇到黑色像素返回false
			}
		}
	return true;
}

bool CChildView::CanBounce()
{
	if (MyHero.yMove >= 0)
		for (int x = MyHero.x + 30;x < MyHero.x + MyHero.width - 30;x++)  //检测宽度
		{
			if (MyHero.direct == LEFTDOWN||LEFTSTAND)   //方向向左时
			{
				if (m_bgblack.GetPixel(x, MyHero.y + MyHero.height) == RGB(200, 200, 0)) {
					return true;
				}
			}
			else if (MyHero.direct == RIGHTDOWN||RIGHTSTAND)  //方向向右时
			{
				if (m_bgblack.GetPixel(x, MyHero.y + MyHero.height) == RGB(200, 200, 0)) {
					return true;
				}
			}
		}
	return false;
}
//是否可以下落的判断
bool CChildView::CanDrop()
{
	if(MyHero.yMove>=0)
	for (int x = MyHero.x+30;x < MyHero.x + MyHero.width-30;x++)  //检测宽度
	{
		if (MyHero.direct == LEFTSTAND || LEFT ||LEFTDOWN)   //方向向左时
		{
			if (m_bgblack.GetPixel(x, MyHero.y + MyHero.height) == RGB(0, 0, 0)) {
				return false;
			}//遇到黑色像素返回false
		}
		else if (MyHero.direct == RIGHT || RIGHTSTAND||RIGHTDOWN)  //方向向右时
		{
			if (m_bgblack.GetPixel(x, MyHero.y + MyHero.height) == RGB(0, 0, 0)) {
				return false;
			}//遇到黑色像素返回false
		}	
	}

	return true;
}

//是否可以跳跃的判断
bool CChildView::CanJump()
{
	for (int x = MyHero.x+30;x < MyHero.x + MyHero.width-30;x++)  //检测的宽度是人物的宽度
	{
		if (MyHero.direct == LEFTSTAND || LEFT)   //方向向左时
		{
			if (m_bgblack.GetPixel(x, MyHero.y + MyHero.height ) == RGB(0, 0, 0)|| m_bgblack.GetPixel(x, MyHero.y + MyHero.height) == RGB(200, 200, 0))
				return true;
		}
		else if (MyHero.direct == RIGHT || RIGHTSTAND)  //方向向右时
		{
			if (m_bgblack.GetPixel(x, MyHero.y + MyHero.height ) == RGB(0, 0, 0)|| m_bgblack.GetPixel(x, MyHero.y + MyHero.height) == RGB(200, 200, 0))
				return true;
		}
	}

	return false;
}

//跳跃
void CChildView::JumpHero()
{
	if (CanCatch()) {
		if ((MyHero.direct == LEFTSTAND && MyHero.yMove < 0) || (MyHero.direct == LEFT && MyHero.yMove < 0) || (MyHero.direct == LEFTDOWN && MyHero.yMove < 0))
			MyHero.direct = LEFTUP;
		else if ((MyHero.direct == RIGHTSTAND && MyHero.yMove < 0) || (MyHero.direct == RIGHT && MyHero.yMove < 0) || (MyHero.direct == RIGHTDOWN && MyHero.yMove < 0))
			MyHero.direct = RIGHTUP;
	}
		if (CanPass()&&CanUp()) {
			if (Direct.direct == RIGHT) {
				MyHero.x += MyHero.v0;
				MyHero.yMove = MyHero.yMove + MyHero.gravity;
				MyHero.y += MyHero.yMove;
			}
			else if (Direct.direct == LEFT) {
				MyHero.x -= MyHero.v0;
				MyHero.yMove = MyHero.yMove + MyHero.gravity;
				MyHero.y += MyHero.yMove;
			}
			else {
				MyHero.yMove = MyHero.yMove + MyHero.gravity;
				MyHero.y += MyHero.yMove;
			}
		}
			else {
			MyHero.yMove = MyHero.yMove + MyHero.gravity;
			MyHero.y += MyHero.yMove;
			}
		if (CanCatch()) {
			if ((MyHero.direct == LEFTUP && MyHero.yMove > 0) || (MyHero.direct == LEFT && MyHero.yMove > 0) || (MyHero.direct == LEFTSTAND && MyHero.yMove > 0))
				MyHero.direct = LEFTDOWN;
			else if (MyHero.direct == RIGHTUP && MyHero.yMove > 0 || (MyHero.direct == RIGHT && MyHero.yMove > 0) || (MyHero.direct == RIGHTSTAND && MyHero.yMove > 0))
				MyHero.direct = RIGHTDOWN;
		}
	    
}
//按键响应函数
void CChildView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	
	//nChar表示按下的键值
	switch (nChar)
	{
	case 'd':         
	case 'D':
		Direct.direct = RIGHT;
		if ((MyHero.yMove == 0)&& Direct.direct == RIGHT)
			MyHero.direct = RIGHT;
		else if ((MyHero.yMove > 0)&&CanCatch())
			MyHero.direct = RIGHTDOWN;
		else if ((MyHero.yMove < 0)&& CanCatch())
			MyHero.direct = RIGHTUP;
		
		break;
	case 'a':
	case 'A':
		Direct.direct = LEFT;
		if ((MyHero.yMove == 0) && Direct.direct == LEFT)
			MyHero.direct = LEFT;
		else if ((MyHero.yMove > 0)&& CanCatch())
			MyHero.direct = LEFTDOWN;
		else if ((MyHero.yMove < 0)&&CanCatch())
			MyHero.direct = LEFTUP;
			
		break;
	case ' ':
		if (CanJump()) {
			MyHero.yMove	= -18;
			
		}
		if (CanCatchSide()) {
			MyHero.yMove = -18;
			
		}
			break;	
	}
}


//鼠标左键单击响应函数
void CChildView::OnLButtonDown(UINT nFlags, CPoint point)
{
	

}


void CChildView::OnTimer(UINT_PTR nIDEvent)
{
	
	switch (nIDEvent)
	{
	case TIMER_PAINT:OnPaint();break;  //若是重绘定时器，就执行OnPaint函数
	case TIMER_HEROMOVE:               //控制人物移动的定时器
	{
		
		MyHero.frame++;              //每次到了间隔时间就将图片换为下一帧
		if (MyHero.frame == 12)          //到最后了再重头开始
			MyHero.frame = 0;
		mushroom.frame++;
		if (mushroom.frame == 3)          //到最后了再重头开始
			mushroom.frame = 0;


	}
	case TIMER_HEROJUMP:               
	{
		
		if (CanDrop()&&CanCatch() ) {
			if (!CanUp()) {
				MyHero.yMove = 0;
			}
			if (!CanCatch())
				MyHero.yMove = -18;
			else if (CanBounce())
				MyHero.yMove = -MyHero.yMove;
			JumpHero();
		}
		if (!CanDrop()) {
			if (MyHero.direct == RIGHTDOWN)
				MyHero.direct = RIGHTSTAND;
			else if (MyHero.direct == LEFTDOWN)
				MyHero.direct = LEFTSTAND;
			if (CanPass()&&CanUp()) {
				if (Direct.direct == RIGHT) {
					MyHero.direct = RIGHT;
					MyHero.x += MyHero.v0;
				}
				else if (Direct.direct == LEFT) {
					MyHero.direct = LEFT;
					MyHero.x -= MyHero.v0;
				}
			}
			MyHero.yMove = 0;
		}
	}
	
	break;
	}
}


int CChildView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  在此添加您专用的创建代码

	//创建一个10毫秒产生一次消息的定时器k
	SetTimer(TIMER_PAINT, 10, NULL);

	//创建人物动画定时器
	SetTimer(TIMER_HEROJUMP, 33, NULL);
	SetTimer(TIMER_HEROMOVE, 70, NULL);
	
	return 0;
}


void CChildView::OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	//nChar表示按下的键值
	switch (nChar)
	{
	case 'd':         //游戏中按下的键当然应该不区分大小写了
	case 'D':
		Direct.direct = 10;
		MyHero.direct = RIGHTSTAND;
		break;
	case 'a':
	case 'A':
		Direct.direct = 10;
		MyHero.direct = LEFTSTAND;
		break;
	
	}
}
