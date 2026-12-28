#ifndef PIPESPAWNER_H
#define PIPESPAWNER_H

#include <QtGlobal>
#include "pipe.h"

// ============================================================
// 管道生成时机与难度档位（FR-09）。
// 由桌面开发 A 实现。
// 维护：当前档位（0..2）、间距 260 px；每 3 分提一档，上限三档。
// ============================================================
class PipeSpawner
{
public:
    PipeSpawner();

    void reset();                        // 回到起始档位（使用 setStartLevel 设定的值）
    void setStartLevel(int level);       // 0..2，来自设置；越界按 0 处理
    void notifyScore(int score);         // 每得一分调用一次，内部换算档位

    int  level() const;                  // 当前档位 0..2
    int  gap() const;                    // Cfg::kPipeGap[level]
    int  speed() const;                  // Cfg::kPipeSpeed[level]

    bool shouldSpawn(qreal lastPipeX) const; // 末根管道 x < kSceneW - kPipeSpacing 时返回 true
    Pipe* createPipe();                      // 用当前档位参数 new 一根管道（x=400）；限制与上一根的落差

private:
    int mLevel;
    int mStartLevel;
    int mLastTop;                          // 上一根管道的上管高度，-1 表示无
};

#endif // PIPESPAWNER_H
