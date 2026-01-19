#ifndef PLCBUSINESSLOGIC_H
#define PLCBUSINESSLOGIC_H

#include <QObject>
#include <QTimer>
#include <QString>
#include "PLCUiControlCreator.h"
#include "snap7.h"
#include "MySQLManager.h"
#include <QIntValidator>
#include <QRegularExpression>
#include <QTableWidgetItem>

enum DataType {
    Int16 = 2,
    Int32 = 4,
    Float32 = 4
};

#define S7AreaDB 0x84
#define S7AreaMK 0x83
#define S7AreaPI 0x81
#define S7AreaPQ 0x82
#define S7WLBit   0
#define S7WLByte  1
#define S7WLWord  2
#define S7WLDWord 3
#define S7WLReal  3

class PLCBusinessLogic : public QObject
{
    Q_OBJECT
public:
    explicit PLCBusinessLogic(PLCUiControlCreator* uiCreator, QObject *parent = nullptr);
    ~PLCBusinessLogic() override;

private slots:
    void on_btn_connect_clicked();
    void on_btn_disconnect_clicked();
    void on_btn_write_clicked();
    void on_btn_read_clicked();
    void on_btn_start_monitor_clicked();
    void on_btn_stop_monitor_clicked();
    void monitorPLCData();

    void on_btn_mysql_connect_clicked();
    void on_btn_mysql_disconnect_clicked();
    void on_mysql_operate_result(const QString& msg, bool isError);

    void on_btn_emp_add_clicked();
    void on_btn_emp_delete_clicked();
    void on_btn_emp_update_clicked();
    void on_btn_emp_query_clicked();
    void on_btn_emp_refresh_clicked();
    void on_emp_table_item_clicked(QTableWidgetItem* item);

private:
    void updateConnStatus(bool isConnected);
    int getS7AreaCode();
    DataType getSelectedDataType();
    int getWordLenByDataType(DataType type);
    void showTips(const QString &text, bool isError = false);
    void updateMysqlConnStatus(bool isConnected);
    Employee getEmployeeFromUI();
    void fillEmployeeToUI(const Employee& emp);
    void fillEmployeeTable(const QList<Employee>& empList);
    void clearEmployeeUI();
    bool validateEmployeeData(const Employee& emp, bool isUpdate = false);

    PLCUiControlCreator* m_uiCreator;
    TS7Client* m_plc;
    QTimer* m_monitorTimer;
    bool m_isMonitoring;
    MySQLManager* m_mysqlManager;
};

#endif // PLCBUSINESSLOGIC_H
