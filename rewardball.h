#ifndef REWARDBALL_H
#define REWARDBALL_H

#include <QGraphicsPixmapItem>

// ============================================================
// 奖励球（UC-016）：每通过 10 根管道生成一个，碰到即获得一个随机道具。
// 由桌面开发 A 实现。
// ============================================================
class RewardBall : public QGraphicsPixmapItem
{
public:
    RewardBall();

    void move(qreal dt, qreal speed);  // x -= speed * dt
    bool isOffScreen() const;          // x < Cfg::kOffScreenX

    int  itemType() const;             // 发放的道具类型（ItemShield / ItemSlow），构造时随机决定

private:
    int mType;
};

#endif // REWARDBALL_H
