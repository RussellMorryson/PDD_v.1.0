#include "db_connection.h"
#include "ui_db_connection.h"

db_connection::db_connection(QWidget *parent) : QWidget(parent), dbc(new Ui::db_connection) {
    dbc->setupUi(this);
    setWindowFlags(Qt::Window | Qt::WindowTitleHint | Qt::CustomizeWindowHint);
}

db_connection::~db_connection() {
    delete dbc;
}

// Кнопка "Тест соединения" для тетсирования соединения с БД
void db_connection::on_Test_Button_clicked() {
    // Строка подключения для отладки:
    // conn = PQconnectdb("host = 192.168.0.101 port = 5432 dbname = new_database user = postgres password = 11695");

    q_conn_line = "";
    q_conn_line += "host = " + dbc->textEdit_host->toPlainText();
    q_conn_line += " port = " + dbc->textEdit_port->toPlainText();
    q_conn_line += " dbname = " + dbc->textEdit_name->toPlainText();
    q_conn_line += " user = " + dbc->textEdit_login->toPlainText();
    q_conn_line += " password = " + dbc->textEdit_password->toPlainText();

    this->conn_line = q_conn_line.toStdString();
    conn_c = PQconnectdb(conn_line.c_str());

    if (PQstatus(conn_c) == CONNECTION_OK) {
        QMessageBox::information(this, "Подключение...", "Подключение: Успешно!");
    } else {
        QMessageBox::warning(this,"Внимание!!!", "Не удалось подключиться по указанным параметрам.");
    }
    PQfinish(conn_c);
}

// Кнопка "Применить" для сохранения параметров подключения к БД
void db_connection::on_Accept_Button_clicked() {
    this->close();
}

// Кнопка "Отмена"
void db_connection::on_Cancel_Button_clicked() {
    conn_line.clear();
    q_conn_line.clear();
    this->close();
}
