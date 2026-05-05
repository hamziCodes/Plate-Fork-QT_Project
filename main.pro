QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    add_recipe.cpp \
    cook_timer.cpp \
    dialog.cpp \
    logo_timeddialog.cpp \
    main.cpp \
    recipe.cpp \
    stock_shahzaib.cpp

HEADERS += \
    add_recipe.h \
    cook_timer.h \
    dialog.h \
    logo_timeddialog.h \
    recipe.h \
    stock_shahzaib.h

FORMS += \
    add_recipe.ui \
    cook_timer.ui \
    dialog.ui \
    logo_timeddialog.ui \
    recipe.ui \
    stock_shahzaib.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    artboards.qrc \
    img.qrc \
    logo_img_test.qrc \
    playandpause.qrc \
    tempimg.qrc
