#ifndef LOG_VERSION_H
#define LOG_VERSION_H

// QT library
#include <QWidget>
#include <QMessageBox>
#include <QStandardItemModel>

// STL
#include <string>

// PostgreSQL library
#include <libpq-fe.h>

namespace Ui { class log_version; }

class log_version : public QWidget {
    Q_OBJECT

public:
    explicit log_version(QWidget *parent = nullptr);
    ~log_version();

private slots:
    void on_Close_Button_clicked();

private:
    Ui::log_version *log_v;

public:
    void view_versions(std::string cl); // Функция для обновления данных в таблице

    QStandardItemModel* log_version_model;      // Модель - список путей к файлам

    PGconn* conn_v;       // Объект подключения к БД
    PGresult* res_v;      // Объект для получения результата

    std::string log_conn_line = ""; // Строка для хранения параметров подключения к БД

};

#endif // LOG_VERSION_H
