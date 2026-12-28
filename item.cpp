// ============================================================
// item.cpp —— 道具（护盾 / 缓降）本局生效状态
// 职责：维护缓降与无敌两个计时器，供 Game 查询效果与重力倍率。
// 依赖：item.h、gameconfig.h（Cfg:: 常量）。
// 需求：FR-21（护盾与缓降道具）。
// 说明：库存数量由 ScoreBoard 维护，本类只负责「本局效果是否生效」。
// ============================================================

#include "item.h"
#include "gameconfig.h"

Item::Item()
    : mSlowRemain(0.0)
    , mInvincibleRemain(0.0)
{
}

int Item::price(ItemType type)
{
    return (type == ItemShield) ? Cfg::kShieldPrice : Cfg::kSlowPrice;
}

int Item::maxStock()
{
    return Cfg::kMaxStock;
}

void Item::reset()
{
    mSlowRemain = 0.0;
    mInvincibleRemain = 0.0;
}

void Item::activateSlow()
{
    mSlowRemain = Cfg::kSlowSeconds;
}

void Item::startInvincible()
{
    mInvincibleRemain = Cfg::kShieldInvincible;
}

void Item::tick(qreal dt)
{
    mSlowRemain -= dt;
    if (mSlowRemain < 0.0) {
        mSlowRemain = 0.0;
    }

    mInvincibleRemain -= dt;
    if (mInvincibleRemain < 0.0) {
        mInvincibleRemain = 0.0;
    }
}

bool Item::isSlowActive() const
{
    return mSlowRemain > 0.0;
}

qreal Item::slowRemaining() const
{
    return mSlowRemain;
}

bool Item::isInvincible() const
{
    return mInvincibleRemain > 0.0;
}

qreal Item::gravityScale() const
{
    return isSlowActive() ? Cfg::kSlowGravityScale : 1.0;
}
