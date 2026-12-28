// ============================================================
// rewardball.cpp —— 奖励球
// 职责：奖励球实体，构造时随机决定道具类型，按速度左移，越界回收。
// 依赖：rewardball.h、gameconfig.h（Cfg:: 常量）。
// 需求：UC-016（每通过 10 根管道生成一个奖励球）。
// ============================================================

#include "rewardball.h"
#include "gameconfig.h"
#include <QRandomGenerator>

RewardBall::RewardBall()
    : mType(QRandomGenerator::global()->bounded(2)) // 0=护盾(ItemShield) 1=缓降(ItemSlow)
{
    setPixmap(QPixmap(":/assets/images/rewardball.png")
                  .scaled(32, 32, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));   // v0.5：从 24 放大到 32，更好点中
    // 生成位置：x = 场景右缘；y 在 120..479 之间随机（任务书给定范围，未提供 Cfg 常量）
    setPos(Cfg::kSceneW, Cfg::kRewardMinY
              + QRandomGenerator::global()->bounded(Cfg::kRewardMaxY - Cfg::kRewardMinY));
}

void RewardBall::move(qreal dt, qreal speed)
{
    setX(x() - speed * dt);
}

bool RewardBall::isOffScreen() const
{
    return x() < Cfg::kOffScreenX;
}

int RewardBall::itemType() const
{
    return mType;
}
