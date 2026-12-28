// ============================================================
// pipe.cpp —— 一组上下管道
// 职责：管道的几何形状（上下两段）、按 dt 移动、已通过标记与右边界判断。
// 依赖：pipe.h、gameconfig.h（Cfg:: 常量）。
// 需求：FR-06 / FR-09（管道与碰撞、生成与难度）。
// 说明：gap / speed 由 PipeSpawner 传入；贴图在构造时一次性缩放。
// ============================================================

#include "pipe.h"
#include "gameconfig.h"
#include <QRandomGenerator>
#include <QTransform>

Pipe::Pipe(int gap, int speed, int topHeight)
    : isPassed(false)
    , topPipe(nullptr)
    , bottomPipe(nullptr)
    , mSpeed(speed)
    , mGap(gap)
    , mTopHeight(0)
    , mBottomHeight(0)
{
    // 上管高度：优先用 PipeSpawner 传入的值（相邻管道高度差受限），否则随机
    mTopHeight = (topHeight >= 0)
        ? topHeight
        : QRandomGenerator::global()->bounded(Cfg::kTopMin, Cfg::kTopMax);
    mBottomHeight = Cfg::kSceneH - mTopHeight - mGap;

    // 下管道：正常朝向，缩放到固定宽度
    bottomPipe = new QGraphicsPixmapItem(
        QPixmap(":/assets/images/pipe-green.png")
            .scaled(Cfg::kPipeWidth, mBottomHeight, Qt::IgnoreAspectRatio));

    // 上管道：源图绕中心旋转 180° 后再缩放（开口向下）
    QPixmap topSource(":/assets/images/pipe-green.png");
    QTransform transform;
    transform.translate(topSource.width() / 2.0, topSource.height() / 2.0);
    transform.rotate(180);
    transform.translate(-topSource.width() / 2.0, -topSource.height() / 2.0);
    QPixmap topRotated = topSource.transformed(transform);
    topPipe = new QGraphicsPixmapItem(
        topRotated.scaled(Cfg::kPipeWidth, mTopHeight, Qt::IgnoreAspectRatio));

    addToGroup(topPipe);
    addToGroup(bottomPipe);

    // 组内坐标：上管在 (0,0)，下管在间隙下方
    topPipe->setPos(0, 0);
    bottomPipe->setPos(0, mTopHeight + mGap);

    // 整组放到场景右缘
    setPos(Cfg::kSceneW, 0);
}

void Pipe::movePipe(qreal dt)
{
    setX(x() - mSpeed * dt);
}

QRectF Pipe::boundingRect() const
{
    QRectF topRect = topPipe->boundingRect().translated(topPipe->pos());
    QRectF bottomRect = bottomPipe->boundingRect().translated(bottomPipe->pos());
    return topRect.united(bottomRect);
}

QPainterPath Pipe::shape() const
{
    QPainterPath path;
    path.addRect(topPipe->boundingRect().translated(topPipe->pos()));
    path.addRect(bottomPipe->boundingRect().translated(bottomPipe->pos()));
    return path;
}

int Pipe::gap() const
{
    return mGap;
}

int Pipe::speed() const
{
    return mSpeed;
}

qreal Pipe::rightEdge() const
{
    return x() + boundingRect().width();
}

bool Pipe::passedBy(qreal birdX) const
{
    return !isPassed && rightEdge() < birdX;
}
