// 职责：商店余额、库存、价格与购买可用性的显示，仅发送购买和返回请求。
// 依赖：ui_panels.h、gameconfig.h、item.h、ScoreBoard::itemPrice()。
// 需求：FR-22、FR-13。
#include "ui_panels.h"
#include "gameconfig.h"
#include "item.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVariant>
#include <QVBoxLayout>

ShopPanel::ShopPanel(QWidget *parent)
    : UiPanel(parent)
{
    QLabel *titleLabel = new QLabel(this);
    titleLabel->setObjectName(QStringLiteral("titleLabel"));
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setFocusPolicy(Qt::NoFocus);
    QLabel *coinsLabel = new QLabel(this);
    coinsLabel->setObjectName(QStringLiteral("coinsLabel"));
    coinsLabel->setAlignment(Qt::AlignCenter);
    coinsLabel->setFocusPolicy(Qt::NoFocus);

    QLabel *shieldLabel = new QLabel(this);
    shieldLabel->setObjectName(QStringLiteral("shieldLabel"));
    shieldLabel->setWordWrap(true);
    shieldLabel->setFocusPolicy(Qt::NoFocus);
    QLabel *slowLabel = new QLabel(this);
    slowLabel->setObjectName(QStringLiteral("slowLabel"));
    slowLabel->setWordWrap(true);
    slowLabel->setFocusPolicy(Qt::NoFocus);

    QPushButton *shieldBuyButton = new QPushButton(this);
    shieldBuyButton->setObjectName(QStringLiteral("shieldBuyButton"));
    shieldBuyButton->setFocusPolicy(Qt::NoFocus);
    QPushButton *slowBuyButton = new QPushButton(this);
    slowBuyButton->setObjectName(QStringLiteral("slowBuyButton"));
    slowBuyButton->setFocusPolicy(Qt::NoFocus);
    QPushButton *backButton = new QPushButton(this);
    backButton->setObjectName(QStringLiteral("backButton"));
    backButton->setFocusPolicy(Qt::NoFocus);

    QHBoxLayout *shieldRow = new QHBoxLayout();
    shieldRow->setSpacing(12);
    shieldRow->addWidget(shieldLabel, 1);
    shieldRow->addWidget(shieldBuyButton);
    QHBoxLayout *slowRow = new QHBoxLayout();
    slowRow->setSpacing(12);
    slowRow->addWidget(slowLabel, 1);
    slowRow->addWidget(slowBuyButton);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(30, 52, 30, 46);
    layout->setSpacing(22);
    layout->addStretch();
    layout->addWidget(titleLabel);
    layout->addWidget(coinsLabel);
    layout->addSpacing(18);
    layout->addLayout(shieldRow);
    layout->addLayout(slowRow);
    layout->addSpacing(18);
    layout->addWidget(backButton);
    layout->addStretch();

    setProperty("coins", 0);
    setProperty("shieldStock", 0);
    setProperty("slowStock", 0);

    connect(shieldBuyButton, &QPushButton::clicked, this, [this]() {
        emit buyRequested(static_cast<int>(ItemShield));
    });
    connect(slowBuyButton, &QPushButton::clicked, this, [this]() {
        emit buyRequested(static_cast<int>(ItemSlow));
    });
    connect(backButton, &QPushButton::clicked, this, &ShopPanel::backRequested);

    retranslateUi();
}

void ShopPanel::setState(int coins, int shield, int slow)
{
    setProperty("coins", coins);
    setProperty("shieldStock", shield);
    setProperty("slowStock", slow);
    retranslateUi();
}

void ShopPanel::retranslateUi()
{
    const int coins = property("coins").toInt();
    const int shieldStock = property("shieldStock").toInt();
    const int slowStock = property("slowStock").toInt();
    const int shieldPrice = ScoreBoard::itemPrice(static_cast<int>(ItemShield));
    const int slowPrice = ScoreBoard::itemPrice(static_cast<int>(ItemSlow));

    findChild<QLabel *>(QStringLiteral("titleLabel"))->setText(tr("商店"));
    findChild<QLabel *>(QStringLiteral("coinsLabel"))->setText(tr("金币：%1").arg(coins));
    findChild<QLabel *>(QStringLiteral("shieldLabel"))->setText(
        tr("护盾：库存 %1/%2，价格 %3 金币")
            .arg(shieldStock)
            .arg(Cfg::kMaxStock)
            .arg(shieldPrice));
    findChild<QLabel *>(QStringLiteral("slowLabel"))->setText(
        tr("缓降：库存 %1/%2，价格 %3 金币")
            .arg(slowStock)
            .arg(Cfg::kMaxStock)
            .arg(slowPrice));

    QPushButton *shieldBuyButton =
        findChild<QPushButton *>(QStringLiteral("shieldBuyButton"));
    QPushButton *slowBuyButton =
        findChild<QPushButton *>(QStringLiteral("slowBuyButton"));
    shieldBuyButton->setText(tr("购买护盾"));
    slowBuyButton->setText(tr("购买缓降"));
    shieldBuyButton->setEnabled(coins >= shieldPrice && shieldStock < Cfg::kMaxStock);
    slowBuyButton->setEnabled(coins >= slowPrice && slowStock < Cfg::kMaxStock);
    findChild<QPushButton *>(QStringLiteral("backButton"))->setText(tr("返回"));
}
