#include "clientmainwindow.h"
#include "ui_clientmainwindow.h"


ClientMainWindow::ClientMainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ClientMainWindow)
{
    ui->setupUi(this);
    //连接数据库
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("../CFG/QTTestDB.db");

//    //设置连接参数
//    db.setHostName("127.0.0.1");    //地址
//    db.setPort(3306);               //MYsql服务器的端口
//    db.setDatabaseName("QTTestDB");
//    db.setUserName("root");
//    db.setPassword("123456");
    if(db.open())
    {
        qDebug()<<"SQLITE success"<<endl;
    }

    //创建用户表
    createUserTable();


}

ClientMainWindow::~ClientMainWindow()
{
    delete ui;
}

bool ClientMainWindow::createUserTable()
{

    QSqlQuery query;
    if (!query.exec("SELECT 1")) {
        qDebug() << "数据库连接测试失败：" << query.lastError().text();
        return false;
    }

    QString createTableSql = R"(
        CREATE TABLE IF NOT EXISTS users (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            username TEXT NOT NULL UNIQUE,
            password TEXT NOT NULL,
            created_time DATETIME DEFAULT CURRENT_TIMESTAMP,
            last_login_time DATETIME
        )
    )";
    if (!query.exec(createTableSql)) {
        QString msg = "create table faild";
        qDebug() << msg;
        return false;
    }

    return true;
}

QString ClientMainWindow::encryptPassword(const QString &password)
{
    //简单的密码加密
    QByteArray hash = QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256);
    return QString(hash.toHex());
}


void ClientMainWindow::on_login_btn_clicked()
{
    username = ui->username_edit->text();
    password = ui->pass_edit->text();
    if(username.isEmpty() || password.isEmpty())
    {
        QMessageBox::information(this,"提示","用户名或者密码不能为空!",QMessageBox::Ok);
    }
    QSqlQuery query;
    query.prepare("select * from users where username = ? and password = ?");

    /*
     * addBindValue() 的作用：
     * 1. 将实际值绑定到prepare语句中的占位符(?)上
     * 2. 按照添加顺序绑定：第一个?绑定username，第二个?绑定password
     * 3. 自动处理数据类型转换和特殊字符转义
     */
    query.addBindValue(username);
    query.addBindValue(encryptPassword(password));

    if(query.exec())
    {
        if(query.next())
        {
            //登录成功
            QMessageBox::information(this, "提示", "登录成功!", QMessageBox::Ok);


            ui->username_edit->clear();
            ui->pass_edit->clear();
        }
    }



}

void ClientMainWindow::on_register_btn_clicked()
{
    username = ui->username_edit->text();
    password = ui->pass_edit->text();

    if(username.isEmpty() || password.isEmpty())
    {
        QMessageBox::information(this, "提示", "用户名或者密码不能为空", QMessageBox::Ok);
        return;
    }
    if(username.length() < 3)
    {
        QMessageBox::information(this, "提示", "用户名不能小于3个字符", QMessageBox::Ok);
        return;
    }
    if(password.length() < 6)
    {
        QMessageBox::information(this, "提示", "密码不能小于6个字符", QMessageBox::Ok);
        return;
    }

    //检测用户是否存在
    QSqlQuery checkquery;
    checkquery.prepare("select id from users where username = ?");
    checkquery.addBindValue(username);

    if(checkquery.exec() && checkquery.next())
    {
        QMessageBox::information(this, "提示", "用户名已经存在", QMessageBox::Ok);
        return;
    }

    //插入用户
    QSqlQuery insertquery;
    insertquery.prepare("insert into users (username, password) VALUES (? , ?)");
    insertquery.addBindValue(username);
    insertquery.addBindValue(encryptPassword(password));
    if(insertquery.exec())
    {
        QMessageBox::information(this, "提示", "注册成功！",QMessageBox::Ok);

        //切换到登录界面

        return;
    }else{
        QString msg = QString("register faild：" + insertquery.lastError().text());
        qDebug()<<msg<<endl;
    }



}
