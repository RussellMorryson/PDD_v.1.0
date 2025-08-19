#include "log_version.h"
#include "ui_log_version.h"

log_version::log_version(QWidget *parent) : QWidget(parent), log_v(new Ui::log_version) {
    log_v->setupUi(this);
    setWindowFlags(Qt::Window | Qt::WindowTitleHint | Qt::CustomizeWindowHint);
}

log_version::~log_version() {
    delete log_v;
}

// Функция для обновления данных в таблице
void log_version::view_versions(std::string cl) {
    log_conn_line = cl;
    conn_v = PQconnectdb(log_conn_line.c_str()); // Подключение к БД

    if (PQstatus(conn_v) == CONNECTION_OK) {
        res_v = PQexec(conn_v, "select f_date, file_name, version from logs_pdd.updates order by s_date desc;");
        int numRows = PQntuples(res_v);
        int numFields = PQnfields(res_v);
        int rows = 1, cols = 3;
        log_version_model = new QStandardItemModel(rows, cols);
        log_version_model->setHeaderData(0, Qt::Horizontal, "Дата поставки");
        log_version_model->setHeaderData(1, Qt::Horizontal, "Название файла");
        log_version_model->setHeaderData(2, Qt::Horizontal, "Версия билда");

        // Формирование таблицы с данными
        for (int i = 0; i < numRows; i++) {
            for (int j = 0; j < numFields; j++) {
                log_version_model->setItem(i, j, new QStandardItem(QtPrivate::convertToQString(PQgetvalue(res_v, i, j))));
                if (j == 0 || j == 1) {
                    log_version_model->item(i, j)->setTextAlignment(Qt::AlignCenter);
                }
            }
        }
        log_v->tableView_logv->setModel(log_version_model);
        log_v->tableView_logv->setColumnWidth(0, 110);
        log_v->tableView_logv->setColumnWidth(1, 380);
        log_v->tableView_logv->setColumnWidth(2, 120);

        PQclear(res_v);
    } else {
        QMessageBox::warning(this,"Внимание!!!", "Не удалось подключиться по указанным параметрам.");
    }
    PQfinish(conn_v);
}

// Кнопка "Закрыть"
void log_version::on_Close_Button_clicked() {
    this->close();
}
