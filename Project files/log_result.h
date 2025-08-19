#ifndef LOG_RESULT_H
#define LOG_RESULT_H

// QT library
#include <QWidget>
#include <QMessageBox>
#include <QStandardItemModel>

// STL
#include <string>

// PostgreSQL library
#include <libpq-fe.h>

namespace Ui { class log_result; }

class log_result : public QWidget {
    Q_OBJECT

public:
    explicit log_result(QWidget *parent = nullptr);
    ~log_result();

private slots:
    void on_Close_Button_clicked();

private:
    Ui::log_result *log_res;

public:
    void view_results(std::string cl); // Функция для обновления данных в таблице

    QStandardItemModel* res_model;      // Модель - список путей к файлам

    PGconn* conn_r;       // Объект подключения к БД
    PGresult* res_r;      // Объект для получения результата

    std::string res_conn_line = ""; // Строка для хранения параметров подключения к БД
};

#endif // LOG_RESULT_H
