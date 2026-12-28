// 职责：显示玩法、按键与道具帮助，仅发送返回请求。
// 依赖：ui_panels.h、gameconfig.h、item.h、ScoreBoard::itemPrice()。
// 需求：FR-25、FR-13。
#include "ui_panels.h"
#include "gameconfig.h"
#include "item.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

HelpPanel::HelpPanel(QWidget *parent)
    : UiPanel(parent)
{
    QLabel *titleLabel = new QLabel(this);
    titleLabel->setObjectName(QStringLiteral("titleLabel"));
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setFocusPolicy(Qt::NoFocus);

    QLabel *gameplayLabel = new QLabel(this);
    gameplayLabel->setObjectName(QStringLiteral("gameplayLabel"));
    gameplayLabel->setWordWrap(true);
    gameplayLabel->setFocusPolicy(Qt::NoFocus);
    QLabel *controlsLabel = new QLabel(this);
    controlsLabel->setObjectName(QStringLiteral("controlsLabel"));
    controlsLabel->setWordWrap(true);
    controlsLabel->setFocusPolicy(Qt::NoFocus);
    QLabel *itemsLabel = new QLabel(this);
    itemsLabel->setObjectName(QStringLiteral("itemsLabel"));
    itemsLabel->setWordWrap(true);
    itemsLabel->setFocusPolicy(Qt::NoFocus);

    QPushButton *backButton = new QPushButton(this);
    backButton->setObjectName(QStringLiteral("backButton"));
    backButton->setFocusPolicy(Qt::NoFocus);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(34, 46, 34, 40);
    layout->setSpacing(22);
    layout->addWidget(titleLabel);
    layout->addSpacing(18);
    layout->addWidget(gameplayLabel);
    layout->addWidget(controlsLabel);
    layout->addWidget(itemsLabel);
    layout->addStretch();
    layout->addWidget(backButton);

    connect(backButton, &QPushButton::clicked, this, &HelpPanel::backRequested);
    retranslateUi();
}

void HelpPanel::retranslateUi()
{
    findChild<QLabel *>(QStringLiteral("titleLabel"))->setText(tr("帮助"));
    findChild<QLabel *>(QStringLiteral("gameplayLabel"))->setText(
        tr("玩法：按空格或鼠标左键让小鸟起跳，穿过管道即可得分。"));
    findChild<QLabel *>(QStringLiteral("controlsLabel"))->setText(
        tr("按键：空格/左键起跳；P 或 Esc 暂停；Esc 返回；初始界面按 Esc 退出；S 打开商店；H 打开帮助；Shift 使用缓降。"));
    findChild<QLabel *>(QStringLiteral("itemsLabel"))->setText(
        tr("道具：护盾 %1 金币，可抵挡一次碰撞；缓降 %2 金币，可让画面进入 3 秒慢动作；"
           "每通过 5 根管道出现奖励球，碰到随机获得一个道具。每种道具库存上限为 %3。")
            .arg(ScoreBoard::itemPrice(static_cast<int>(ItemShield)))
            .arg(ScoreBoard::itemPrice(static_cast<int>(ItemSlow)))
            .arg(Cfg::kMaxStock));
    findChild<QPushButton *>(QStringLiteral("backButton"))->setText(tr("返回"));
}
