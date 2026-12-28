// 职责：暂停界面的显示与继续、重开、返回主菜单请求。
// 依赖：ui_panels.h、Qt Widgets 布局与控件。
// 需求：FR-10、FR-13。
#include "ui_panels.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

PausePanel::PausePanel(QWidget *parent)
    : UiPanel(parent)
{
    QLabel *titleLabel = new QLabel(this);
    titleLabel->setObjectName(QStringLiteral("titleLabel"));
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setFocusPolicy(Qt::NoFocus);

    QPushButton *resumeButton = new QPushButton(this);
    resumeButton->setObjectName(QStringLiteral("resumeButton"));
    resumeButton->setFocusPolicy(Qt::NoFocus);
    QPushButton *restartButton = new QPushButton(this);
    restartButton->setObjectName(QStringLiteral("restartButton"));
    restartButton->setFocusPolicy(Qt::NoFocus);
    QPushButton *menuButton = new QPushButton(this);
    menuButton->setObjectName(QStringLiteral("menuButton"));
    menuButton->setFocusPolicy(Qt::NoFocus);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(48, 60, 48, 60);
    layout->setSpacing(16);
    layout->addStretch();
    layout->addWidget(titleLabel);
    layout->addSpacing(24);
    layout->addWidget(resumeButton);
    layout->addWidget(restartButton);
    layout->addWidget(menuButton);
    layout->addStretch();

    connect(resumeButton, &QPushButton::clicked, this, &PausePanel::resumeRequested);
    connect(restartButton, &QPushButton::clicked, this, &PausePanel::restartRequested);
    connect(menuButton, &QPushButton::clicked, this, &PausePanel::menuRequested);

    retranslateUi();
}

void PausePanel::retranslateUi()
{
    findChild<QLabel *>(QStringLiteral("titleLabel"))->setText(tr("已暂停"));
    findChild<QPushButton *>(QStringLiteral("resumeButton"))->setText(tr("继续"));
    findChild<QPushButton *>(QStringLiteral("restartButton"))->setText(tr("重开"));
    findChild<QPushButton *>(QStringLiteral("menuButton"))->setText(tr("返回主菜单"));
}
