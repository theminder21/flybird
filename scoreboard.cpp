// ============================================================
// ScoreBoard：profile.json 的唯一读写者。
// 依赖：Qt Core（QJson / QFile / QSettings）、gameconfig.h、item.h。
// 对应需求：FR-14（历史）、FR-17～FR-20（金币/道具/商店/榜单）、FR-15（设置）。
// 说明：本类不抛异常，也不主动弹窗；写入失败一律返回 false。
// ============================================================
#include "scoreboard.h"
#include "gameconfig.h"
#include "item.h"

#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QJsonValue>
#include <QSettings>
#include <QVariant>

#include <algorithm>
#include <cmath>
#include <limits>

namespace {

// FR-17：JSON 数字转 int；类型不对时返回 false，由调用方保留字段默认值。
bool readIntValue(const QJsonValue& value, int* out)
{
    if (!value.isDouble()) {
        return false;
    }
    const double number = value.toDouble();
    if (!std::isfinite(number) || std::floor(number) != number) {
        return false;
    }
    if (number < static_cast<double>(std::numeric_limits<int>::min())
            || number > static_cast<double>(std::numeric_limits<int>::max())) {
        return false;
    }
    *out = static_cast<int>(number);
    return true;
}

// FR-14 / FR-19：逐条读取榜单与历史；坏条目跳过，其余条目继续保留。
QVector<ScoreEntry> readEntries(const QJsonValue& value, int capacity, bool sortByScore)
{
    QVector<ScoreEntry> entries;
    if (!value.isArray()) {
        return entries;
    }

    const QJsonArray array = value.toArray();
    for (int i = 0; i < array.size(); ++i) {
        if (!array.at(i).isObject()) {
            continue;
        }
        const QJsonObject object = array.at(i).toObject();
        const QJsonValue scoreValue = object.value(QStringLiteral("score"));
        const QJsonValue dateValue = object.value(QStringLiteral("date"));
        int score = 0;
        if (!readIntValue(scoreValue, &score) || score < 0 || !dateValue.isString()) {
            continue;
        }

        ScoreEntry entry;
        entry.score = score;
        entry.date = dateValue.toString();
        entries.append(entry);
    }

    if (sortByScore) {
        // 同分条目保持文件中的先后顺序（先到先排）。
        std::stable_sort(entries.begin(), entries.end(),
                         [](const ScoreEntry& a, const ScoreEntry& b) {
                             return a.score > b.score;
                         });
    }
    if (entries.size() > capacity) {
        entries.resize(capacity);
    }
    return entries;
}

QString normalizedLanguage(const QString& language)
{
    if (language == QLatin1String("en_US")) {
        return QStringLiteral("en_US");
    }
    return QStringLiteral("zh_CN");
}

} // namespace

// FR-17：构造时先给出完整的默认档，随后由 load() 按字段覆盖。
ScoreBoard::ScoreBoard()
{
    setDefaults();
}

// FR-17：字段级默认值。
void ScoreBoard::setDefaults()
{
    mHighScore = 0;
    mCoins = Cfg::kStartCoins;
    mShield = 0;
    mSlow = 0;
    mTop.clear();
    mHistory.clear();
    mBgmVolume = Cfg::kDefaultBgmVolume;
    mSeVolume = Cfg::kDefaultSeVolume;
    mMuted = false;
    mLanguage = QStringLiteral("zh_CN");
    mStartDifficulty = Cfg::kDefaultStartDifficulty;
    mLastRankDelta = 0;
}

// FR-17：%APPDATA%\FlyBird\profile.json；取不到 APPDATA 时回退用户目录。
QString ScoreBoard::profilePath()
{
    QString base = qEnvironmentVariable("APPDATA");
    if (base.isEmpty()) {
        base = QDir::homePath();
    }
    return QDir(base).filePath(QStringLiteral("FlyBird/profile.json"));
}

// FR-17：读档失败、坏档、字段类型不对都不阻断启动。
void ScoreBoard::load()
{
    setDefaults();

    const QString path = profilePath();
    QFile file(path);
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) {
        return;
    }
    const QByteArray payload = file.readAll();
    file.close();

    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(payload, &parseError);
    if (parseError.error != QJsonParseError::NoError || !document.isObject()) {
        return;
    }
    const QJsonObject root = document.object();

    // FR-17：schemaVersion 为 1 或缺失时走迁移，并在迁移后写回 v2。
    const QJsonValue schemaValue = root.value(QStringLiteral("schemaVersion"));
    const bool hasSchema = schemaValue.isDouble();
    int schemaVersion = 0;
    if (hasSchema) {
        readIntValue(schemaValue, &schemaVersion);
    }
    const bool migrate = !hasSchema || schemaVersion == Cfg::kLegacySchemaVersion;

    int value = 0;
    if (readIntValue(root.value(QStringLiteral("highScore")), &value)) {
        mHighScore = qMax(0, value);
    }
    if (readIntValue(root.value(QStringLiteral("coins")), &value)) {
        mCoins = qBound(0, value, Cfg::kMaxCoins);
    }

    const QJsonValue itemsValue = root.value(QStringLiteral("items"));
    if (itemsValue.isObject()) {
        const QJsonObject items = itemsValue.toObject();
        if (readIntValue(items.value(QStringLiteral("shield")), &value)) {
            mShield = qBound(0, value, Cfg::kMaxStock);
        }
        if (readIntValue(items.value(QStringLiteral("slow")), &value)) {
            mSlow = qBound(0, value, Cfg::kMaxStock);
        }
    }

    mTop = readEntries(root.value(QStringLiteral("topScores")),
                       Cfg::kTopCapacity, true);
    mHistory = readEntries(root.value(QStringLiteral("history")),
                           Cfg::kHistoryCapacity, false);

    const QJsonValue settingsValue = root.value(QStringLiteral("settings"));
    if (settingsValue.isObject()) {
        const QJsonObject settings = settingsValue.toObject();
        if (readIntValue(settings.value(QStringLiteral("volumeBgm")), &value)) {
            mBgmVolume = qBound(Cfg::kVolumeMin, value, Cfg::kVolumeMax);
        }
        if (readIntValue(settings.value(QStringLiteral("volumeSfx")), &value)) {
            mSeVolume = qBound(Cfg::kVolumeMin, value, Cfg::kVolumeMax);
        }
        const QJsonValue mutedValue = settings.value(QStringLiteral("muted"));
        if (mutedValue.isBool()) {
            mMuted = mutedValue.toBool();
        }
        const QJsonValue languageValue = settings.value(QStringLiteral("language"));
        if (languageValue.isString()) {
            mLanguage = normalizedLanguage(languageValue.toString());
        }
        if (readIntValue(settings.value(QStringLiteral("startDifficulty")), &value)) {
            mStartDifficulty = qBound(0, value, Cfg::kLevelCount - 1);
        }
    }

    if (migrate) {
        // FR-17：v1 无 schema 时只做一次性的默认 QSettings 迁移；
        // 旧注册表只补齐缺失字段，不覆盖 profile 中已有的有效值。
        QSettings legacy;
        if (legacy.status() == QSettings::NoError) {
            int oldValue = 0;
            bool ok = false;
            if (legacy.contains(QStringLiteral("highScore"))) {
                oldValue = legacy.value(QStringLiteral("highScore")).toInt(&ok);
                if (ok) {
                    mHighScore = qMax(mHighScore, qMax(0, oldValue));
                }
            }
            if (!root.value(QStringLiteral("coins")).isDouble()
                    && legacy.contains(QStringLiteral("coins"))) {
                oldValue = legacy.value(QStringLiteral("coins")).toInt(&ok);
                if (ok) {
                    mCoins = qBound(0, oldValue, Cfg::kMaxCoins);
                }
            }
        }

        if (!save()) {
            qDebug() << "[SAVE] migration failed";
        }
    }
}

// FR-17：先写 profile.json.tmp，再替换正式文件；任何一步失败都返回 false。
bool ScoreBoard::save() const
{
    QJsonArray topScores;
    for (int i = 0; i < mTop.size(); ++i) {
        QJsonObject entry;
        entry.insert(QStringLiteral("score"), mTop.at(i).score);
        entry.insert(QStringLiteral("date"), mTop.at(i).date);
        topScores.append(entry);
    }

    QJsonArray history;
    for (int i = 0; i < mHistory.size(); ++i) {
        QJsonObject entry;
        entry.insert(QStringLiteral("score"), mHistory.at(i).score);
        entry.insert(QStringLiteral("date"), mHistory.at(i).date);
        history.append(entry);
    }

    QJsonObject items;
    items.insert(QStringLiteral("shield"), mShield);
    items.insert(QStringLiteral("slow"), mSlow);

    QJsonObject settings;
    settings.insert(QStringLiteral("volumeBgm"), mBgmVolume);
    settings.insert(QStringLiteral("volumeSfx"), mSeVolume);
    settings.insert(QStringLiteral("muted"), mMuted);
    settings.insert(QStringLiteral("language"), mLanguage);
    settings.insert(QStringLiteral("startDifficulty"), mStartDifficulty);

    QJsonObject root;
    root.insert(QStringLiteral("schemaVersion"), Cfg::kSchemaVersion);
    root.insert(QStringLiteral("highScore"), mHighScore);
    root.insert(QStringLiteral("coins"), mCoins);
    root.insert(QStringLiteral("items"), items);
    root.insert(QStringLiteral("topScores"), topScores);
    root.insert(QStringLiteral("history"), history);
    root.insert(QStringLiteral("settings"), settings);

    const QByteArray payload = QJsonDocument(root).toJson(QJsonDocument::Indented);
    const QString path = profilePath();
    const QFileInfo info(path);
    if (!QDir().mkpath(info.absolutePath())) {
        return false;
    }

    const QString tempPath = path + QStringLiteral(".tmp");
    QFile temp(tempPath);
    if (!temp.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return false;
    }
    if (temp.write(payload) != payload.size() || !temp.flush()) {
        temp.close();
        QFile::remove(tempPath);
        return false;
    }
    temp.close();

    if (QFile::exists(path) && !QFile::remove(path)) {
        QFile::remove(tempPath);
        return false;
    }
    if (!QFile::rename(tempPath, path)) {
        QFile::remove(tempPath);
        return false;
    }
    return true;
}

int ScoreBoard::highScore() const
{
    return mHighScore;
}

int ScoreBoard::coins() const
{
    return mCoins;
}

// FR-20：0=护盾，1=缓降；非法类型按 0 处理。
int ScoreBoard::itemCount(int itemType) const
{
    if (itemType == ItemShield) {
        return mShield;
    }
    if (itemType == ItemSlow) {
        return mSlow;
    }
    return 0;
}

QVector<ScoreEntry> ScoreBoard::top10() const
{
    return mTop;
}

QVector<ScoreEntry> ScoreBoard::history() const
{
    return mHistory;
}

// FR-20：金币余额始终钳制在 [0, kMaxCoins]。
void ScoreBoard::addCoins(int delta)
{
    const qint64 next = static_cast<qint64>(mCoins) + static_cast<qint64>(delta);
    mCoins = static_cast<int>(qBound(static_cast<qint64>(0), next,
                                     static_cast<qint64>(Cfg::kMaxCoins)));
}

// FR-20 / FR-27：库存只允许 0..kMaxStock，非法道具类型直接忽略。
void ScoreBoard::addItem(int itemType, int delta)
{
    int* count = nullptr;
    if (itemType == ItemShield) {
        count = &mShield;
    } else if (itemType == ItemSlow) {
        count = &mSlow;
    } else {
        return;
    }

    const qint64 next = static_cast<qint64>(*count) + static_cast<qint64>(delta);
    *count = static_cast<int>(qBound(static_cast<qint64>(0), next,
                                     static_cast<qint64>(Cfg::kMaxStock)));
}

// FR-20：余额足够且库存未满才成交，本方法不写盘。
bool ScoreBoard::buyItem(int itemType)
{
    const int price = itemPrice(itemType);
    if (price <= 0) {
        return false;
    }
    if (mCoins < price || itemCount(itemType) >= Cfg::kMaxStock) {
        return false;
    }

    mCoins -= price;
    addItem(itemType, 1);
    return true;
}

// FR-20 / FR-27：本局使用道具只扣库存。
bool ScoreBoard::useItem(int itemType)
{
    if (itemCount(itemType) <= 0) {
        return false;
    }
    addItem(itemType, -1);
    return true;
}

int ScoreBoard::itemPrice(int itemType)
{
    if (itemType == ItemShield) {
        return Cfg::kShieldPrice;
    }
    if (itemType == ItemSlow) {
        return Cfg::kSlowPrice;
    }
    return 0;
}

// FR-14 / FR-19：维护 Top10、历史、最高分，并计算本局名次变化。
int ScoreBoard::submitScore(int score)
{
    if (score < 0) {
        score = 0;
    }

    // FR-23：0 分不入榜，也不计入历史；本局名次返回 0（面板显示“未上榜”）。
    if (score <= 0) {
        mLastRankDelta = 0;
        return 0;
    }

    // FR-23：名次变化 = 上一局的榜内名次 -> 本局名次；上一局不在榜则记为 0。
    int previousRank = 0;
    if (!mHistory.isEmpty()) {
        const int prevScore = mHistory.first().score;
        for (int i = 0; i < mTop.size(); ++i) {
            if (mTop.at(i).score == prevScore) {
                previousRank = i + 1;
                break;
            }
        }
    }

    // FR-19：先算新成绩的插入位置；同分必须排到已有同分之后（先到先排）。
    int insertAt = 0;
    while (insertAt < mTop.size() && mTop.at(insertAt).score >= score) {
        ++insertAt;
    }
    int newRank = 0;
    if (insertAt < Cfg::kTopCapacity) {
        newRank = insertAt + 1;
    }

    ScoreEntry entry;
    entry.score = score;
    entry.date = QDateTime::currentDateTime().toString(Qt::ISODate);

    if (newRank > 0) {
        mTop.insert(insertAt, entry);
        if (mTop.size() > Cfg::kTopCapacity) {
            mTop.resize(Cfg::kTopCapacity);
        }
    }

    // FR-14：历史保存最近 kHistoryCapacity 局，最新在前。
    mHistory.prepend(entry);
    while (mHistory.size() > Cfg::kHistoryCapacity) {
        mHistory.removeLast();
    }

    // FR-18：最高分只在超越旧最高分时更新。
    if (score > mHighScore) {
        mHighScore = score;
    }

    // FR-23：上一局与本局都在榜时给出名次变化（正数=上升，0=不变或首局）。
    mLastRankDelta = 0;
    if (newRank > 0 && previousRank > 0) {
        mLastRankDelta = previousRank - newRank;
    }
    return newRank;
}

int ScoreBoard::lastRankDelta() const
{
    return mLastRankDelta;
}

int ScoreBoard::bgmVolume() const
{
    return mBgmVolume;
}

int ScoreBoard::seVolume() const
{
    return mSeVolume;
}

bool ScoreBoard::muted() const
{
    return mMuted;
}

QString ScoreBoard::language() const
{
    return mLanguage;
}

int ScoreBoard::startDifficulty() const
{
    return mStartDifficulty;
}

// FR-15：设置修改都不自动写盘，由 Game 决定 save() 时机。
void ScoreBoard::setVolume(int bgm, int se)
{
    mBgmVolume = qBound(Cfg::kVolumeMin, bgm, Cfg::kVolumeMax);
    mSeVolume = qBound(Cfg::kVolumeMin, se, Cfg::kVolumeMax);
}

void ScoreBoard::setMuted(bool muted)
{
    mMuted = muted;
}

void ScoreBoard::setLanguage(const QString& lang)
{
    mLanguage = normalizedLanguage(lang);
}

void ScoreBoard::setStartDifficulty(int level)
{
    mStartDifficulty = qBound(0, level, Cfg::kLevelCount - 1);
}
