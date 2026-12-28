#ifndef AUDIO_H
#define AUDIO_H

#include <QObject>
#include <QString>

class QSoundEffect;
class QTimer;

// ============================================================
// 音效与背景音乐（FR-12 / FR-24 / NFR-09）。
// 由桌面开发 A 实现；素材由资源设计师提供（assets/audio/）。
// 规定：全部素材为 WAV；音频设备不可用时静音运行，不崩溃、不弹窗。
// 注：为 BGM 淡入淡出补充了私有成员与定时器，未改动公有签名。
// ============================================================
class AudioManager : public QObject
{
    Q_OBJECT
public:
    enum Se  { SeFlap = 0, SeScore, SeHit };       // 起跳 / 得分 / 碰撞
    enum Bgm { BgmMenu = 0, BgmGame };             // 菜单 / 游戏

    explicit AudioManager(QObject* parent = nullptr);

    void playSe(Se se);
    void playBgm(Bgm bgm);     // 循环播放；同一首重复调用不重新开始；切换时 0.3 s 淡入淡出
    void stopBgm();

    void setSeVolume(int percent);   // 0..100
    void setBgmVolume(int percent);  // 0..100
    void setMuted(bool muted);       // 静音；不停止播放，恢复后继续

    bool isAvailable() const;        // 音频不可用（设备缺失/加载失败）时返回 false

private:
    void onFadeTick();               // 淡入淡出定时器回调

    QSoundEffect* mSe[3];
    QSoundEffect* mBgm[2];
    int  mSeVolume;
    int  mBgmVolume;
    bool mMuted;
    bool mAvailable;
    int  mCurrentBgm;                // 当前 BGM 下标，-1 表示无
    int  mPendingBgm;                // 等待加载完成后要播的 BGM 下标，-1 表示无
    QTimer* mFadeTimer;              // 淡入淡出定时器（30 ms 一次）
    int  mFadeStep;                  // 淡入淡出进度 0..10
    int  mFadeFrom;                  // 正在淡出的旧 BGM 下标，-1 表示无
};

#endif // AUDIO_H
