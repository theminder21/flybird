// ============================================================
// Game：状态机、固定步长主循环、输入分发、计分/经济、存档调用与面板接线。
// 依赖：各模块的冻结头文件（Bird/Pipe/PipeSpawner/RewardBall/Item/
//       AudioManager/UiPanels），不实现它们的内部逻辑。
// 对应需求：FR-01～FR-07、FR-09～FR-12、FR-14、FR-15、FR-17～FR-20、
//           FR-22～FR-24、FR-27；NFR-01/02/05/06/07；任务书 T-002/T-005/
//           T-006/T-011/T-012/T-013/T-017/T-019/T-027。
//           FR 编号按任务书第 2 节清单就近归组。
// ============================================================
#include "game.h"
#include "audio.h"
#include "ui_panels.h"

#include <cmath>
#include <QAbstractButton>
#include <QApplication>
#include <QBrush>
#include <QCloseEvent>
#include <QColor>
#include <QCoreApplication>
#include <QDebug>
#include <QFont>
#include <QIcon>
#include <QFrame>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QPixmap>
#include <QRandomGenerator>
#include <QTranslator>

namespace {
const char* const kBackgroundResource = ":/assets/images/background-day.png";
const char* const kEnglishTranslation = ":/i18n/flybird_en_US.qm";
}

// ============================================================
// FR-01/FR-02/FR-17：构造顺序严格照任务书 4.1；读档必须先于面板创建。
// ============================================================
Game::Game(QWidget* parent)
    : QGraphicsView(parent)
    , mScene(nullptr)
    , mScoreText(nullptr)
    , mHudText(nullptr)
    , mBird(nullptr)
    , mShieldIcon(nullptr)
    , mSlowIcon(nullptr)
    , mTimer(nullptr)
    , mAudio(nullptr)
    , mTranslator(nullptr)
    , mStartPanel(nullptr)
    , mGameOverPanel(nullptr)
    , mPausePanel(nullptr)
    , mShopPanel(nullptr)
    , mRankPanel(nullptr)
    , mHelpPanel(nullptr)
    , mSettingsPanel(nullptr)
    , mCurrentPanel(nullptr)
    , mOverlayReturnPanel(nullptr)
    , mState(GameState::Init)
    , mPreviousState(GameState::Init)
    , mScore(0)
    , mCoins(Cfg::kStartCoins)
    , mCombo(0)
    , mPassed(0)
    , mGameOverAtMs(0)
    , mClock()
    , mStateInitialized(false)
    , mRestartOnPlay(false)
{
    // 1) FR-17：先读档，再创建任何面板。
    mBoard.load();

    // 2) FR-01：场景、固定窗口、背景与滚动条。
    mScene = new QGraphicsScene(this);
    setScene(mScene);
    setFixedSize(Cfg::kSceneW, Cfg::kSceneH);
    mScene->setSceneRect(0, 0, Cfg::kSceneW, Cfg::kSceneH);
    setSceneRect(0, 0, Cfg::kSceneW, Cfg::kSceneH);
    const QPixmap background(QString::fromLatin1(kBackgroundResource));
    if (!background.isNull()) {
        setBackgroundBrush(QBrush(background));
    }
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setFrameShape(QFrame::NoFrame);
    setWindowIcon(QIcon(QStringLiteral(":/assets/images/appicon.png")));
    setAlignment(Qt::AlignLeft | Qt::AlignTop);
    setRenderHint(QPainter::Antialiasing, true);
    setRenderHint(QPainter::SmoothPixmapTransform, true);
    setFocusPolicy(Qt::StrongFocus);

    // 3) FR-02：小鸟与 HUD（HUD 位置/字号全部取 Cfg）。
    mBird = new Bird();
    mBird->setZValue(Cfg::kZBird);
    mScene->addItem(mBird);
    mBird->reset();

    // 护盾/缓降状态指示图标：作为小鸟子项自动跟随，默认隐藏（v0.4 新增）。
    mShieldIcon = new QGraphicsPixmapItem(
        QPixmap(":/assets/images/shield.png")
            .scaled(20, 20, Qt::KeepAspectRatio, Qt::SmoothTransformation),
        mBird);
    mShieldIcon->setPos(42, 10); // 鸟右侧
    mShieldIcon->setVisible(false);

    mSlowIcon = new QGraphicsPixmapItem(
        QPixmap(":/assets/images/slow.png")
            .scaled(20, 20, Qt::KeepAspectRatio, Qt::SmoothTransformation),
        mBird);
    mSlowIcon->setPos(-22, 10); // 鸟左侧
    mSlowIcon->setVisible(false);

    mScoreText = new QGraphicsTextItem();
    QFont scoreFont(QStringLiteral("Arial"), Cfg::kHudScoreFont);
    mScoreText->setFont(scoreFont);
    mScoreText->setDefaultTextColor(Qt::white);
    mScoreText->setPos(Cfg::kHudScoreX, Cfg::kHudScoreY);
    mScoreText->setZValue(Cfg::kZHud);
    mScene->addItem(mScoreText);

    mHudText = new QGraphicsTextItem();
    QFont infoFont(QStringLiteral("Arial"), Cfg::kHudInfoFont);
    mHudText->setFont(infoFont);
    mHudText->setDefaultTextColor(Qt::white);
    mHudText->setPos(Cfg::kHudInfoX, Cfg::kHudInfoY);
    mHudText->setZValue(Cfg::kZHud);
    mScene->addItem(mHudText);

    // 4) FR-02：主循环定时器，构造期绝不 start。
    mTimer = new QTimer(this);
    connect(mTimer, &QTimer::timeout, this, &Game::gameLoop);

    // 5) FR-12/FR-24：音频模块并同步存档中的音量/静音设置。
    mAudio = new AudioManager(this);
    mAudio->setBgmVolume(mBoard.bgmVolume());
    mAudio->setSeVolume(mBoard.seVolume());
    mAudio->setMuted(mBoard.muted());

    // 6) 七个面板、信号接线与初始数据。
    mStartPanel = new StartPanel(this);
    mGameOverPanel = new GameOverPanel(this);
    mPausePanel = new PausePanel(this);
    mShopPanel = new ShopPanel(this);
    mRankPanel = new RankPanel(this);
    mHelpPanel = new HelpPanel(this);
    mSettingsPanel = new SettingsPanel(this);
    hideAllPanels();

    mStartPanel->setBestScore(mBoard.highScore());
    mStartPanel->setCoins(mBoard.coins());
    mShopPanel->setState(mBoard.coins(), mBoard.itemCount(ItemShield),
                         mBoard.itemCount(ItemSlow));
    mRankPanel->setEntries(mBoard.top10());
    mSettingsPanel->setValues(mBoard.bgmVolume(), mBoard.seVolume(),
                              mBoard.muted(), mBoard.language(),
                              mBoard.startDifficulty());

    connect(mStartPanel, &StartPanel::startRequested, this, &Game::onStart);
    connect(mStartPanel, &StartPanel::shopRequested, this,
            [this]() { setState(GameState::Shop); });
    connect(mStartPanel, &StartPanel::rankRequested, this, &Game::openRankPanel);
    connect(mStartPanel, &StartPanel::helpRequested, this, &Game::openHelpPanel);
    connect(mStartPanel, &StartPanel::settingsRequested, this, &Game::openSettingsPanel);
    connect(mStartPanel, &StartPanel::quitRequested, this, &Game::onQuit);

    connect(mGameOverPanel, &GameOverPanel::restartRequested, this, &Game::onRestart);
    connect(mGameOverPanel, &GameOverPanel::menuRequested, this, &Game::onMenu);
    connect(mGameOverPanel, &GameOverPanel::rankRequested, this, &Game::openRankPanel);
    connect(mGameOverPanel, &GameOverPanel::shopRequested, this,
            [this]() { setState(GameState::Shop); });

    connect(mPausePanel, &PausePanel::resumeRequested, this, &Game::onResume);
    connect(mPausePanel, &PausePanel::restartRequested, this, &Game::onRestart);
    connect(mPausePanel, &PausePanel::menuRequested, this, &Game::onMenu);

    connect(mShopPanel, &ShopPanel::buyRequested, this, &Game::onBuy);
    connect(mShopPanel, &ShopPanel::backRequested, this, &Game::onMenu);

    connect(mRankPanel, &RankPanel::backRequested, this, &Game::closeOverlay);
    connect(mHelpPanel, &HelpPanel::backRequested, this, &Game::closeOverlay);
    connect(mSettingsPanel, &SettingsPanel::backRequested, this, &Game::closeOverlay);

    connect(mSettingsPanel, &SettingsPanel::volumeChanged, this, &Game::onVolumeChanged);
    connect(mSettingsPanel, &SettingsPanel::mutedChanged, this, &Game::onMutedChanged);
    connect(mSettingsPanel, &SettingsPanel::languageChanged, this, &Game::onLanguageChanged);
    connect(mSettingsPanel, &SettingsPanel::difficultyChanged, this, &Game::onDifficultyChanged);

    // FR-09：起始难度来自设置；FR-22：启动时按存档语言装翻译器。
    mSpawner.setStartLevel(mBoard.startDifficulty());
    mItem.reset();
    applyLanguage(mBoard.language());

    // 7) FR-02：时钟从构造期开始计时。
    mClock.start();

    // 8) FR-01：进入初始界面并抢回键盘焦点。
    setState(GameState::Init);
    setFocus();

    // v0.8（BUG-03）：监听面板空白处的左键，等效空格（FR-11）。
    if (qApp) {
        qApp->installEventFilter(this);
    }
}

GameState Game::state() const
{
    return mState;
}

// ============================================================
// FR-01/FR-02/FR-10/FR-11：五态迁移表；setState 是唯一状态入口。
// ============================================================
bool Game::isLegalTransition(GameState from, GameState to) const
{
    switch (from) {
    case GameState::Init:
        return to == GameState::Playing || to == GameState::Shop;
    case GameState::Playing:
        return to == GameState::Paused || to == GameState::GameOver;
    case GameState::Paused:
        return to == GameState::Playing || to == GameState::Init;
    case GameState::GameOver:
        return to == GameState::Playing || to == GameState::Init
                || to == GameState::Shop;
    case GameState::Shop:
        return to == GameState::Init;
    }
    return false;
}

// FR-01/FR-03/FR-10：构造期首次 Init 是特例；之后同态及其他非法迁移全部拒绝。
void Game::setState(GameState next)
{
    if (!mStateInitialized) {
        if (next != GameState::Init) {
            qDebug() << "[STATE] rejected" << gameStateName(mState) << "->"
                     << gameStateName(next);
            setFocus();
            return;
        }
        mStateInitialized = true;
        mState = next;
        mPreviousState = next;
        qDebug() << "[STATE] initial" << gameStateName(next);
        enterInit();
        setFocus();
        return;
    }

    if (next == mState || !isLegalTransition(mState, next)) {
        qDebug() << "[STATE] rejected" << gameStateName(mState) << "->"
                 << gameStateName(next);
        setFocus();
        return;
    }

    const GameState previous = mState;
    mState = next;
    mPreviousState = previous;
    mOverlayReturnPanel = nullptr;
    qDebug() << "[STATE]" << gameStateName(previous) << "->" << gameStateName(next);

    switch (next) {
    case GameState::Init:
        enterInit();
        break;
    case GameState::Playing:
        enterPlaying();
        break;
    case GameState::Paused:
        enterPaused();
        break;
    case GameState::GameOver:
        enterGameOver();
        break;
    case GameState::Shop:
        enterShop();
        break;
    }
    setFocus();
}

// ============================================================
// FR-01/FR-02/FR-10/FR-11/FR-17/FR-18/FR-19/FR-20：
// 状态进入，对应任务书 4.2。除“暂停继续”外，进入 Playing 都要开新局。
// ============================================================
void Game::enterInit()
{
    hideAllPanels();
    mOverlayReturnPanel = nullptr;
    if (mTimer) {
        mTimer->stop();
    }

    // v0.8（BUG-07）：返回初始界面时清空上一局的管道/奖励球并复位小鸟，
    // 避免半透明面板下残留冻结的上一局画面。
    for (int i = 0; i < mPipes.size(); ++i) {
        if (mPipes.at(i)) {
            mScene->removeItem(mPipes.at(i));
            delete mPipes.at(i);
        }
    }
    mPipes.clear();
    for (int i = 0; i < mBalls.size(); ++i) {
        if (mBalls.at(i)) {
            mScene->removeItem(mBalls.at(i));
            delete mBalls.at(i);
        }
    }
    mBalls.clear();
    if (mBird) {
        mBird->reset();
    }
    mItem.reset();

    mCoins = mBoard.coins();
    if (mStartPanel) {
        mStartPanel->setBestScore(mBoard.highScore());
        mStartPanel->setCoins(mCoins);
        showPanel(mStartPanel);
    }
    if (mAudio) {
        mAudio->playBgm(AudioManager::BgmMenu);
    }
    updateHud();
}

// FR-10：Paused→Playing 的“继续”路径不重置本局；重开与 GameOver→Playing 才开新局。
void Game::enterPlaying()
{
    hideAllPanels();
    mOverlayReturnPanel = nullptr;

    const bool resume = (mPreviousState == GameState::Paused) && !mRestartOnPlay;
    mRestartOnPlay = false;
    if (!resume) {
        startNewRound();
    }

    if (mTimer) {
        mTimer->start(Cfg::kTickMs);
    }
    if (mAudio) {
        mAudio->playBgm(AudioManager::BgmGame);
    }
    updateHud();
}

void Game::enterPaused()
{
    hideAllPanels();
    mOverlayReturnPanel = nullptr;
    if (mTimer) {
        mTimer->stop();
    }
    if (mPausePanel) {
        showPanel(mPausePanel);
    }
}

// FR-11/FR-14/FR-18：结束先交榜并写档，再显示结果面板与开始冷却计时。
void Game::enterGameOver()
{
    hideAllPanels();
    mOverlayReturnPanel = nullptr;
    if (mTimer) {
        mTimer->stop();
    }

    mCombo = 0;
    const int previousBest = mBoard.highScore();
    const int rank = mBoard.submitScore(mScore);
    const bool newRecord = (mScore > 0 && mScore > previousBest);
    const int rankDelta = mBoard.lastRankDelta();
    mCoins = mBoard.coins();
    saveBoard();

    if (mAudio) {
        mAudio->playSe(AudioManager::SeHit);
    }
    if (mGameOverPanel) {
        mGameOverPanel->setNewRecord(newRecord);   // v0.8（BUG-06）：刷新最高分时显示“新纪录”
        mGameOverPanel->setResult(mScore, mBoard.highScore(), mCoins,
                                  rank, rankDelta);
    }
    mGameOverAtMs = mClock.elapsed();
    if (mGameOverPanel) {
        showPanel(mGameOverPanel);
    }
    updateHud();
}

// FR-20：商店只停表并展示；购买后的持久化由 onBuy 负责。
void Game::enterShop()
{
    hideAllPanels();
    mOverlayReturnPanel = nullptr;
    if (mTimer) {
        mTimer->stop();
    }
    mCoins = mBoard.coins();
    if (mShopPanel) {
        mShopPanel->setState(mCoins, mBoard.itemCount(ItemShield),
                             mBoard.itemCount(ItemSlow));
        showPanel(mShopPanel);
    }
    updateHud();
}

// ============================================================
// FR-17～FR-20/FR-22/FR-23：界面显示、HUD 与本地化。
// ============================================================
void Game::hideAllPanels()
{
    if (mStartPanel) {
        mStartPanel->close();
    }
    if (mGameOverPanel) {
        mGameOverPanel->close();
    }
    if (mPausePanel) {
        mPausePanel->close();
    }
    if (mShopPanel) {
        mShopPanel->close();
    }
    if (mRankPanel) {
        mRankPanel->close();
    }
    if (mHelpPanel) {
        mHelpPanel->close();
    }
    if (mSettingsPanel) {
        mSettingsPanel->close();
    }
    mCurrentPanel = nullptr;
}

void Game::showPanel(UiPanel* panel)
{
    if (!panel) {
        return;
    }
    panel->setGeometry(0, 0, Cfg::kSceneW, Cfg::kSceneH);
    panel->open();
    mCurrentPanel = panel;
}

// FR-22：HUD 跟随当前 UI 语言（翻译器加载成功才使用英文，失败自动回中文）。
void Game::updateHud()
{
    mCoins = mBoard.coins();
    const bool english = (mTranslator != nullptr);
    const bool showHud = (mState == GameState::Playing || mState == GameState::Paused);
    if (mScoreText) {
        mScoreText->setVisible(showHud);
        // 基线文案固定为 "Score: N"；是否需要中文由翻译条目决定。
        mScoreText->setPlainText(tr("Score: %1").arg(mScore));
    }
    if (mHudText) {
        mHudText->setVisible(showHud);
        mHudText->setPlainText(english
                               ? tr("Coins %1 · Shield %2 · Slow %3")
                                     .arg(mCoins)
                                     .arg(mBoard.itemCount(ItemShield))
                                     .arg(mBoard.itemCount(ItemSlow))
                               : tr("金币 %1 · 护盾 %2 · 缓降 %3")
                                     .arg(mCoins)
                                     .arg(mBoard.itemCount(ItemShield))
                                     .arg(mBoard.itemCount(ItemSlow)));
    }
    if (mStartPanel && mStartPanel->isVisible()) {
        mStartPanel->setBestScore(mBoard.highScore());
        mStartPanel->setCoins(mBoard.coins());
    }

    updateEffectIcons();
}

// FR-21：护盾/缓降状态图标，跟随小鸟显示（v0.4 新增）。
void Game::updateEffectIcons()
{
    const bool hasShield = (mBoard.itemCount(ItemShield) > 0) || mItem.isInvincible();
    const bool slowActive = mItem.isSlowActive();
    if (mShieldIcon) {
        mShieldIcon->setVisible(hasShield);
    }
    if (mSlowIcon) {
        mSlowIcon->setVisible(slowActive);
    }
    // v0.6：缓降结束前 0.6 s，小鸟闪烁 3 下（亮 0.1 s / 暗 0.1 s），提示玩家效果快结束了。
    if (mBird) {
        const bool endingSoon = slowActive
                && mItem.slowRemaining() <= Cfg::kSlowWarnSeconds;
        if (endingSoon) {
            const qreal phase = std::fmod(mItem.slowRemaining(), Cfg::kSlowBlinkPeriod);
            mBird->setOpacity(phase < Cfg::kSlowBlinkPeriod * 0.5 ? 0.25 : 1.0);
        } else if (mBird->opacity() < 1.0) {
            mBird->setOpacity(1.0);
        }
    }
}

// FR-22：翻译器加载失败时移除旧翻译器，保持中文源文本，不阻断游戏。
void Game::applyLanguage(const QString& lang)
{
    if (mTranslator) {
        QCoreApplication::removeTranslator(mTranslator);
        delete mTranslator;
        mTranslator = nullptr;
    }

    if (lang == QLatin1String("en_US")) {
        QTranslator* translator = new QTranslator(this);
        if (translator->load(QString::fromLatin1(kEnglishTranslation))
                && QCoreApplication::installTranslator(translator)) {
            mTranslator = translator;
        } else {
            delete translator;
            qDebug() << "[I18N] load failed" << lang;
        }
    }

    if (mStartPanel) {
        mStartPanel->retranslateUi();
    }
    if (mGameOverPanel) {
        mGameOverPanel->retranslateUi();
    }
    if (mPausePanel) {
        mPausePanel->retranslateUi();
    }
    if (mShopPanel) {
        mShopPanel->retranslateUi();
    }
    if (mRankPanel) {
        mRankPanel->retranslateUi();
    }
    if (mHelpPanel) {
        mHelpPanel->retranslateUi();
    }
    if (mSettingsPanel) {
        mSettingsPanel->retranslateUi();
    }

    updateHud();
    setWindowTitle(tr("桌面 FlyBird"));   // v0.8（BUG-02）：按 IF-03 使用“桌面 FlyBird”
    setFocus();
}

// ============================================================
// FR-01～FR-07/FR-11/FR-27：玩法主循环与计分。
// ============================================================
void Game::gameLoop()
{
    if (mState != GameState::Playing) {
        return;
    }
    const qreal dt = Cfg::kTickMs / 1000.0;
    step(dt);
}

void Game::step(qreal dt)
{
    // 顺序固定，不得调整（任务书 4.3）。
    // v0.5：缓降 = 慢动作——世界时间整体缩放（小鸟、管道、奖励球、动画一起变慢），
    // 不再是“减小重力”。道具计时仍按真实时间走，避免缓降被自己的减速拉长。
    const qreal worldDt = (mItem.isSlowActive() ? Cfg::kSlowTimeScale : 1.0) * dt;
    mBird->updatePosition(worldDt, 1.0);
    mItem.tick(dt);
    spawnPipeIfNeeded();
    movePipes(worldDt);
    moveRewardBalls(worldDt);
    checkPassAndScore();
    checkCollisions();
    recycleOffscreen();
    updateHud();
}

void Game::startNewRound()
{
    for (int i = 0; i < mPipes.size(); ++i) {
        Pipe* pipe = mPipes.at(i);
        if (pipe) {
            mScene->removeItem(pipe);
            delete pipe;
        }
    }
    mPipes.clear();

    for (int i = 0; i < mBalls.size(); ++i) {
        RewardBall* ball = mBalls.at(i);
        if (ball) {
            mScene->removeItem(ball);
            delete ball;
        }
    }
    mBalls.clear();

    mBird->reset();
    mItem.reset();
    mSpawner.reset();
    mScore = 0;
    mCombo = 0;
    mPassed = 0;
    mCoins = mBoard.coins();
    updateHud();
}

void Game::spawnPipeIfNeeded()
{
    if (!mPipes.isEmpty() && !mSpawner.shouldSpawn(mPipes.last()->x())) {
        return;
    }
    Pipe* pipe = mSpawner.createPipe();
    if (!pipe) {
        return;
    }
    pipe->setZValue(Cfg::kZPipe);
    mScene->addItem(pipe);
    mPipes.append(pipe);
}

void Game::movePipes(qreal dt)
{
    for (int i = 0; i < mPipes.size(); ++i) {
        Pipe* pipe = mPipes.at(i);
        if (pipe) {
            pipe->movePipe(dt);
        }
    }
}

void Game::moveRewardBalls(qreal dt)
{
    const qreal speed = mSpawner.speed();
    for (int i = 0; i < mBalls.size(); ++i) {
        RewardBall* ball = mBalls.at(i);
        if (ball) {
            ball->move(dt, speed);
        }
    }
}

// FR-06/FR-07/FR-09/FR-27：过管计分、金币、连击、难度与奖励球生成。
void Game::checkPassAndScore()
{
    for (int i = 0; i < mPipes.size(); ++i) {
        Pipe* pipe = mPipes.at(i);
        if (!pipe || !pipe->passedBy(mBird->x())) {
            continue;
        }

        pipe->isPassed = true;
        mScore += Cfg::kScorePerPass;
        ++mCombo;
        mBoard.addCoins(mCombo >= Cfg::kComboStart ? Cfg::kComboCoin
                                                   : Cfg::kCoinPerPass);
        ++mPassed;
        mSpawner.notifyScore(mScore);
        if (mAudio) {
            mAudio->playSe(AudioManager::SeScore);
        }
        if (mPassed % Cfg::kRewardEvery == 0) {
            spawnRewardBall();
        }
    }
}

// FR-02/FR-11/FR-27：先收奖励球，再做致命碰撞、护盾与 GameOver 判定。
void Game::checkCollisions()
{
    for (int i = mBalls.size() - 1; i >= 0; --i) {
        RewardBall* ball = mBalls.at(i);
        if (!ball) {
            mBalls.removeAt(i);
            continue;
        }
        if (!ball->collidesWithItem(mBird)) {
            continue;
        }
        grantReward(ball);
        mScene->removeItem(ball);
        mBalls.removeAt(i);
        delete ball;
    }

    if (mItem.isInvincible()) {
        return;
    }

    bool hit = mBird->outOfBounds();
    if (!hit) {
        for (int i = 0; i < mPipes.size(); ++i) {
            Pipe* pipe = mPipes.at(i);
            if (pipe && mBird->collidesWithItem(pipe)) {
                hit = true;
                break;
            }
        }
    }
    if (!hit) {
        return;
    }

    mCombo = 0;
    if (mBoard.itemCount(ItemShield) > 0) {
        mBoard.useItem(ItemShield);
        mItem.startInvincible();
        if (mAudio) {
            mAudio->playSe(AudioManager::SeHit);
        }
        updateHud();
        return;
    }
    setState(GameState::GameOver);
}

void Game::recycleOffscreen()
{
    for (int i = mPipes.size() - 1; i >= 0; --i) {
        Pipe* pipe = mPipes.at(i);
        if (!pipe) {
            mPipes.removeAt(i);
            continue;
        }
        if (pipe->x() < Cfg::kOffScreenX) {
            mScene->removeItem(pipe);
            mPipes.removeAt(i);
            delete pipe;
        }
    }

    for (int i = mBalls.size() - 1; i >= 0; --i) {
        RewardBall* ball = mBalls.at(i);
        if (!ball) {
            mBalls.removeAt(i);
            continue;
        }
        if (ball->isOffScreen()) {
            mScene->removeItem(ball);
            mBalls.removeAt(i);
            delete ball;
        }
    }
}

// FR-27：奖励球提供一个随机道具；addItem 负责库存钳制。
void Game::grantReward(const RewardBall* ball)
{
    if (!ball) {
        return;
    }
    mBoard.addItem(ball->itemType(), 1);
    updateHud();
}

void Game::spawnRewardBall()
{
    RewardBall* ball = new RewardBall();
    // v0.5：奖励球生成在小鸟当前高度附近（±30 px），而不是全屏随机，更容易捡到。
    const qreal baseY = mBird ? mBird->y() : Cfg::kStartY;
    const int y = qBound(Cfg::kRewardMinY,
                         static_cast<int>(baseY) + QRandomGenerator::global()->bounded(-30, 31),
                         Cfg::kRewardMaxY);
    ball->setPos(Cfg::kSceneW, y);
    ball->setZValue(Cfg::kZReward);
    mScene->addItem(ball);
    mBalls.append(ball);
}

// ============================================================
// FR-03/FR-10/FR-22：输入矩阵、重开冷却与缓降。
// ============================================================
bool Game::canRestartNow() const
{
    return mClock.isValid()
            && (mClock.elapsed() - mGameOverAtMs) >= Cfg::kRestartDelayMs;
}

void Game::handlePrimaryAction()
{
    switch (mState) {
    case GameState::Init:
        setState(GameState::Playing);
        break;
    case GameState::Playing:
        if (mBird) {
            mBird->flap();
        }
        if (mAudio) {
            mAudio->playSe(AudioManager::SeFlap);
        }
        break;
    case GameState::Paused:
        onResume();
        break;
    case GameState::GameOver:
        onRestart();
        break;
    case GameState::Shop:
        break;
    }
}

// FR-27：Shift 缓降只在 Playing、库存足够且当前未生效时消耗；使用即清连击。
void Game::useSlowItem()
{
    if (mState != GameState::Playing || mItem.isSlowActive()) {
        return;
    }
    if (!mBoard.useItem(ItemSlow)) {
        return;
    }
    mCombo = 0;
    mItem.activateSlow();
    updateHud();
}

void Game::keyPressEvent(QKeyEvent* event)
{
    if (!event) {
        return;
    }
    if (event->isAutoRepeat()) {
        event->accept();
        return;
    }

    // FR-23 / FR-25：排行榜、帮助、设置是覆盖层，Esc 应先关覆盖层，不能落到状态矩阵
    if (mOverlayReturnPanel) {
        if (event->key() == Qt::Key_Escape || event->key() == Qt::Key_Backspace) {
            closeOverlay();
        }
        event->accept();
        return;
    }

    switch (event->key()) {
    case Qt::Key_Space:
        handlePrimaryAction();
        break;
    case Qt::Key_P:
        if (mState == GameState::Playing) {
            setState(GameState::Paused);
        } else if (mState == GameState::Paused) {
            onResume();
        }
        break;
    case Qt::Key_Escape:
        if (mState == GameState::Init) {
            onQuit();
        } else if (mState == GameState::Playing) {
            setState(GameState::Paused);
        } else if (mState == GameState::Paused) {
            onResume();
        } else if (mState == GameState::GameOver || mState == GameState::Shop) {
            setState(GameState::Init);
        }
        break;
    case Qt::Key_S:
        if (mState == GameState::Init || mState == GameState::GameOver) {
            setState(GameState::Shop);
        }
        break;
    case Qt::Key_H:
        if (mState == GameState::Init) {
            openHelpPanel();
        }
        break;
    case Qt::Key_Shift:
        if (mState == GameState::Playing) {
            useSlowItem();
        }
        break;
    default:
        break;
    }
    event->accept();
}

// v0.8（BUG-03）：初始界面/结束面板是盖在场景上的子控件，空白处左键原本被它吃掉，
// 导致鼠标左键不能开始/重开（FR-11 要求与空格一致）。这里用应用级事件过滤器把
// “面板空白处左键”转成统一主操作；落在按钮上的不拦截。
bool Game::eventFilter(QObject* watched, QEvent* event)
{
    if (event && event->type() == QEvent::MouseButtonPress
            && !mOverlayReturnPanel
            && (mState == GameState::Init || mState == GameState::GameOver)) {
        QMouseEvent* me = static_cast<QMouseEvent*>(event);
        if (me->button() == Qt::LeftButton) {
            QWidget* w = qobject_cast<QWidget*>(watched);
            bool inPanel = false;
            bool onButton = false;
            for (QWidget* x = w; x; x = x->parentWidget()) {
                if (x == mStartPanel || x == mGameOverPanel) {
                    inPanel = true;
                }
                if (qobject_cast<QAbstractButton*>(x)) {
                    onButton = true;
                    break;
                }
                if (x == this) {
                    break;
                }
            }
            if (inPanel && !onButton) {
                handlePrimaryAction();
                return true;
            }
        }
    }
    return QGraphicsView::eventFilter(watched, event);
}

void Game::mousePressEvent(QMouseEvent* event)
{
    if (!event) {
        return;
    }
    if (event->button() == Qt::LeftButton) {
        setFocus();
        if (!mOverlayReturnPanel) {
            handlePrimaryAction();
        }
        event->accept();
        return;
    }
    QGraphicsView::mousePressEvent(event);
}

// ============================================================
// FR-01/FR-03/FR-10/FR-11/FR-15/FR-20：面板信号到状态、购买与设置。
// ============================================================
void Game::onStart()
{
    if (mState != GameState::Init) {
        return;
    }
    mRestartOnPlay = false;
    setState(GameState::Playing);
}

void Game::onResume()
{
    if (mState != GameState::Paused) {
        return;
    }
    mRestartOnPlay = false;
    setState(GameState::Playing);
}

void Game::onRestart()
{
    if (mState == GameState::GameOver) {
        if (!canRestartNow()) {
            return;
        }
        mRestartOnPlay = false;
    } else if (mState == GameState::Paused) {
        mRestartOnPlay = true;
    } else {
        return;
    }

    setState(GameState::Playing);
    if (mState != GameState::Playing) {
        mRestartOnPlay = false;
    }
}

void Game::onMenu()
{
    setState(GameState::Init);
}

// FR-03：Init 的 Esc/退出按钮与 StartPanel 的退出按钮都走这里。
void Game::onQuit()
{
    close();
}

// FR-20：商店购买；仅成功时写档，失败时也刷新面板数据。
void Game::onBuy(int itemType)
{
    if (mState != GameState::Shop) {
        return;
    }
    const bool bought = mBoard.buyItem(itemType);
    if (bought) {
        saveBoard();
    }
    mCoins = mBoard.coins();
    if (mShopPanel) {
        mShopPanel->setState(mCoins, mBoard.itemCount(ItemShield),
                             mBoard.itemCount(ItemSlow));
    }
    updateHud();
}

// FR-15：音量/静音/语言/起始难度修改后立即写档。
void Game::onVolumeChanged(int bgm, int se)
{
    mBoard.setVolume(bgm, se);
    if (mAudio) {
        mAudio->setBgmVolume(mBoard.bgmVolume());
        mAudio->setSeVolume(mBoard.seVolume());
    }
    saveBoard();
}

void Game::onMutedChanged(bool muted)
{
    mBoard.setMuted(muted);
    if (mAudio) {
        mAudio->setMuted(mBoard.muted());
    }
    saveBoard();
}

void Game::onLanguageChanged(const QString& lang)
{
    mBoard.setLanguage(lang);
    saveBoard();
    applyLanguage(mBoard.language());
}

void Game::onDifficultyChanged(int level)
{
    mBoard.setStartDifficulty(level);
    mSpawner.setStartLevel(mBoard.startDifficulty());
    saveBoard();
}

void Game::saveBoard()
{
    if (!mBoard.save()) {
        qDebug() << "[SAVE] failed";
    }
}

// ============================================================
// FR-17/FR-23：排行榜/帮助/设置是 Init 或 GameOver 上的覆盖层，不新增状态。
// ============================================================
void Game::openRankPanel()
{
    if (!mRankPanel || (mState != GameState::Init
                        && mState != GameState::GameOver)) {
        return;
    }
    mRankPanel->setEntries(mBoard.top10());
    UiPanel* returnPanel = mStartPanel;
    if (mState == GameState::GameOver) {
        returnPanel = mGameOverPanel;
    }
    showOverlay(mRankPanel, returnPanel);
}

void Game::openHelpPanel()
{
    if (!mHelpPanel || mState != GameState::Init) {
        return;
    }
    showOverlay(mHelpPanel, mStartPanel);
}

void Game::openSettingsPanel()
{
    if (!mSettingsPanel || mState != GameState::Init) {
        return;
    }
    mSettingsPanel->setValues(mBoard.bgmVolume(), mBoard.seVolume(),
                              mBoard.muted(), mBoard.language(),
                              mBoard.startDifficulty());
    showOverlay(mSettingsPanel, mStartPanel);
}

void Game::showOverlay(UiPanel* panel, UiPanel* returnPanel)
{
    if (!panel) {
        return;
    }
    hideAllPanels();
    mOverlayReturnPanel = returnPanel;
    showPanel(panel);
    setFocus();
}

void Game::closeOverlay()
{
    UiPanel* returnPanel = mOverlayReturnPanel;
    mOverlayReturnPanel = nullptr;
    if (!returnPanel) {
        return;
    }
    hideAllPanels();
    showPanel(returnPanel);
    updateHud();
    setFocus();
}

// ============================================================
// FR-03/FR-17：关闭窗口先写档再退出；写失败也不阻止退出。
// ============================================================
void Game::closeEvent(QCloseEvent* event)
{
    saveBoard();
    if (mTimer) {
        mTimer->stop();
    }
    if (mAudio) {
        mAudio->stopBgm();
    }
    if (mTranslator) {
        QCoreApplication::removeTranslator(mTranslator);
        delete mTranslator;
        mTranslator = nullptr;
    }
    event->accept();
}
