#ifndef GAMESTATE_H
#define GAMESTATE_H

// ============================================================
// 游戏五态 —— 由 OOP 架构师维护，其他角色只读，不得改动枚举值
// 状态迁移规则与输入矩阵见《00_通用约定与接口契约.md》第 4.2 节
// ============================================================
enum class GameState {
    Init = 0,      // 初始界面（启动后停留，不自动开始）
    Playing = 1,   // 进行中
    Paused = 2,    // 暂停（面板：继续 / 重开 / 返回主菜单）
    GameOver = 3,  // 结束（面板：本局分 / 最高分 / 名次 / 重开）
    Shop = 4       // 商店（初始界面进入）
};

inline const char* gameStateName(GameState s)
{
    switch (s) {
    case GameState::Init:     return "Init";
    case GameState::Playing:  return "Playing";
    case GameState::Paused:   return "Paused";
    case GameState::GameOver: return "GameOver";
    case GameState::Shop:     return "Shop";
    }
    return "Unknown";
}

#endif // GAMESTATE_H
