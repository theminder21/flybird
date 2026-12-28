#ifndef SCOREBOARD_H
#define SCOREBOARD_H

#include <QString>
#include <QVector>

// ============================================================
// 存档与数据层（唯一负责读写 profile.json 的类）
// 由 OOP 架构师实现；其他角色只能调用本头文件中的方法。
// 存档路径：%APPDATA%\FlyBird\profile.json
// 字段与回退规则见《00_通用约定与接口契约.md》第 5 节
// ============================================================

struct ScoreEntry {
    int     score;
    QString date;   // ISO 8601，例如 "2026-12-23T15:04:12"
};

class ScoreBoard
{
public:
    ScoreBoard();

    // ---------- 文件 ----------
    static QString profilePath();   // 返回 %APPDATA%\FlyBird\profile.json
    void  load();                   // 缺失/坏档/字段非法 → 按字段回退默认值，不抛异常
    bool  save() const;             // 先写 profile.json.tmp 再替换；失败返回 false，不抛异常

    // ---------- 只读数据 ----------
    int                  highScore() const;
    int                  coins() const;
    int                  itemCount(int itemType) const;   // 0=护盾 1=缓降
    QVector<ScoreEntry>  top10() const;                   // 降序；并列先到先排
    QVector<ScoreEntry>  history() const;                 // 最近 5 局，最新在前

    // ---------- 修改 ----------
    void addCoins(int delta);                             // 钳制在 [0, Cfg::kMaxCoins]
    void addItem(int itemType, int delta);                // 钳制在 [0, Cfg::kMaxStock]
    bool buyItem(int itemType);                           // 余额足够且库存未满才成功
    bool useItem(int itemType);                           // 库存 > 0 则减 1 并返回 true
    static int itemPrice(int itemType);                   // 护盾 8 / 缓降 5
    int  submitScore(int score);                          // 写入 top10 与 history，返回本局名次(1..10)，未入榜返回 0
    int  lastRankDelta() const;                           // 本次提交带来的名次变化：正数=上升，0=不变/未入榜

    // ---------- 设置 ----------
    int     bgmVolume() const;                            // 0..100
    int     seVolume() const;                             // 0..100
    bool    muted() const;
    QString language() const;                             // "zh_CN" 或 "en_US"
    int     startDifficulty() const;                      // 0..2
    void    setVolume(int bgm, int se);
    void    setMuted(bool muted);
    void    setLanguage(const QString& lang);
    void    setStartDifficulty(int level);

private:
    void setDefaults();

    int mHighScore;
    int mCoins;
    int mShield;
    int mSlow;
    QVector<ScoreEntry> mTop;
    QVector<ScoreEntry> mHistory;
    int mBgmVolume;
    int mSeVolume;
    bool mMuted;
    QString mLanguage;
    int mStartDifficulty;
    int mLastRankDelta;
};

#endif // SCOREBOARD_H
