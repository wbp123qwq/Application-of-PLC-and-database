QT += core gui sql widgets

CONFIG -= static

CONFIG += c++17

SOURCES += \
    main.cpp \
    mysqlmanager.cpp \
    plcbusinesslogic.cpp \
    plcuicontrolcreator.cpp \
    plcuilayoutmanager.cpp \
    widget.cpp \
    $$PWD/snap7.cpp

HEADERS += \
    Employee.h \
    mysqlmanager.h \
    plcbusinesslogic.h \
    plcuicontrolcreator.h \
    plcuilayoutmanager.h \
    widget.h \
    $$PWD/snap7.h

FORMS += \
    widget.ui

win32:CONFIG(release, debug|release): {
    LIBS += -L$$OUT_PWD/release/ -lsnap7
}
else:win32:CONFIG(debug, debug|release): {
    LIBS += -L$$OUT_PWD/debug/ -lsnap7
}
else:unix: {
    LIBS += -L$$PWD/../ -lsnap7
}

CONFIG += moc

INCLUDEPATH += \
    $$PWD

DEPENDPATH += \
    $$PWD

exists($$PWD/include) {
    INCLUDEPATH += $$PWD/include
    DEPENDPATH += $$PWD/include
}

win32:CONFIG(release, debug|release): {
    exists($$PWD/snap7.dll) {
        COPIES += Snap7ReleaseDll
        Snap7ReleaseDll.files = $$PWD/snap7.dll
        Snap7ReleaseDll.path = $$OUT_PWD/release
    }
}
else:win32:CONFIG(debug, debug|release): {
    exists($$PWD/snap7d.dll) {
        COPIES += Snap7DebugDll
        Snap7DebugDll.files = $$PWD/snap7d.dll
        Snap7DebugDll.path = $$OUT_PWD/debug
    }
}

qnx: target.path = /tmp/$${TARGET}/bin
else:unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
