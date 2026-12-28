// 职责：按 ScoreBoard 提供的顺序显示前十名、空榜提示与返回请求。
// 依赖：ui_panels.h、gameconfig.h、ScoreEntry。
// 需求：FR-23、FR-13。
#include "ui_panels.h"
#include "gameconfig.h"

#include <QLabel>
#include <QPushButton>
#include <QVariant>
#include <QVBoxLayout>

RankPanel::RankPanel(QWidget *parent)
    : UiPanel(parent)
{
    QLabel *titleLabel = new QLabel(this);
    titleLabel->setObjectName(QStringLiteral("titleLabel"));
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setFocusPolicy(Qt::NoFocus);

    QLabel *emptyLabel = new QLabel(this);
    emptyLabel->setObjectName(QStringLiteral("emptyLabel"));
    emptyLabel->setAlignment(Qt::AlignCenter);
    emptyLabel->setFocusPolicy(Qt::NoFocus);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(34, 38, 34, 32);
    layout->setSpacing(8);
    layout->addWidget(titleLabel);
    layout->addSpacing(14);
    layout->addWidget(emptyLabel);

    for (int i = 0; i < Cfg::kTopCapacity; ++i) {
        QLabel *row = new QLabel(this);
        row->setObjectName(QStringLiteral("rankRow%1").arg(i));
        row->setStyleSheet(QStringLiteral("font-size: 15px;"));
        row->setFocusPolicy(Qt::NoFocus);
        row->setProperty("valid", false);
        row->hide();
        layout->addWidget(row);
    }

    QPushButton *backButton = new QPushButton(this);
    backButton->setObjectName(QStringLiteral("backButton"));
    backButton->setFocusPolicy(Qt::NoFocus);
    layout->addStretch();
    layout->addWidget(backButton);

    setProperty("entryCount", 0);
    connect(backButton, &QPushButton::clicked, this, &RankPanel::backRequested);
    retranslateUi();
}

void RankPanel::setEntries(const QVector<ScoreEntry>& entries)
{
    const int count = qMin(static_cast<int>(entries.size()), Cfg::kTopCapacity);
    setProperty("entryCount", count);
    findChild<QLabel *>(QStringLiteral("emptyLabel"))->setVisible(count == 0);

    for (int i = 0; i < Cfg::kTopCapacity; ++i) {
        QLabel *row = findChild<QLabel *>(QStringLiteral("rankRow%1").arg(i));
        const bool valid = i < count;
        row->setProperty("valid", valid);
        row->setVisible(valid);
        if (!valid) {
            row->clear();
            continue;
        }

        const ScoreEntry& entry = entries.at(i);
        const QString date = entry.date.section(QLatin1Char('T'), 0, 0);
        row->setProperty("score", entry.score);
        row->setProperty("date", entry.date);
        row->setText(tr("%1. %2 分 %3").arg(i + 1).arg(entry.score).arg(date));
    }
}

void RankPanel::retranslateUi()
{
    findChild<QLabel *>(QStringLiteral("titleLabel"))->setText(tr("排行榜"));
    findChild<QLabel *>(QStringLiteral("emptyLabel"))->setText(tr("暂无记录"));
    findChild<QLabel *>(QStringLiteral("emptyLabel"))->setVisible(
        property("entryCount").toInt() == 0);
    findChild<QPushButton *>(QStringLiteral("backButton"))->setText(tr("返回"));

    for (int i = 0; i < Cfg::kTopCapacity; ++i) {
        QLabel *row = findChild<QLabel *>(QStringLiteral("rankRow%1").arg(i));
        const bool valid = row->property("valid").toBool();
        row->setVisible(valid);
        if (!valid) {
            row->clear();
            continue;
        }
        const QString isoDate = row->property("date").toString();
        const QString date = isoDate.section(QLatin1Char('T'), 0, 0);
        row->setText(tr("%1. %2 分 %3")
                         .arg(i + 1)
                         .arg(row->property("score").toInt())
                         .arg(date));
    }
}
