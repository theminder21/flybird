// ============================================================
// bird.cpp —— 小鸟
// 职责：位置、速度、按 dt 积分（重力/起跳/下落限速）与三帧扇动动画。
// 依赖：bird.h、gameconfig.h（Cfg:: 常量）。
// 需求：FR-06 / FR-07 / FR-08 / FR-19。
// 说明：越界不在此处夹取，由 outOfBounds() 报告，Game 判负。
// ============================================================

#include "bird.h"
#include "gameconfig.h"
#include <QGraphicsScene>

Bird::Bird()
    : mVelocity(0.0)
    , mGravity(Cfg::kGravity)
    , mLift(Cfg::kLift)
    , mFrame(1)          // 初始为中扇帧
    , mAnimDir(1)        // 初始向下扇动
    , mAnimTimer(0.0)
{
    // 三张贴图在构造时一次性缩放到 40×40 并缓存，避免每帧重建 QPixmap
    mPixUp   = QPixmap(":/assets/images/bluebird-upflap.png")
                   .scaled(Cfg::kBirdSize, Cfg::kBirdSize, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    mPixMid  = QPixmap(":/assets/images/bluebird-midflap.png")
                   .scaled(Cfg::kBirdSize, Cfg::kBirdSize, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    mPixDown = QPixmap(":/assets/images/bluebird-downflap.png")
                   .scaled(Cfg::kBirdSize, Cfg::kBirdSize, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);

    setPixmap(mPixMid);
    setPos(Cfg::kStartX, Cfg::kStartY);
}

void Bird::flap()
{
    mVelocity = mLift;
    setFrame(0);         // 起跳立刻切到上扇帧
}

void Bird::updatePosition(qreal dt, qreal gravityScale)
{
    // 物理积分（不夹取 y，越界由 outOfBounds() 报告）
    mVelocity += mGravity * gravityScale * dt;
    if (mVelocity > Cfg::kMaxFallV) {
        mVelocity = Cfg::kMaxFallV;
    }
    setY(y() + mVelocity * dt);

    // 动画推进：每 kAnimFrameSeconds 切一帧
    mAnimTimer += dt;
    while (mAnimTimer >= Cfg::kAnimFrameSeconds) {
        mAnimTimer -= Cfg::kAnimFrameSeconds;
        advanceFrame();
    }
}

void Bird::reset()
{
    setPos(Cfg::kStartX, Cfg::kStartY);
    mVelocity = 0.0;
    mAnimTimer = 0.0;
    setFrame(1);         // 回到中扇帧
}

QRectF Bird::sceneBox() const
{
    return mapRectToScene(boundingRect());
}

bool Bird::outOfBounds() const
{
    return y() < 0.0 || y() > Cfg::kGroundY;
}

qreal Bird::velocity() const
{
    return mVelocity;
}

void Bird::setFrame(int frame)
{
    mFrame = frame;
    switch (frame) {
    case 0:  setPixmap(mPixUp);   break;
    case 2:  setPixmap(mPixDown); break;
    case 1:
    default: setPixmap(mPixMid);  break;
    }
}

void Bird::advanceFrame()
{
    // 帧序：上(0)→中(1)→下(2)→中(1)→上(0)… 往返
    if (mFrame == 0) {
        setFrame(1);
        mAnimDir = 1;    // 接下来 1 -> 2
    } else if (mFrame == 2) {
        setFrame(1);
        mAnimDir = -1;   // 接下来 1 -> 0
    } else {
        setFrame(mAnimDir > 0 ? 2 : 0);
    }
}
