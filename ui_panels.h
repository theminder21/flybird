#ifndef UI_PANELS_H
#define UI_PANELS_H

#include <QWidget>
#include <QVector>
#include "scoreboard.h"

// ============================================================
// 全部界面面板。由桌面开发 B 实现（ui_panel_base.cpp + 每个面板一个 .cpp）。
// 使用方式（由 Game 调用）：
//     panel->setGeometry(0, 0, 400, 600);
//     panel->open();    // show() + raise()
//     panel->close();   // hide()
// 约定：
//   - 面板只负责显示与发信号，不直接改游戏状态、不直接读存档、不直接改分数；
//   - 所有子控件 setFocusPolicy(Qt::NoFocus)，键盘焦点始终留在 Game；
//   - 可见文本一律用 tr() 包裹，并在 retranslateUi() 里重新 setText()。
// ============================================================

class UiPanel : public QWidget
{
    Q_OBJECT
public:
    explicit UiPanel(QWidget* parent = nullptr);

public slots:
    void open();    // show() + raise()
    void close();   // hide()
    virtual void retranslateUi() {}
};

// ---------------------------------------------------------------- 初始界面
class StartPanel : public UiPanel
{
    Q_OBJECT
public:
    explicit StartPanel(QWidget* parent = nullptr);
    void setBestScore(int best);   // 显示最高分
    void setCoins(int coins);      // 显示金币余额
public slots:
    void retranslateUi() override;
signals:
    void startRequested();      // 空格 / 开始按钮
    void shopRequested();       // S / 商店按钮
    void rankRequested();       // 排行榜按钮
    void helpRequested();       // H / 帮助按钮
    void settingsRequested();   // 设置按钮
    void quitRequested();       // 退出按钮（FR-03）
};

// ---------------------------------------------------------------- 结束面板
class GameOverPanel : public UiPanel
{
    Q_OBJECT
public:
    explicit GameOverPanel(QWidget* parent = nullptr);
    void setResult(int score, int best, int coins, int rank, int rankDelta);
    void setNewRecord(bool isNew);   // v0.8：本局是否刷新最高分（标题显示“新纪录”）
    // rank：本局名次 1..10，未入榜为 0；rankDelta：名次变化，正数表示上升
public slots:
    void retranslateUi() override;
signals:
    void restartRequested();    // 空格 / 重开（300 ms 冷却内不发）
    void menuRequested();       // Esc / 返回主菜单
    void rankRequested();
    void shopRequested();
};

// ---------------------------------------------------------------- 暂停面板
class PausePanel : public UiPanel
{
    Q_OBJECT
public:
    explicit PausePanel(QWidget* parent = nullptr);
public slots:
    void retranslateUi() override;
signals:
    void resumeRequested();     // 继续
    void restartRequested();    // 重开
    void menuRequested();       // 返回主菜单
};

// ---------------------------------------------------------------- 商店
class ShopPanel : public UiPanel
{
    Q_OBJECT
public:
    explicit ShopPanel(QWidget* parent = nullptr);
    void setState(int coins, int shield, int slow);
public slots:
    void retranslateUi() override;
signals:
    void buyRequested(int itemType);   // 0=护盾 1=缓降
    void backRequested();
};

// ---------------------------------------------------------------- 排行榜
class RankPanel : public UiPanel
{
    Q_OBJECT
public:
    explicit RankPanel(QWidget* parent = nullptr);
    void setEntries(const QVector<ScoreEntry>& entries);
public slots:
    void retranslateUi() override;
signals:
    void backRequested();
};

// ---------------------------------------------------------------- 帮助
class HelpPanel : public UiPanel
{
    Q_OBJECT
public:
    explicit HelpPanel(QWidget* parent = nullptr);
public slots:
    void retranslateUi() override;
signals:
    void backRequested();
};

// ---------------------------------------------------------------- 设置（FR-15，P2 可选）
class SettingsPanel : public UiPanel
{
    Q_OBJECT
public:
    explicit SettingsPanel(QWidget* parent = nullptr);
    void setValues(int bgm, int se, bool muted, const QString& lang, int difficulty);
public slots:
    void retranslateUi() override;
signals:
    void volumeChanged(int bgm, int se);
    void mutedChanged(bool muted);
    void languageChanged(const QString& lang);
    void difficultyChanged(int level);
    void backRequested();
};

#endif // UI_PANELS_H
