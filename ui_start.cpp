// 职责：初始界面的数据显示与入口信号，不负责状态迁移或存档读取。
// 依赖：ui_panels.h、Qt Widgets 布局与控件。
// 需求：FR-02、FR-03、FR-13。
#include "ui_panels.h"

#include <QLabel>
#include <QPushButton>
#include <QVariant>
#include <QVBoxLayout>

StartPanel::StartPanel(QWidget *parent)
    : UiPanel(parent)
{
    QLabel *titleLabel = new QLabel(this);
    titleLabel->setObjectName(QStringLiteral("titleLabel"));
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet(QStringLiteral("font-size: 44px; font-weight: bold;"));
    titleLabel->setFocusPolicy(Qt::NoFocus);

    QLabel *bestLabel = new QLabel(this);
    bestLabel->setObjectName(QStringLiteral("bestLabel"));
    bestLabel->setAlignment(Qt::AlignCenter);
    bestLabel->setFocusPolicy(Qt::NoFocus);

    QLabel *coinsLabel = new QLabel(this);
    coinsLabel->setObjectName(QStringLiteral("coinsLabel"));
    coinsLabel->setAlignment(Qt::AlignCenter);
    coinsLabel->setFocusPolicy(Qt::NoFocus);

    QLabel *hintLabel = new QLabel(this);
    hintLabel->setObjectName(QStringLiteral("hintLabel"));
    hintLabel->setAlignment(Qt::AlignCenter);
    hintLabel->setFocusPolicy(Qt::NoFocus);

    QPushButton *startButton = new QPushButton(this);
    startButton->setObjectName(QStringLiteral("startButton"));
    startButton->setFocusPolicy(Qt::NoFocus);
    QPushButton *shopButton = new QPushButton(this);
    shopButton->setObjectName(QStringLiteral("shopButton"));
    shopButton->setFocusPolicy(Qt::NoFocus);
    QPushButton *rankButton = new QPushButton(this);
    rankButton->setObjectName(QStringLiteral("rankButton"));
    rankButton->setFocusPolicy(Qt::NoFocus);
    QPushButton *helpButton = new QPushButton(this);
    helpButton->setObjectName(QStringLiteral("helpButton"));
    helpButton->setFocusPolicy(Qt::NoFocus);
    QPushButton *settingsButton = new QPushButton(this);
    settingsButton->setObjectName(QStringLiteral("settingsButton"));
    settingsButton->setFocusPolicy(Qt::NoFocus);
    QPushButton *quitButton = new QPushButton(this);
    quitButton->setObjectName(QStringLiteral("quitButton"));
    quitButton->setFocusPolicy(Qt::NoFocus);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(40, 32, 40, 28);
    layout->setSpacing(9);
    layout->addStretch();
    layout->addWidget(titleLabel);
    layout->addWidget(bestLabel);
    layout->addWidget(coinsLabel);
    layout->addWidget(hintLabel);
    layout->addSpacing(8);
    layout->addWidget(startButton);
    layout->addWidget(shopButton);
    layout->addWidget(rankButton);
    layout->addWidget(helpButton);
    layout->addWidget(settingsButton);
    layout->addWidget(quitButton);
    layout->addStretch();

    setProperty("bestScore", 0);
    setProperty("coins", 0);

    connect(startButton, &QPushButton::clicked, this, &StartPanel::startRequested);
    connect(shopButton, &QPushButton::clicked, this, &StartPanel::shopRequested);
    connect(rankButton, &QPushButton::clicked, this, &StartPanel::rankRequested);
    connect(helpButton, &QPushButton::clicked, this, &StartPanel::helpRequested);
    connect(settingsButton, &QPushButton::clicked, this, &StartPanel::settingsRequested);
    connect(quitButton, &QPushButton::clicked, this, &StartPanel::quitRequested);

    retranslateUi();
}

void StartPanel::setBestScore(int best)
{
    setProperty("bestScore", best);
    QLabel *label = findChild<QLabel *>(QStringLiteral("bestLabel"));
    if (label)
        label->setText(tr("最高分：%1").arg(best));
}

void StartPanel::setCoins(int coins)
{
    setProperty("coins", coins);
    QLabel *label = findChild<QLabel *>(QStringLiteral("coinsLabel"));
    if (label)
        label->setText(tr("金币：%1").arg(coins));
}

void StartPanel::retranslateUi()
{
    QLabel *titleLabel = findChild<QLabel *>(QStringLiteral("titleLabel"));
    QLabel *bestLabel = findChild<QLabel *>(QStringLiteral("bestLabel"));
    QLabel *coinsLabel = findChild<QLabel *>(QStringLiteral("coinsLabel"));
    QLabel *hintLabel = findChild<QLabel *>(QStringLiteral("hintLabel"));
    titleLabel->setText(tr("FLYBIRD"));
    bestLabel->setText(tr("最高分：%1").arg(property("bestScore").toInt()));
    coinsLabel->setText(tr("金币：%1").arg(property("coins").toInt()));
    hintLabel->setText(tr("空格开始"));

    findChild<QPushButton *>(QStringLiteral("startButton"))->setText(tr("开始"));
    findChild<QPushButton *>(QStringLiteral("shopButton"))->setText(tr("商店"));
    findChild<QPushButton *>(QStringLiteral("rankButton"))->setText(tr("排行榜"));
    findChild<QPushButton *>(QStringLiteral("helpButton"))->setText(tr("帮助"));
    findChild<QPushButton *>(QStringLiteral("settingsButton"))->setText(tr("设置"));
    findChild<QPushButton *>(QStringLiteral("quitButton"))->setText(tr("退出"));
}
