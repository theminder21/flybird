// 职责：实现所有面板的共同外观、固定尺寸与打开/关闭行为。
// 依赖：ui_panels.h、gameconfig.h；仅使用 Qt Widgets 与 stylesheet。
// 需求：界面通用约定；关联 FR-02/04/10/15/22/23/25。
#include "ui_panels.h"
#include "gameconfig.h"

UiPanel::UiPanel(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(Cfg::kSceneW, Cfg::kSceneH);
    setFocusPolicy(Qt::NoFocus);

    // 冻结头文件未声明 paintEvent，使用等效的半透明样式背景，不扩展接口。
    setAttribute(Qt::WA_StyledBackground, true);
    setStyleSheet(QStringLiteral(
        "UiPanel { background-color: rgba(10, 15, 25, 150); }"
        "QLabel { color: white; background: transparent; font-size: 16px; }"
        "QLabel#titleLabel { font-size: 30px; font-weight: bold; }"
        "QPushButton {"
        " color: white; background-color: #2E6FA8; border: none;"
        " border-radius: 6px; min-height: 36px; padding: 0 14px; font-size: 16px;"
        "}"
        "QPushButton:hover { background-color: #3A82BE; }"
        "QPushButton:pressed { background-color: #255B88; }"
        "QPushButton:disabled { color: #B8C0C8; background-color: #46515C; }"
        "QSlider { background: transparent; min-height: 28px; }"
        "QSlider::groove:horizontal {"
        " height: 6px; background: #46515C; border-radius: 3px;"
        "}"
        "QSlider::sub-page:horizontal { background: #2E6FA8; border-radius: 3px; }"
        "QSlider::handle:horizontal {"
        " width: 16px; margin: -5px 0; background: white; border-radius: 8px;"
        "}"
        "QComboBox {"
        " color: white; background-color: #243447; border: 1px solid #60758A;"
        " border-radius: 4px; min-height: 30px; padding: 0 8px;"
        "}"
        "QComboBox QAbstractItemView {"
        " color: white; background-color: #243447; selection-background-color: #2E6FA8;"
        "}"
        "QCheckBox { color: white; background: transparent; font-size: 16px; }"
        "QCheckBox::indicator { width: 16px; height: 16px; }"));
    hide();
}

void UiPanel::open()
{
    show();
    raise();
}

void UiPanel::close()
{
    hide();
}
