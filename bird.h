#ifndef BIRD_H
#define BIRD_H

#include <QGraphicsPixmapItem>
#include <QPixmap>

// ============================================================
// 小鸟：位置、速度、贴图与动画。
// 由桌面开发 A 实现（在基线 bird.cpp 上升级，删除 brid.cpp）。
// 注：为缓存三帧贴图与扇动方向，补充了私有成员，未改动公有签名。
// ============================================================
class Bird : public QGraphicsPixmapItem
{
public:
    Bird();

    void flap();                                        // 起跳：velocity = lift，切上扇帧
    void updatePosition(qreal dt, qreal gravityScale = 1.0); // 按固定步长积分 + 动画推进
    void reset();                                       // 回到 (100, 300)、速度 0、中扇帧

    QRectF sceneBox() const;    // 场景坐标下的碰撞盒（40×40）
    bool   outOfBounds() const; // y < 0 或 y > Cfg::kGroundY
    qreal  velocity() const;

private:
    void  setFrame(int frame);  // 0=上扇 1=中扇 2=下扇
    void  advanceFrame();       // 扇动动画切到下一帧（0→1→2→1→0… 往返）
    qreal mVelocity;
    qreal mGravity;
    qreal mLift;
    int   mFrame;
    int   mAnimDir;             // 扇动方向：+1 向下、-1 向上
    qreal mAnimTimer;
    QPixmap mPixUp;             // 缓存的上扇帧（构造时缩放好）
    QPixmap mPixMid;            // 缓存的中扇帧
    QPixmap mPixDown;           // 缓存的下扇帧
};

#endif // BIRD_H
