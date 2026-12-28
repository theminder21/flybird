QT += core gui widgets multimedia
CONFIG += c++11
TEMPLATE = app
TARGET = flyBrid

SOURCES += main.cpp \
           game.cpp \
           scoreboard.cpp \
           bird.cpp \
           pipe.cpp \
           pipespawner.cpp \
           rewardball.cpp \
           item.cpp \
           audio.cpp \
           ui_panel_base.cpp \
           ui_start.cpp \
           ui_gameover.cpp \
           ui_pause.cpp \
           ui_shop.cpp \
           ui_rank.cpp \
           ui_help.cpp \
           ui_settings.cpp

HEADERS += game.h \
           gamestate.h \
           gameconfig.h \
           scoreboard.h \
           bird.h \
           pipe.h \
           pipespawner.h \
           rewardball.h \
           item.h \
           audio.h \
           ui_panels.h

RESOURCES += qrc.qrc \
             i18n/i18n.qrc

RC_ICONS = assets/appicon.ico
