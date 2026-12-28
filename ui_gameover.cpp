// 职责：显示单局结果与名次变化，并发送重开、菜单、排行榜和商店请求。
// 依赖：ui_panels.h、Qt Widgets 布局与控件。
// 需求：FR-04、FR-23、FR-13。
#include "ui_panels.h"

#include <QLabel>
#include <QPushButton>
#include <QVariant>
#include <QVBoxLayout>

GameOverPanel::GameOverPanel(QWidget *parent)
    : UiPanel(parent)
{
    QLabel *titleLabel = new QLabel(this);
    titleLabel->setObjectName(QStringLiteral("titleLabel"));
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setFocusPolicy(Qt::NoFocus);

    QLabel *scoreLabel = new QLabel(this);
    scoreLabel->setObjectName(QStringLiteral("scoreLabel"));
    scoreLabel->setAlignment(Qt::AlignCenter);
    scoreLabel->setFocusPolicy(Qt::NoFocus);
    QLabel *bestLabel = new QLabel(this);
    bestLabel->setObjectName(QStringLiteral("bestLabel"));
    bestLabel->setAlignment(Qt::AlignCenter);
    bestLabel->setFocusPolicy(Qt::NoFocus);
    QLabel *coinsLabel = new QLabel(this);
    coinsLabel->setObjectName(QStringLiteral("coinsLabel"));
    coinsLabel->setAlignment(Qt::AlignCenter);
    coinsLabel->setFocusPolicy(Qt::NoFocus);
    QLabel *rankLabel = new QLabel(this);
    rankLabel->setObjectName(QStringLiteral("rankResultLabel"));
    rankLabel->setAlignment(Qt::AlignCenter);
    rankLabel->setFocusPolicy(Qt::NoFocus);

    QPushButton *restartButton = new QPushButton(this);
    restartButton->setObjectName(QStringLiteral("restartButton"));
    restartButton->setFocusPolicy(Qt::NoFocus);
    QPushButton *menuButton = new QPushButton(this);
    menuButton->setObjectName(QStringLiteral("menuButton"));
    menuButton->setFocusPolicy(Qt::NoFocus);
    QPushButton *rankButton = new QPushButton(this);
    rankButton->setObjectName(QStringLiteral("rankButton"));
    rankButton->setFocusPolicy(Qt::NoFocus);
    QPushButton *shopButton = new QPushButton(this);
    shopButton->setObjectName(QStringLiteral("shopButton"));
    shopButton->setFocusPolicy(Qt::NoFocus);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(40, 54, 40, 48);
    layout->setSpacing(14);
    layout->addStretch();
    layout->addWidget(titleLabel);
    layout->addSpacing(12);
    layout->addWidget(scoreLabel);
    layout->addWidget(bestLabel);
    layout->addWidget(coinsLabel);
    layout->addWidget(rankLabel);
    layout->addSpacing(20);
    layout->addWidget(restartButton);
    layout->addWidget(menuButton);
    layout->addWidget(rankButton);
    layout->addWidget(shopButton);
    layout->addStretch();

    setProperty("score", 0);
    setProperty("bestScore", 0);
    setProperty("coins", 0);
    setProperty("rank", 0);
    setProperty("rankDelta", 0);
    setProperty("newRecord", false);

    connect(restartButton, &QPushButton::clicked, this, &GameOverPanel::restartRequested);
    connect(menuButton, &QPushButton::clicked, this, &GameOverPanel::menuRequested);
    connect(rankButton, &QPushButton::clicked, this, &GameOverPanel::rankRequested);
    connect(shopButton, &QPushButton::clicked, this, &GameOverPanel::shopRequested);

    retranslateUi();
}

void GameOverPanel::setResult(int score, int best, int coins, int rank, int rankDelta)
{
    setProperty("score", score);
    setProperty("bestScore", best);
    setProperty("coins", coins);
    setProperty("rank", rank);
    setProperty("rankDelta", rankDelta);
    retranslateUi();
}

void GameOverPanel::setNewRecord(bool isNew)
{
    setProperty("newRecord", isNew);
    retranslateUi();
}

void GameOverPanel::retranslateUi()
{
    findChild<QLabel *>(QStringLiteral("titleLabel"))->setText(
        property("newRecord").toBool() ? tr("游戏结束（新纪录）") : tr("游戏结束"));
    findChild<QLabel *>(QStringLiteral("scoreLabel"))->setText(
        tr("本局得分：%1").arg(property("score").toInt()));
    findChild<QLabel *>(QStringLiteral("bestLabel"))->setText(
        tr("最高分：%1").arg(property("bestScore").toInt()));
    findChild<QLabel *>(QStringLiteral("coinsLabel"))->setText(
        tr("金币：%1").arg(property("coins").toInt()));

    const int rank = property("rank").toInt();
    const int rankDelta = property("rankDelta").toInt();
    QString rankText;
    if (rank <= 0)
        rankText = tr("未上榜");
    else if (rankDelta > 0)
        rankText = tr("第 %1 名（↑%2）").arg(rank).arg(rankDelta);
    else if (rankDelta < 0)
        rankText = tr("第 %1 名（↓%2）").arg(rank).arg(-rankDelta);
    else
        rankText = tr("第 %1 名").arg(rank);
    findChild<QLabel *>(QStringLiteral("rankResultLabel"))->setText(rankText);

    findChild<QPushButton *>(QStringLiteral("restartButton"))->setText(tr("重开"));
    findChild<QPushButton *>(QStringLiteral("menuButton"))->setText(tr("主菜单"));
    findChild<QPushButton *>(QStringLiteral("rankButton"))->setText(tr("排行榜"));
    findChild<QPushButton *>(QStringLiteral("shopButton"))->setText(tr("商店"));
}
