#ifndef MAINWINDOW_H
#define MAINWINDOW_H

// main form file
#include <ui_mainwindow.h>

// include header files
#include <db_connection.h>
#include <log_version.h>
#include <log_result.h>

// QT library
#include <QMainWindow>
#include <QFileDialog>
#include <QDialog>
#include <QTableView>
#include <QMessageBox>
#include <QCheckBox>
#include <QStandardItemModel>

// STL
#include <filesystem>
#include <fstream>
#include <map>
#include <string>
#include <codecvt>
#include <sstream>

// PostgreSQL library
#include <libpq-fe.h>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_ConnectDB_Button_clicked();                     // Кнопка "Подключиться" для указания параметров для подключения к БД
    void on_OpenFolder_Button_clicked();                    // Кнопка "Открыть" для указания папки с файлами
    void on_Refresh_Button_clicked();                       // Кнопка "Обновить с острелками" для объекта db_conn_line
    void on_Refresh_Line_Connection_Button_clicked();       // Кнопка "Обновить" для подключения к БД
    void on_Versions_Button_clicked();                      // Кнопка "Просмотр лога версий" для просмотра обновлений произведенных ранее
    void on_Start_Button_clicked();                         // Кнопка "Запуск" для запуска исполнения скриптов обнолвений в БД
    void on_Result_Button_clicked();                        // Кнопка "Просмотр лога выполнения" для просмотра результатов поставки
    void on_About_Button_clicked();                         // Кнопка "О программе"
    void on_Exit_Button_clicked();                          // Кнопка "Выход"

private:
    Ui::MainWindow *ui;             // Основной объект - главное окно приложения
    db_connection *db_connect;      // Дополнительный объект - окно для ввода параметров для подключения к БД
    log_version *lv;                // Дополнительный объект - окно для просмотра версий обновлений
    log_result *lr;                 // Дополнительный объект - окно для просмотра лога обнолвений и результатов

public:
    PGconn* conn;                   // Объект подключения к БД
    PGresult* res;                  // Объект для получения результата

    PGconn* conn_log;               // Объект подключения к БД
    PGresult* res_log;              // Объект для получения результата

    QPalette palette;               // Используется для изменения цвета и фона текста
    QStandardItemModel* model;      // Модель - список путей к файлам    

    QString main_q_conn_line;       // Используется для записи в объект
    QString error_message;          // Используется для записи информации об ошибке

    std::wstring path;              // Используется для
    std::wstring line;              // Используется для чтения путей
    std::wstring file_name;         // Используется для записи имени файла

    std::string main_conn_line;     // Используется для подключения в БД
    std::string text_exec;          // Используется для хранения содержимого файла для поставки в БД
    std::string version;            // Используется для записи версии кода
    std::string to_upd_t;           // Используется для записи информации в в таблицу лога выполнения

    std::map<int, std::map<std::wstring, std::string>> path_files_map; // Основной справочник для факсирования пути и имени файла

};

#endif
