#ifndef GAMECONFIG_H
#define GAMECONFIG_H

#include <QtGlobal>

// ============================================================
// 全部魔法数集中在这里。改数值只改本文件，不得在别处写死数字。
// 由 OOP 架构师维护；其他角色只能读取 Cfg::xxx。
//
// 单位约定：
//   - 位置：像素（px），场景 400×600，左上角为原点
//   - 速度：px/s
//   - 加速度：px/s²
//   - 时间：秒（qreal），定时器周期除外
// ============================================================
namespace Cfg {

// ---------- 场景与主循环 ----------
const int    kSceneW   = 400;
const int    kSceneH   = 600;
const int    kTickMs   = 16;        // 主循环周期 ≈ 62.5 FPS
const int    kGroundY  = 560;       // 地面线：y > 560 判负
const qreal  kStartX   = 100.0;
const qreal  kStartY   = 300.0;
const int    kBirdSize = 40;

// ---------- HUD ----------
const qreal  kHudScoreX      = 10.0;
const qreal  kHudScoreY      = 10.0;
const int    kHudScoreFont   = 20;
const qreal  kHudInfoX       = 10.0;
const qreal  kHudInfoY       = 40.0;
const int    kHudInfoFont    = 14;

// ---------- 绘制层级 ----------
const qreal  kZPipe          = 1.0;
const qreal  kZBird          = 2.0;
const qreal  kZReward        = 3.0;
const qreal  kZHud           = 10.0;

// ---------- 物理 ----------
// 与基线 50 fps 下「每帧 0.5 px、起跳 -10 px」等价：
//   g = 0.5 × 50² = 1250 px/s²，lift = -10 × 50 = -500 px/s
const qreal  kGravity    = 1250.0;  // 重力加速度 px/s²
const qreal  kLift       = -500.0;  // 起跳初速度 px/s
const qreal  kMaxFallV   = 900.0;   // 下落速度上限（防穿模）

// ---------- 管道与难度 ----------
const int    kLevelCount   = 3;
const int    kDifficultyStep = 3;   // 每 3 分提一档（3 分、6 分）
const int    kPipeGap[3]   = {220, 200, 180};   // 上下管间隙（v0.6：放宽，更容易通过）
const int    kPipeSpeed[3] = {250, 300, 350};   // 水平速度 px/s
const qreal  kPipeSpacing  = 320.0; // 相邻管道水平间距（v0.6：加大，给玩家更多调整时间；生成线 = 400-320 = 80）
const int    kPipeWidth    = 50;
const int    kTopMin       = 100;   // 上管高度随机范围
const int    kTopMax       = 250;
const qreal  kOffScreenX   = -60.0; // 管道/奖励球移出此线即可回收
const int    kMaxGapDelta  = 70;    // 相邻两根管道的上管高度差上限（v0.5 难度优化）

// ---------- 经济 ----------
const int    kStartCoins   = 0;     // 初始金币（2026-12-28 按测试反馈：新档从 0 金币开始）
const int    kComboStart   = 6;     // 第 6 根起每根 2 币（连过 5 根之后）
const int    kShieldPrice  = 8;
const int    kSlowPrice    = 5;
const int    kMaxStock     = 3;     // 每种道具库存上限
const int    kRewardEvery  = 5;     // 每通过 5 根生成一个奖励球（v0.5：更容易捡到）
const int    kMaxCoins     = 99999;

// ---------- 过管计分与奖励球 ----------
const int    kScorePerPass = 1;
const int    kCoinPerPass  = 1;
const int    kComboCoin    = 2;     // 连击达标后每根管道金币
const int    kRewardMinY   = 200;   // 奖励球生成 Y 下限（v0.5 收窄到小鸟常见高度）
const int    kRewardMaxY   = 400;   // 奖励球生成 Y 上限

// ---------- 道具效果 ----------
const qreal  kSlowSeconds        = 3.0;   // 缓降持续时间
const qreal  kSlowGravityScale   = 0.5;   // 旧：缓降重力倍率（保留兼容，v0.5 起不再用于物理）
const qreal  kSlowTimeScale      = 0.5;   // v0.5：缓降 = 世界慢动作倍率（全部元素减速）
const qreal  kSlowWarnSeconds    = 0.6;   // v0.6：缓降结束前多久开始闪鸟提示
const qreal  kSlowBlinkPeriod    = 0.2;   // v0.6：闪鸟周期（亮 0.1s / 暗 0.1s，共 3 下）
const qreal  kShieldInvincible   = 0.5;   // 护盾触发后的无敌时间

// ---------- 输入 ----------
const int    kRestartDelayMs = 300; // 结束面板出现后忽略重开输入的时间

// ---------- 存档 ----------
const int    kSchemaVersion  = 2;
const int    kLegacySchemaVersion = 1;
const int    kTopCapacity    = 10;  // 排行榜容量
const int    kHistoryCapacity = 5;  // 历史得分容量

// ---------- 设置默认值 ----------
const int    kDefaultBgmVolume = 70;
const int    kDefaultSeVolume  = 60;
const int    kDefaultStartDifficulty = 0;
const int    kVolumeMin = 0;
const int    kVolumeMax = 100;

// ---------- 时长 ----------
const qreal  kBgmFadeSeconds = 0.3; // BGM 切换淡入淡出
const qreal  kAnimFrameSeconds = 0.12; // 小鸟扇动动画帧间隔

} // namespace Cfg

#endif // GAMECONFIG_H
