#ifndef DB_CONNECTION_H
#define DB_CONNECTION_H

#include <QWidget>
#include <QMessageBox>

#include <string>

#include <libpq-fe.h>

namespace Ui { class db_connection; }

class db_connection : public QWidget {
    Q_OBJECT

public:
    explicit db_connection(QWidget *parent = nullptr);
    ~db_connection();

private slots:
    void on_Test_Button_clicked();      // Кнопка "Тест соединения" для тетсирования соединения с БД
    void on_Accept_Button_clicked();    // Кнопка "Применить" для сохранения параметров подключения к БД
    void on_Cancel_Button_clicked();    // Кнопка "Отмена"

private:
    Ui::db_connection *dbc;

public:
    PGconn* conn_c;       // Объект подключения к БД    

    std::string conn_line;
    QString q_conn_line;
};

#endif // DB_CONNECTION_H
