// ============================================================
// pipespawner.cpp —— 管道生成时机与难度档位
// 职责：维护难度档位（0..2），判断是否生成新管道，按当前档位创建管道。
// 依赖：pipespawner.h、pipe.h、gameconfig.h（Cfg:: 常量）。
// 需求：FR-09（管道生成与难度曲线）。
// ============================================================

#include "pipespawner.h"
#include "gameconfig.h"
#include <QRandomGenerator>
#include <QtGlobal>

PipeSpawner::PipeSpawner()
    : mLevel(0)
    , mStartLevel(0)
    , mLastTop(-1)
{
}

void PipeSpawner::reset()
{
    mLevel = mStartLevel;
    mLastTop = -1;
}

void PipeSpawner::setStartLevel(int level)
{
    // 越界按 0 处理（与 headers/pipespawner.h 注释一致）
    mStartLevel = (level >= 0 && level <= 2) ? level : 0;
}

void PipeSpawner::notifyScore(int score)
{
    // 每 kDifficultyStep(3) 分升一档，上限 2 档
    int lv = mStartLevel + score / Cfg::kDifficultyStep;
    mLevel = (lv > 2) ? 2 : lv;
}

int PipeSpawner::level() const
{
    return mLevel;
}

int PipeSpawner::gap() const
{
    return Cfg::kPipeGap[mLevel];
}

int PipeSpawner::speed() const
{
    return Cfg::kPipeSpeed[mLevel];
}

bool PipeSpawner::shouldSpawn(qreal lastPipeX) const
{
    return lastPipeX < Cfg::kSceneW - Cfg::kPipeSpacing;
}

Pipe* PipeSpawner::createPipe()
{
    // v0.5 难度优化：相邻两根管道的上管高度差不超过 kMaxGapDelta，
    // 保证连续两个间隙之间的高度变化在小鸟可控范围内（不会出现“够不着”的落差）。
    int top;
    if (mLastTop < 0) {
        top = QRandomGenerator::global()->bounded(Cfg::kTopMin, Cfg::kTopMax);
    } else {
        const int lo = qBound(Cfg::kTopMin, mLastTop - Cfg::kMaxGapDelta, Cfg::kTopMax - 1);
        const int hi = qBound(Cfg::kTopMin, mLastTop + Cfg::kMaxGapDelta, Cfg::kTopMax - 1);
        top = QRandomGenerator::global()->bounded(lo, hi + 1);
    }
    mLastTop = top;
    return new Pipe(gap(), speed(), top);
}
