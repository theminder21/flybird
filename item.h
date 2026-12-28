#ifndef ITEM_H
#define ITEM_H

#include <QtGlobal>

// ============================================================
// 道具（护盾 / 缓降）本局的生效状态。
// 库存数量保存在 ScoreBoard 里；本类只负责「本局效果是否生效」。
// 护盾是被动触发：撞管瞬间 Game 扣库存、开启 0.5 s 无敌。
// 由桌面开发 A 实现。
// ============================================================

enum ItemType {
    ItemShield = 0,   // 护盾：抵挡一次碰撞 + 0.5 s 无敌
    ItemSlow   = 1    // 缓降：按 Shift 使用，3 s 内重力减半
};

class Item
{
public:
    Item();

    static int price(ItemType type);   // 返回 Cfg::kShieldPrice / Cfg::kSlowPrice
    static int maxStock();             // 返回 Cfg::kMaxStock

    void reset();                      // 清空本局效果（新一局 / 重开时调用）

    void activateSlow();               // 开始 3 s 缓降计时
    void startInvincible();            // 开始 0.5 s 无敌计时
    void tick(qreal dt);               // 推进两个计时器

    bool  isSlowActive() const;
    qreal slowRemaining() const;            // v0.6：缓降剩余秒数（用于结束前闪烁提示）        // 缓降剩余时间 > 0
    bool  isInvincible() const;        // 无敌剩余时间 > 0
    qreal gravityScale() const;        // 缓降生效返回 0.5，否则 1.0

private:
    qreal mSlowRemain;
    qreal mInvincibleRemain;
};

#endif // ITEM_H
