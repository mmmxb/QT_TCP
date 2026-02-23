#include "clientmainwindow.h"

#include <QApplication>
#include <QTextCodec>
#include <QDebug>
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);


    qSetMessagePattern("%{time yyyy-MM-dd hh:mm:ss.zzz} [%{type}] %{message}");
    qDebug() << u8"测试QDebug中文打印";
    ClientMainWindow w;
    w.show();
    return a.exec();
}
