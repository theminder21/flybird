#ifndef GAME_H
#define GAME_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsTextItem>
#include <QTimer>
#include <QList>
#include <QElapsedTimer>

#include "bird.h"
#include "pipe.h"
#include "pipespawner.h"
#include "rewardball.h"
#include "item.h"
#include "gamestate.h"
#include "scoreboard.h"
#include "gameconfig.h"

class QKeyEvent;
class QMouseEvent;
class QCloseEvent;
class QTranslator;
class AudioManager;
class UiPanel;
class StartPanel;
class GameOverPanel;
class PausePanel;
class ShopPanel;
class RankPanel;
class HelpPanel;
class SettingsPanel;

// ============================================================
// Game：协调者。持有场景、主循环、状态机与各模块；所有输入在这里分发。
// 由 OOP 架构师实现。
// 公有接口与 signals 已冻结；私有成员/方法可按需增删。
// ============================================================
class Game : public QGraphicsView
{
    Q_OBJECT
public:
    explicit Game(QWidget* parent = nullptr);
    GameState state() const;                 // 当前状态

public slots:
    void setState(GameState next);           // 唯一的状态入口（非法迁移拒绝并 qDebug 记录）

protected:
    void keyPressEvent(QKeyEvent* event) override;    // 输入矩阵见契约第 4.2 节
    void mousePressEvent(QMouseEvent* event) override;// 左键等效空格
    void closeEvent(QCloseEvent* event) override;     // 写档后退出
    bool eventFilter(QObject* watched, QEvent* event) override; // 面板空白处左键=主操作（BUG-03）

private slots:
    void gameLoop();
    void onStart();
    void onResume();
    void onRestart();
    void onMenu();
    void onQuit();
    void onBuy(int itemType);
    void onVolumeChanged(int bgm, int se);
    void onMutedChanged(bool muted);
    void onLanguageChanged(const QString& lang);
    void onDifficultyChanged(int level);

private:
    // ---- 状态进入 ----
    void enterInit();
    void enterPlaying();
    void enterPaused();
    void enterGameOver();
    void enterShop();

    // ---- 界面 ----
    void showPanel(UiPanel* panel);
    void hideAllPanels();
    void updateHud();                        // 刷新分数 / 金币 / 道具库存
    void updateEffectIcons();                // 刷新护盾/缓降状态图标（跟随小鸟）
    void applyLanguage(const QString& lang); // 安装翻译器并重刷界面

    // ---- 玩法 ----
    void startNewRound();                    // 重置本局数据（分数、连击、道具效果、场景对象）
    void step(qreal dt);                     // 一帧：鸟、管道、奖励球、计分、碰撞、回收
    void spawnPipeIfNeeded();
    void movePipes(qreal dt);
    void moveRewardBalls(qreal dt);
    void checkPassAndScore();
    void checkCollisions();
    void recycleOffscreen();
    void grantReward(const RewardBall* ball);

    // ---- 状态机 / 输入 / 覆盖层辅助 ----
    bool isLegalTransition(GameState from, GameState to) const;
    bool canRestartNow() const;              // 结束面板重开冷却是否已过
    void handlePrimaryAction();              // 空格 / 左键的统一分发
    void useSlowItem();                      // Shift 使用缓降
    void spawnRewardBall();                  // 每 5 根生成的奖励球
    void openRankPanel();
    void openHelpPanel();
    void openSettingsPanel();
    void showOverlay(UiPanel* panel, UiPanel* returnPanel);
    void closeOverlay();
    void saveBoard();                        // 写档并统一记录失败日志

    // ---- 数据 ----
    QGraphicsScene*      mScene;
    QGraphicsTextItem*   mScoreText;
    QGraphicsTextItem*   mHudText;
    Bird*                mBird;
    QGraphicsPixmapItem* mShieldIcon;        // 护盾状态指示图标（盾牌形状）
    QGraphicsPixmapItem* mSlowIcon;          // 缓降状态指示图标
    QTimer*              mTimer;
    QList<Pipe*>         mPipes;
    QList<RewardBall*>   mBalls;
    PipeSpawner          mSpawner;
    Item                 mItem;
    ScoreBoard           mBoard;
    AudioManager*        mAudio;
    QTranslator*         mTranslator;

    StartPanel*     mStartPanel;
    GameOverPanel*  mGameOverPanel;
    PausePanel*     mPausePanel;
    ShopPanel*      mShopPanel;
    RankPanel*      mRankPanel;
    HelpPanel*      mHelpPanel;
    SettingsPanel*  mSettingsPanel;
    UiPanel*        mCurrentPanel;
    UiPanel*        mOverlayReturnPanel;     // 排行榜/帮助/设置关闭后返回的面板

    GameState mState;
    GameState mPreviousState;                // 用于区分暂停继续与暂停重开
    int       mScore;
    int       mCoins;
    int       mCombo;        // 连续通过根数（撞管或用缓降后归零）
    int       mPassed;       // 本局通过根数（用于奖励球）
    qint64    mGameOverAtMs; // 进入 GameOver 的时刻（用于 300 ms 冷却）
    QElapsedTimer mClock;

    bool      mStateInitialized; // 构造期首次 setState(Init) 特例
    bool      mRestartOnPlay;    // Paused→Playing 时是“重开”而不是“继续”
};

#endif // GAME_H
