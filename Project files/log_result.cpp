#include "log_result.h"
#include "ui_log_result.h"

log_result::log_result(QWidget *parent) : QWidget(parent), log_res(new Ui::log_result) {
    log_res->setupUi(this);
    setWindowFlags(Qt::Window | Qt::WindowTitleHint | Qt::CustomizeWindowHint);
}

log_result::~log_result() {
    delete log_res;
}

// Функция для обновления данных в таблице
void log_result::view_results(std::string cr) {
    res_conn_line = cr;
    conn_r = PQconnectdb(res_conn_line.c_str());

    if (PQstatus(conn_r) == CONNECTION_OK) {
        res_r = PQexec(conn_r, "select * from logs_pdd.updates order by s_date desc;");
        int numRows = PQntuples(res_r);
        int numFields = PQnfields(res_r);
        int rows = 1, cols = 6;
        res_model = new QStandardItemModel(rows, cols);
        res_model->setHeaderData(0, Qt::Horizontal, "Дата поставки");
        res_model->setHeaderData(1, Qt::Horizontal, "Дата и время поставки");
        res_model->setHeaderData(2, Qt::Horizontal, "Название файла");
        res_model->setHeaderData(3, Qt::Horizontal, "Версия");
        res_model->setHeaderData(4, Qt::Horizontal, "Код");
        res_model->setHeaderData(5, Qt::Horizontal, "Результат");

        // Формирование таблицы с данными
        for (int i = 0; i < numRows; i++) {
            for (int j = 0; j < numFields; j++) {
                res_model->setItem(i, j, new QStandardItem(QtPrivate::convertToQString(PQgetvalue(res_r, i, j))));
                if (j == 0 || j == 1) {
                    res_model->item(i, j)->setTextAlignment(Qt::AlignCenter);
                }
            }
        }
        log_res->tableView_result->setModel(res_model);
        log_res->tableView_result->setColumnWidth(0, 110);
        log_res->tableView_result->setColumnWidth(1, 200);
        log_res->tableView_result->setColumnWidth(2, 250);
        log_res->tableView_result->setColumnWidth(3, 100);
        log_res->tableView_result->setColumnWidth(4, 50);
        log_res->tableView_result->setColumnWidth(5, 300);

        PQclear(res_r);
    } else {
        QMessageBox::warning(this,"Внимание!!!", "Не удалось подключиться по указанным параметрам.");
    }
    PQfinish(conn_r);
}

// Кнопка "Закрыть"
void log_result::on_Close_Button_clicked() {
    this->close();
}
