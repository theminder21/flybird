// 职责：显示并编辑音量、静音、语言与起始难度，仅发送设置变更请求。
// 依赖：ui_panels.h、gameconfig.h、Qt Widgets 控件与 QSignalBlocker。
// 需求：FR-15、FR-13。
#include "ui_panels.h"
#include "gameconfig.h"

#include <QCheckBox>
#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSignalBlocker>
#include <QSlider>
#include <QVariant>
#include <QVBoxLayout>

SettingsPanel::SettingsPanel(QWidget *parent)
    : UiPanel(parent)
{
    QLabel *titleLabel = new QLabel(this);
    titleLabel->setObjectName(QStringLiteral("titleLabel"));
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setFocusPolicy(Qt::NoFocus);

    QLabel *bgmLabel = new QLabel(this);
    bgmLabel->setObjectName(QStringLiteral("bgmLabel"));
    bgmLabel->setFocusPolicy(Qt::NoFocus);
    QLabel *seLabel = new QLabel(this);
    seLabel->setObjectName(QStringLiteral("seLabel"));
    seLabel->setFocusPolicy(Qt::NoFocus);
    QLabel *languageLabel = new QLabel(this);
    languageLabel->setObjectName(QStringLiteral("languageLabel"));
    languageLabel->setFocusPolicy(Qt::NoFocus);
    QLabel *difficultyLabel = new QLabel(this);
    difficultyLabel->setObjectName(QStringLiteral("difficultyLabel"));
    difficultyLabel->setFocusPolicy(Qt::NoFocus);

    QSlider *bgmSlider = new QSlider(Qt::Horizontal, this);
    bgmSlider->setObjectName(QStringLiteral("bgmSlider"));
    bgmSlider->setRange(0, 100);
    bgmSlider->setFocusPolicy(Qt::NoFocus);
    QSlider *seSlider = new QSlider(Qt::Horizontal, this);
    seSlider->setObjectName(QStringLiteral("seSlider"));
    seSlider->setRange(0, 100);
    seSlider->setFocusPolicy(Qt::NoFocus);

    QCheckBox *mutedCheckBox = new QCheckBox(this);
    mutedCheckBox->setObjectName(QStringLiteral("mutedCheckBox"));
    mutedCheckBox->setFocusPolicy(Qt::NoFocus);

    QComboBox *languageCombo = new QComboBox(this);
    languageCombo->setObjectName(QStringLiteral("languageCombo"));
    languageCombo->setFocusPolicy(Qt::NoFocus);
    languageCombo->addItem(QString(), QStringLiteral("zh_CN"));
    languageCombo->addItem(QString(), QStringLiteral("en_US"));

    QComboBox *difficultyCombo = new QComboBox(this);
    difficultyCombo->setObjectName(QStringLiteral("difficultyCombo"));
    difficultyCombo->setFocusPolicy(Qt::NoFocus);
    for (int i = 0; i < Cfg::kLevelCount; ++i)
        difficultyCombo->addItem(QString(), i);

    // 制作组名单（显示在设置界面底部）
    QLabel *creditsLabel = new QLabel(this);
    creditsLabel->setObjectName(QStringLiteral("creditsLabel"));
    creditsLabel->setAlignment(Qt::AlignCenter);
    creditsLabel->setWordWrap(true);
    creditsLabel->setFocusPolicy(Qt::NoFocus);
    creditsLabel->setStyleSheet(QStringLiteral("font-size: 12px; color: #C3D3E3;"));

    QPushButton *backButton = new QPushButton(this);
    backButton->setObjectName(QStringLiteral("backButton"));
    backButton->setFocusPolicy(Qt::NoFocus);

    QHBoxLayout *bgmRow = new QHBoxLayout();
    bgmRow->addWidget(bgmLabel);
    bgmRow->addWidget(bgmSlider, 1);
    QHBoxLayout *seRow = new QHBoxLayout();
    seRow->addWidget(seLabel);
    seRow->addWidget(seSlider, 1);
    QHBoxLayout *languageRow = new QHBoxLayout();
    languageRow->addWidget(languageLabel);
    languageRow->addWidget(languageCombo, 1);
    QHBoxLayout *difficultyRow = new QHBoxLayout();
    difficultyRow->addWidget(difficultyLabel);
    difficultyRow->addWidget(difficultyCombo, 1);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(34, 46, 34, 40);
    layout->setSpacing(22);
    layout->addWidget(titleLabel);
    layout->addSpacing(18);
    layout->addLayout(bgmRow);
    layout->addLayout(seRow);
    layout->addWidget(mutedCheckBox);
    layout->addLayout(languageRow);
    layout->addLayout(difficultyRow);
    layout->addSpacing(10);
    layout->addWidget(creditsLabel);
    layout->addStretch();
    layout->addWidget(backButton);

    retranslateUi();

    connect(bgmSlider, &QSlider::valueChanged, this, [this, seSlider](int value) {
        emit volumeChanged(value, seSlider->value());
    });
    connect(seSlider, &QSlider::valueChanged, this, [this, bgmSlider](int value) {
        emit volumeChanged(bgmSlider->value(), value);
    });
    connect(mutedCheckBox, &QCheckBox::toggled, this, [this](bool checked) {
        emit mutedChanged(checked);
    });
    connect(languageCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this, languageCombo](int) {
                emit languageChanged(languageCombo->currentData().toString());
            });
    connect(difficultyCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this, difficultyCombo](int) {
                emit difficultyChanged(difficultyCombo->currentData().toInt());
            });
    connect(backButton, &QPushButton::clicked, this, &SettingsPanel::backRequested);
}

void SettingsPanel::setValues(int bgm, int se, bool muted,
                              const QString& lang, int difficulty)
{
    QSlider *bgmSlider = findChild<QSlider *>(QStringLiteral("bgmSlider"));
    QSlider *seSlider = findChild<QSlider *>(QStringLiteral("seSlider"));
    QCheckBox *mutedCheckBox = findChild<QCheckBox *>(QStringLiteral("mutedCheckBox"));
    QComboBox *languageCombo = findChild<QComboBox *>(QStringLiteral("languageCombo"));
    QComboBox *difficultyCombo = findChild<QComboBox *>(QStringLiteral("difficultyCombo"));

    const QSignalBlocker blockBgm(bgmSlider);
    const QSignalBlocker blockSe(seSlider);
    const QSignalBlocker blockMuted(mutedCheckBox);
    const QSignalBlocker blockLanguage(languageCombo);
    const QSignalBlocker blockDifficulty(difficultyCombo);

    bgmSlider->setValue(bgm);
    seSlider->setValue(se);
    mutedCheckBox->setChecked(muted);

    const int languageIndex = languageCombo->findData(lang);
    languageCombo->setCurrentIndex(languageIndex >= 0 ? languageIndex : 0);
    const int difficultyIndex = difficultyCombo->findData(difficulty);
    difficultyCombo->setCurrentIndex(difficultyIndex >= 0 ? difficultyIndex : 0);
}

void SettingsPanel::retranslateUi()
{
    findChild<QLabel *>(QStringLiteral("titleLabel"))->setText(tr("设置"));
    findChild<QLabel *>(QStringLiteral("bgmLabel"))->setText(tr("BGM 音量"));
    findChild<QLabel *>(QStringLiteral("seLabel"))->setText(tr("音效音量"));
    findChild<QLabel *>(QStringLiteral("languageLabel"))->setText(tr("语言"));
    findChild<QLabel *>(QStringLiteral("difficultyLabel"))->setText(tr("起始难度"));
    findChild<QCheckBox *>(QStringLiteral("mutedCheckBox"))->setText(tr("静音"));
    findChild<QPushButton *>(QStringLiteral("backButton"))->setText(tr("返回"));
    findChild<QLabel *>(QStringLiteral("creditsLabel"))->setText(tr(
        "制作组\n李一叮（项目经理） · 刘海岳（OOP 架构师）\n"
        "刘中瑞（桌面开发） · 徐宇拓（桌面开发）\n"
        "杨城龙（资源设计师） · 白瑞熙（测试工程师）"));

    QComboBox *languageCombo = findChild<QComboBox *>(QStringLiteral("languageCombo"));
    QComboBox *difficultyCombo = findChild<QComboBox *>(QStringLiteral("difficultyCombo"));
    const QSignalBlocker blockLanguage(languageCombo);
    const QSignalBlocker blockDifficulty(difficultyCombo);
    languageCombo->setItemText(0, tr("中文"));
    languageCombo->setItemText(1, tr("English"));
    for (int i = 0; i < Cfg::kLevelCount; ++i)
        difficultyCombo->setItemText(i, tr("%1").arg(i));
}
