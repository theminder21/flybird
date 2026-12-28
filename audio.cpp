// ============================================================
// audio.cpp —— 音效与背景音乐
// 职责：播放三种音效与两种 BGM，管理音量/静音，切换 BGM 时 0.3 s 淡入淡出。
// 依赖：audio.h、gameconfig.h（Cfg:: 常量）、Qt Multimedia（QSoundEffect）。
// 需求：FR-12（音效）/ FR-24（背景音乐）/ NFR-09（音频缺失静音降级）。
// ============================================================

#include "audio.h"
#include "gameconfig.h"
#include <QDebug>
#include <QSoundEffect>
#include <QTimer>
#include <QUrl>
#include <QtGlobal>

namespace {
// 淡入淡出：0.3 s 内走 10 步（每步 30 ms）
const int kFadeSteps = 10;
}

AudioManager::AudioManager(QObject* parent)
    : QObject(parent)
    , mSeVolume(60)     // 默认值；随后由 Game 用 ScoreBoard 的设置覆盖
    , mBgmVolume(70)
    , mMuted(false)
    , mAvailable(true)
    , mCurrentBgm(-1)
    , mPendingBgm(-1)
    , mFadeTimer(nullptr)
    , mFadeStep(0)
    , mFadeFrom(-1)
{
    const QString seSources[3] = {
        QStringLiteral("qrc:/assets/audio/flap.wav"),
        QStringLiteral("qrc:/assets/audio/score.wav"),
        QStringLiteral("qrc:/assets/audio/hit.wav")
    };
    const QString bgmSources[2] = {
        QStringLiteral("qrc:/assets/audio/bgm_menu.wav"),
        QStringLiteral("qrc:/assets/audio/bgm_game.wav")
    };

    for (int i = 0; i < 3; ++i) {
        mSe[i] = new QSoundEffect(this);
        mSe[i]->setSource(QUrl(seSources[i]));
        connect(mSe[i], &QSoundEffect::statusChanged, this, [this, i]() {
            if (mSe[i]->status() == QSoundEffect::Error) {
                // 加载失败 / 无音频设备：静音降级，不弹窗、不崩溃
                mAvailable = false;
                qDebug() << "[AUDIO] 音效加载失败" << i;
            }
        });
    }
    for (int i = 0; i < 2; ++i) {
        mBgm[i] = new QSoundEffect(this);
        mBgm[i]->setSource(QUrl(bgmSources[i]));
        mBgm[i]->setLoopCount(QSoundEffect::Infinite); // BGM 循环播放
        connect(mBgm[i], &QSoundEffect::statusChanged, this, [this, i]() {
            if (mBgm[i]->status() == QSoundEffect::Error) {
                mAvailable = false;
                qDebug() << "[AUDIO] BGM 加载失败" << i;
            } else if (mBgm[i]->status() == QSoundEffect::Ready) {
                // v0.5 修复：QSoundEffect 是异步加载的，
                // 原代码在构造函数里立刻判断 status()!=Ready，导致 mAvailable 永远为 false，
                // 整个游戏没有任何音乐和音效。改为加载完成后再补播挂起的 BGM。
                qDebug() << "[AUDIO] BGM 就绪" << i;
                if (mPendingBgm == i) {
                    mPendingBgm = -1;
                    playBgm(static_cast<Bgm>(i));
                }
            }
        });
    }

    mFadeTimer = new QTimer(this);
    mFadeTimer->setInterval(static_cast<int>(Cfg::kBgmFadeSeconds * 1000.0 / kFadeSteps));
    connect(mFadeTimer, &QTimer::timeout, this, [this]() { onFadeTick(); });
}

void AudioManager::playSe(Se se)
{
    if (!mAvailable) {
        return;
    }
    int idx = static_cast<int>(se);
    if (idx < SeFlap || idx > SeHit) {
        return;
    }
    if (mSe[idx]->status() != QSoundEffect::Ready) {
        return; // 还在加载，跳过这一次
    }
    mSe[idx]->setVolume(mMuted ? 0.0 : mSeVolume / 100.0);
    mSe[idx]->play();
}

void AudioManager::playBgm(Bgm bgm)
{
    if (!mAvailable) {
        return;
    }
    int idx = static_cast<int>(bgm);
    if (idx < 0 || idx > 1) {
        return;
    }
    if (mBgm[idx]->status() != QSoundEffect::Ready) {
        // 异步加载尚未完成：记下来，等 statusChanged(Ready) 时再播
        mPendingBgm = idx;
        return;
    }
    if (idx == mCurrentBgm) {
        return; // 同一首已在播，不重新开始
    }

    // 若更早的旧 BGM 还在淡出，直接停掉
    if (mFadeFrom >= 0) {
        mBgm[mFadeFrom]->stop();
    }

    int oldIdx = mCurrentBgm;
    mCurrentBgm = idx;
    mFadeFrom = oldIdx;

    mBgm[idx]->setVolume(0.0); // 新 BGM 从 0 音量开始，淡入
    mBgm[idx]->play();

    mFadeStep = 0;
    mFadeTimer->start();
}

void AudioManager::stopBgm()
{
    if (!mAvailable) {
        return;
    }
    mFadeTimer->stop();
    for (int i = 0; i < 2; ++i) {
        mBgm[i]->stop();
    }
    mCurrentBgm = -1;
    mFadeFrom = -1;
    mFadeStep = 0;
}

void AudioManager::setSeVolume(int percent)
{
    mSeVolume = qBound(0, percent, 100);
    for (int i = 0; i < 3; ++i) {
        mSe[i]->setVolume(mMuted ? 0.0 : mSeVolume / 100.0);
    }
}

void AudioManager::setBgmVolume(int percent)
{
    mBgmVolume = qBound(0, percent, 100);
    // 仅在非淡出阶段立即应用，避免打断正在进行的淡入淡出
    if (mCurrentBgm >= 0 && mFadeStep >= kFadeSteps) {
        mBgm[mCurrentBgm]->setVolume(mMuted ? 0.0 : mBgmVolume / 100.0);
    }
}

void AudioManager::setMuted(bool muted)
{
    mMuted = muted;
    // 只影响音量，不停止播放
    for (int i = 0; i < 3; ++i) {
        mSe[i]->setVolume(muted ? 0.0 : mSeVolume / 100.0);
    }
    if (mCurrentBgm >= 0 && mFadeStep >= kFadeSteps) {
        mBgm[mCurrentBgm]->setVolume(muted ? 0.0 : mBgmVolume / 100.0);
    }
}

bool AudioManager::isAvailable() const
{
    return mAvailable;
}

void AudioManager::onFadeTick()
{
    if (!mAvailable) {
        mFadeTimer->stop();
        return;
    }

    ++mFadeStep;

    if (mFadeStep >= kFadeSteps) {
        mFadeTimer->stop();
        if (mFadeFrom >= 0) {
            mBgm[mFadeFrom]->stop(); // 旧 BGM 淡出完毕，停止
        }
        mFadeFrom = -1;
        mBgm[mCurrentBgm]->setVolume(mMuted ? 0.0 : mBgmVolume / 100.0);
        return;
    }

    qreal target = (mMuted ? 0.0 : mBgmVolume / 100.0);
    qreal t = mFadeStep / static_cast<qreal>(kFadeSteps); // 0.1 .. 0.9
    mBgm[mCurrentBgm]->setVolume(target * t);             // 新 BGM 淡入
    if (mFadeFrom >= 0) {
        mBgm[mFadeFrom]->setVolume(target * (1.0 - t));   // 旧 BGM 淡出
    }
}
