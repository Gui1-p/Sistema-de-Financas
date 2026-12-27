QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    classes_auxiliares.cpp \
    dialogfundos.cpp \
    dialoggerenciar.cpp \
    dialogobjetivo.cpp \
    dialogtransacao.cpp \
    fundos.cpp \
    graficofluxo.cpp \
    graficorosca.cpp \
    main.cpp \
    mainwindow.cpp \
    objetivo.cpp \
    pessoa.cpp \
    transacao.cpp

HEADERS += \
    classes_auxiliares.h \
    dialogfundos.h \
    dialoggerenciar.h \
    dialogobjetivo.h \
    dialogtransacao.h \
    fundos.h \
    graficofluxo.h \
    graficorosca.h \
    mainwindow.h \
    objetivo.h \
    pessoa.h \
    transacao.h

FORMS += \
    dialogfundos.ui \
    dialoggerenciar.ui \
    dialogobjetivo.ui \
    dialogtransacao.ui \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES +=
