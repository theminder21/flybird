#ifndef PIPE_H
#define PIPE_H

#include <QGraphicsItemGroup>
#include <QGraphicsPixmapItem>
#include <QPainterPath>

// ============================================================
// 一组上下管道：几何形状、移动与「是否已通过」标记。
// 由桌面开发 A 实现（在基线 pipe.cpp 上升级）。
// gap / speed 由 PipeSpawner 传入，不再写死在构造函数里。
// ============================================================
class Pipe : public QGraphicsItemGroup
{
public:
    Pipe(int gap, int speed, int topHeight = -1);   // topHeight<0 时随机

    void movePipe(qreal dt);            // x -= speed * dt
    QRectF       boundingRect() const override;
    QPainterPath shape() const override;

    bool isPassed;                      // 已计分标记，由 Game 维护

    int   gap() const;
    int   speed() const;
    qreal rightEdge() const;            // x() + 管道宽度（宽度取 boundingRect().width()）
    bool  passedBy(qreal birdX) const;  // rightEdge() < birdX 且 !isPassed 时为真

private:
    QGraphicsPixmapItem* topPipe;
    QGraphicsPixmapItem* bottomPipe;
    int mSpeed;
    int mGap;
    int mTopHeight;
    int mBottomHeight;
};

#endif // PIPE_H
