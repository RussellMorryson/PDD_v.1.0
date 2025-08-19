#include "mainwindow.h"
#include "main.cpp"

#include <iostream>

namespace fs = std::filesystem;

//==========================================================
// Процедуры для перекодирования string в wstring и обратно

// Конвертация из string в wstring
std::wstring s2ws(std::string& str) {
    using convert_typeX = std::codecvt_utf8<wchar_t>;
    std::wstring_convert<convert_typeX, wchar_t> converterX;
    return converterX.from_bytes(str);
}

// Конвертация из wstring в string
std::string ws2s(std::wstring& wstr) {
    using convert_typeX = std::codecvt_utf8<wchar_t>;
    std::wstring_convert<convert_typeX, wchar_t> converterX;
    return converterX.to_bytes(wstr);
}
//==========================================================

// Основной блок кода для создания объектов классов
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
    setWindowFlags(Qt::Window | Qt::WindowTitleHint | Qt::CustomizeWindowHint);

    ui->progress_bar->reset(); // сброс шкалы прогресса

    // Инициализация объекта класса db_connect - дополнительное окно для ввода параметров для подключения к БД
    db_connect = new db_connection();
    db_connect->setFixedSize(db_connect->geometry().width(), db_connect->geometry().height()); // фиксация размера окна
    db_connect->setWindowFlag(Qt::WindowStaysOnTopHint); // скрытие кнопок свернуть, раскрыть и закрыть

    // Инициализация объекта класса log_version - окно с таблицей версий ранее поставляемых в БД
    lv = new log_version(); // создание объекта окна с логом имен фалов и версиями
    lv->setFixedSize(lv->geometry().width(), lv->geometry().height()); // фиксация размера окна
    lv->setWindowFlag(Qt::WindowStaysOnTopHint); // скрытие кнопок свернуть, раскрыть и закрыть

    // Инициализация объекта класса log_result - окно с таблицей результатов исполнения процедур в БД
    lr = new log_result(); // создание объекта окна с логом имен фалов, версиями, кодом поставки и результата
    lr->setFixedSize(lr->geometry().width(), lr->geometry().height()); // фиксация размера окна
    lr->setWindowFlag(Qt::WindowStaysOnTopHint); // скрытие кнопок свернуть, раскрыть и закрыть
}

// Деструктор главного окна
MainWindow::~MainWindow() {
    delete ui;
}

// Кнопка "Подключиться
void MainWindow::on_ConnectDB_Button_clicked() {
    db_connect->show(); // Открытие окна для ввода параметров подключения к БД
}

void MainWindow::on_Refresh_Line_Connection_Button_clicked() {
    if (ui->db_conn_line->text() == "" && db_connect->q_conn_line != "") {
        ui->db_conn_line->setText(db_connect->q_conn_line);
    }
}

// Кнопка "Открыть" для указания папки с файлами формата .psql
void MainWindow::on_OpenFolder_Button_clicked() {
    // открытие диалогового окна для выбора папки
    QString path_files = QFileDialog::getExistingDirectory(this, "Выбор пути хранения файлов .psql", "C:\\"); 
    ui->path_line->setText(path_files); // установка значения path_line
    path = path_files.toStdWString();
}

// Функция по замене символов / для windows
std::wstring replace_path_windows(std::wstring p) {
    for(size_t i = 0; i < p.length(); i++) {
        if(p[i] == '/') {
            p[i] = '\\';
        }
    }
    return p;
}

// Кнопка "Обновить" для обновления состояния подключения к БД и списка файлов для поставки
void MainWindow::on_Refresh_Button_clicked() {
    path.clear(); // очистка переменной пути к папке с файлами
    main_conn_line.clear(); // очистка переменной содержащей параметры подключения
    ui->progress_bar->reset(); // сброс шкалы прогресса
    path_files_map.clear(); // сброк путей с файлами

    if(ui->db_conn_line->text() != "") {
        main_conn_line = ui->db_conn_line->text().toStdString();
        conn = PQconnectdb(main_conn_line.c_str());
        if (PQstatus(conn) == CONNECTION_OK) {
            ui->label_status_info->setText("Подключено!");
            ui->label_status_info->setStyleSheet("QLabel { background-color : green; color : white; }");

            // Создание схемы и таблицы для хранения логов выполнения поставок обновлений
            res = PQexec(conn, "CREATE SCHEMA IF NOT EXISTS logs_pdd;");
            res = PQexec(conn, "CREATE TABLE IF NOT EXISTS logs_pdd.updates( \
                               f_date DATE, \
                               s_date TIMESTAMP, \
                               file_name TEXT, \
                               version VARCHAR(100), \
                               code_to_execute TEXT, \
                               result TEXT);");

            // Создание записи о создании схемы и таблицы для хранения логов
            res = PQexec(conn, "INSERT INTO logs_pdd.updates (f_date, s_date, file_name, version, result) \
                               SELECT now()::date, now(), 'first connection', '0', 'create schema [logs_pdd] and table [updates]' \
                               WHERE 'first connection' NOT IN (SELECT file_name FROM logs_pdd.updates);");

            // Определение последней даты обновления - при первом старте - дата старта
            res = PQexec(conn, "SELECT MAX(f_date) FROM logs_pdd.updates;");
            ui->label_last_date_info->setText(QtPrivate::convertToQString(PQgetvalue(res, 0, 0)));
            PQclear(res);
            PQfinish(conn);

        } else {
            ui->label_status_info->setText("Не подключено!"); // вывод информации о состоянии подключения
            ui->label_status_info->setStyleSheet("QLabel { background-color : red; color : white; }");
            PQfinish(conn);
        }
    }

    if(ui->path_line->text() != "") {
        // Повторное присвоение в случае если текст введен без открытия диалогового окна
        // или тест выл вставлен вручную
        path = ui->path_line->text().toStdWString();

        // Открытие каталога для поиска необходимых вложенных файлов
        std::filesystem::path p (path);
        p.generic_u32string(); // Применяется для чтения кириллицы

        // Циклический перебор всех файлов и вложенных каталогов
        int index = 0;
        for(const auto& entry : std::filesystem::recursive_directory_iterator(p.generic_u16string())) {
            line = entry.path().wstring().c_str();
            // В случае если в конце пути имеется расширение .psql, то путь к файлу записывется
            if (line[line.length() - 4] == 'p' && line[line.length() - 3] == 's' && line[line.length() - 2] == 'q' && line[line.length() - 1] == 'l') {
                for(int i = line.length()-6; i>= 0; i--) {
                    if (line[i] == '\\') { break; }
                    file_name = line[i] + file_name;
                }
                path_files_map[index][replace_path_windows(entry.path().wstring())] = ws2s(file_name); // Запись в map
                index += 1;
                file_name.clear();
            }
        }

        // Процесс формирования модели для объекта tableView_files с флагом, путями к файлу и названием файла
        // Определяем данные для модели
        int rows = 1, cols = 4;
        model = new QStandardItemModel(rows, cols); // 1 строка, 4 столбца

        // Установка заголовков таблицы
        model->setHeaderData(0, Qt::Horizontal, "Флаг");
        model->setHeaderData(1, Qt::Horizontal, "Полный путь к файлу поставки");
        model->setHeaderData(2, Qt::Horizontal, "Название файла");
        model->setHeaderData(3, Qt::Horizontal, "Статус");

        // Формирование модели
        int ix_path = 0, ix_file = 0;
        for(auto const &temp : path_files_map) {
            for(auto const &temp_2 : temp.second) {
                // Значение - флаг использования файла в поставке
                // Заморожено, логика не готова
                QStandardItem* item0 = new QStandardItem(true);
                item0->setCheckable(true);
                item0->setCheckState(Qt::Checked);
                model->setItem(ix_path, ix_file, item0);
                model->item(ix_path, ix_file)->setTextAlignment(Qt::AlignCenter);
                ix_file += 1;

                // Значение - полный путь к файлу с его именем
                model->setItem(ix_path, ix_file, new QStandardItem(QtPrivate::convertToQString(temp_2.first)));
                ix_file += 1;

                // Значение - название файла
                model->setItem(ix_path, ix_file, new QStandardItem(QtPrivate::convertToQString(temp_2.second)));
                ix_file += 1;

                // Значение - статус
                model->setItem(ix_path, ix_file, new QStandardItem("Готов"));
                model->item(ix_path, ix_file)->setBackground(QBrush(QColor(255, 255, 153)));
                model->item(ix_path, ix_file)->setTextAlignment(Qt::AlignCenter);

                ix_file = 0;
                ix_path += 1;
            }
        }
        // Применение модели к объекту tableView_files и установление ширины столбцов
        ui->tableView_files->setModel(model);
        ui->tableView_files->setColumnWidth(0, 5);
        ui->tableView_files->setColumnWidth(1, 400);
        ui->tableView_files->setColumnWidth(2, 380);
        ui->tableView_files->setColumnWidth(3, 80);
    }
}

// Кнопка "Просмотр лога версий"
void MainWindow::on_Versions_Button_clicked() {    
    lv->show();
    lv->view_versions(main_conn_line);
}

// Кнопка "Запуск" - старт исполнения кода в имеющихся файлах
void MainWindow::on_Start_Button_clicked() {    
    conn = PQconnectdb(main_conn_line.c_str()); // Подключение к БД
    ui->progress_bar->reset(); // Обнуление прогресса
    int count = 0;
    bool my_program = true;
    size_t start_index_version = 0;

    // Перебор путей и чтение файлов
    for(auto const& temp_r : path_files_map) { // первичный ключ
        count +=1;
        ui->progress_bar->setValue((count / path_files_map.size())*100);
        for(auto const& temp_r2 : temp_r.second) { // вторичный ключ
            std::wstring temp_text = temp_r2.first;
            std::wifstream file(temp_r2.first.c_str());
            text_exec = "";
            if(file.is_open()) {
                while(getline(file, line)) {
                    text_exec += ws2s(line);
                    text_exec += "\n";
                }
                // поиск версии кода в тексте файла
                start_index_version = text_exec.find("BUILD_VERSION[");
                version = "";
                if(start_index_version > 0) {
                    for(size_t i = start_index_version + 14; i < text_exec.length(); i++) {
                        if (text_exec[i] == ']') {
                            break;
                        }
                        version += text_exec[i];
                    }
                }
            } else {
                QMessageBox::critical(this, "Ошибка!!!", "Не удалось открыть файл: " + QString::fromStdWString(temp_r2.first));
                my_program = false;
            }
            file.close();
            if (!my_program) { break; }

            //path_exec_text[temp_r2.first] = text_exec;
            res = PQexec(conn, text_exec.c_str());
            if (PQresultStatus(res) != PGRES_COMMAND_OK) {
                error_message = "Возникла ошибка при выполнении кода в файле: "
                                        + QString::fromStdWString(temp_r2.first) // путь и название файла
                                        + "\n\n" + QString::fromStdString(PQerrorMessage(conn)); // Получаем сообщение об ошибке
                QMessageBox::critical(this, "Ошибка!!!", error_message);  // вывод сообщения об ошибке
                //error_mess = PQerrorMessage(conn);
                // PQclear(res); // Освобождаем память, выделенную для PGresult

                for(int i = 0; i < model->rowCount();i++) {
                    for(int j = 0; j < model->columnCount(); j++) {
                        if (model->item(i, j)->text() == QtPrivate::convertToQString(temp_r2.first)) {
                            model->setItem(i, 3, new QStandardItem("Ошибка"));
                            model->item(i, 3)->setBackground(QBrush(QColor(255, 128, 0)));
                            model->item(i, 3)->setForeground(QBrush(QColor(255, 255, 255)));
                            model->item(i, 3)->setTextAlignment(Qt::AlignCenter);
                            ui->tableView_files->setModel(model);                            
                            PQfinish(conn);
                            break;
                        }
                    }
                }
                PQclear(res);
                // std::cerr << "Query failed: " << PQerrorMessage(conn) << std::endl; // Вывод в консоль информации об ошибке

                // Запись результатов в таблицу logs_pdd.updates
                to_upd_t = "INSERT INTO logs_pdd.updates (f_date, s_date, file_name, version, code_to_execute, result) "
                           "SELECT now()::date, now(), '"
                           + temp_r2.second + "', '"
                           + version + "', '"
                           + text_exec + "', '"
                           + error_message.toStdString() + "';";
                conn = PQconnectdb(main_conn_line.c_str()); // Повторное подключение к БД
                res = PQexec(conn, to_upd_t.c_str());
                // PQclear(res);
                my_program = false;
            } else {
                for(int i = 0; i < model->rowCount();i++) {
                    for(int j = 0; j < model->columnCount(); j++) {
                        if (model->item(i, j)->text() == QtPrivate::convertToQString(temp_r2.first)) {
                            model->setItem(i, 3, new QStandardItem("Выполнено"));
                            model->item(i, 3)->setBackground(QBrush(QColor(0, 153, 0)));
                            model->item(i, 3)->setForeground(QBrush(QColor(255, 255, 255)));
                            model->item(i, 3)->setTextAlignment(Qt::AlignCenter);
                            ui->tableView_files->setModel(model);
                            PQfinish(conn);
                            break;
                        }
                    }
                }
                // Запись результатов в таблицу logs_pdd.updates
                to_upd_t = "INSERT INTO logs_pdd.updates (f_date, s_date, file_name, version, code_to_execute, result) "
                           "SELECT now()::date, now(), '"
                           + temp_r2.second + "', '"
                           + version + "', '"
                           + text_exec + "', 'Complete';";
                conn = PQconnectdb(main_conn_line.c_str()); // Повторное подключение к БД
                res = PQexec(conn, to_upd_t.c_str());
                //PQclear(res);
            }
        }
        if (!my_program) {
            PQfinish(conn);
            PQclear(res);
            break;
        }        
    }
    if (my_program) {
        QMessageBox::information(this, "Процесс", "Поставка обновлений успешно завершена!");
    } else {
        QMessageBox::warning(this,"Внимание!!!", "Необходимо исрпавить ошибки для продолжения поставки");
    }
}

// Кнопка "Посмотр лога ошибок"
void MainWindow::on_Result_Button_clicked() {
    lr->show();
    lr->view_results(main_conn_line);
}

// Кнопка "О программе"
void MainWindow::on_About_Button_clicked() {
    QMessageBox::about(this, "About", "Программа для поставки обновлений на БД PostgreSQL\nРазработчик: Гильмутдинов Руслан Рафилевич\n2025");
}

// Кнопка "Выход"
void MainWindow::on_Exit_Button_clicked(){
    PQfinish(conn);
    db_connect->close();
    this->close();
}


