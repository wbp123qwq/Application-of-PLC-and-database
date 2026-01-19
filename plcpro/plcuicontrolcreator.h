#ifndef PLCUICONTROLCREATOR_H
#define PLCUICONTROLCREATOR_H

#include <QObject>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QWidget>
#include <QTableWidget>
#include <QDateEdit>
#include <QTextEdit>

class PLCUiControlCreator : public QObject
{
    Q_OBJECT
public:
    explicit PLCUiControlCreator(QWidget* plcParentWidget, QWidget* empParentWidget, QObject *objParent = nullptr);
    ~PLCUiControlCreator() override;

    QLineEdit* getLeIp() const { return m_le_ip; }
    QPushButton* getBtnConnect() const { return m_btn_connect; }
    QPushButton* getBtnDisconnect() const { return m_btn_disconnect; }
    QLabel* getLabConnStatus() const { return m_lab_conn_status; }
    QComboBox* getCbxArea() const { return m_cbx_area; }
    QLineEdit* getLeDbNum() const { return m_le_db_num; }
    QLineEdit* getLeStartAddr() const { return m_le_start_addr; }
    QComboBox* getCbxDataType() const { return m_cbx_data_type; }
    QLineEdit* getLeWriteData() const { return m_le_write_data; }
    QPushButton* getBtnWrite() const { return m_btn_write; }
    QLineEdit* getLeReadResult() const { return m_le_read_result; }
    QPushButton* getBtnRead() const { return m_btn_read; }
    QLineEdit* getLeMonitorInterval() const { return m_le_monitor_interval; }
    QPushButton* getBtnStartMonitor() const { return m_btn_start_monitor; }
    QPushButton* getBtnStopMonitor() const { return m_btn_stop_monitor; }
    QLabel* getLabTips() const { return m_lab_tips; }

    QLineEdit* getLeMysqlHost() const { return m_le_mysql_host; }
    QLineEdit* getLeMysqlDb() const { return m_le_mysql_db; }
    QLineEdit* getLeMysqlEmpTable() const { return m_le_mysql_emp_table; }
    QLineEdit* getLeMysqlUser() const { return m_le_mysql_user; }
    QLineEdit* getLeMysqlPwd() const { return m_le_mysql_pwd; }
    QLineEdit* getLeMysqlPort() const { return m_le_mysql_port; }
    QPushButton* getBtnMysqlConnect() const { return m_btn_mysql_connect; }
    QPushButton* getBtnMysqlDisconnect() const { return m_btn_mysql_disconnect; }
    QLabel* getLabMysqlStatus() const { return m_lab_mysql_status; }

    QLineEdit* getLeEmpName() const { return m_le_emp_name; }
    QLineEdit* getLeEmpAge() const { return m_le_emp_age; }
    QComboBox* getCbxEmpGender() const { return m_cbx_emp_gender; }
    QLineEdit* getLeEmpDep() const { return m_le_emp_dep; }
    QLineEdit* getLeEmpJob() const { return m_le_emp_job; }
    QLineEdit* getLeEmpYears() const { return m_le_emp_years; }
    QLineEdit* getLeEmpPhone() const { return m_le_emp_phone; }
    QLineEdit* getLeEmpEmail() const { return m_le_emp_email; }
    QDateEdit* getDeEmpHire() const { return m_de_emp_hire; }
    QTextEdit* getTeEmpRemark() const { return m_te_emp_remark; }
    QLineEdit* getLeEmpId() const { return m_le_emp_id; }
    QPushButton* getBtnEmpAdd() const { return m_btn_emp_add; }
    QPushButton* getBtnEmpDelete() const { return m_btn_emp_delete; }
    QPushButton* getBtnEmpUpdate() const { return m_btn_emp_update; }
    QPushButton* getBtnEmpQuery() const { return m_btn_emp_query; }
    QPushButton* getBtnEmpRefresh() const { return m_btn_emp_refresh; }
    QTableWidget* getTwEmployee() const { return m_tw_employee; }

private:
    QLineEdit* m_le_ip;
    QPushButton* m_btn_connect;
    QPushButton* m_btn_disconnect;
    QLabel* m_lab_conn_status;
    QComboBox* m_cbx_area;
    QLineEdit* m_le_db_num;
    QLineEdit* m_le_start_addr;
    QComboBox* m_cbx_data_type;
    QLineEdit* m_le_write_data;
    QPushButton* m_btn_write;
    QLineEdit* m_le_read_result;
    QPushButton* m_btn_read;
    QLineEdit* m_le_monitor_interval;
    QPushButton* m_btn_start_monitor;
    QPushButton* m_btn_stop_monitor;
    QLabel* m_lab_tips;

    QLineEdit* m_le_mysql_host;
    QLineEdit* m_le_mysql_db;
    QLineEdit* m_le_mysql_emp_table;
    QLineEdit* m_le_mysql_user;
    QLineEdit* m_le_mysql_pwd;
    QLineEdit* m_le_mysql_port;
    QPushButton* m_btn_mysql_connect;
    QPushButton* m_btn_mysql_disconnect;
    QLabel* m_lab_mysql_status;

    QLineEdit* m_le_emp_id;
    QLineEdit* m_le_emp_name;
    QLineEdit* m_le_emp_age;
    QComboBox* m_cbx_emp_gender;
    QLineEdit* m_le_emp_dep;
    QLineEdit* m_le_emp_job;
    QLineEdit* m_le_emp_years;
    QLineEdit* m_le_emp_phone;
    QLineEdit* m_le_emp_email;
    QDateEdit* m_de_emp_hire;
    QTextEdit* m_te_emp_remark;
    QPushButton* m_btn_emp_add;
    QPushButton* m_btn_emp_delete;
    QPushButton* m_btn_emp_update;
    QPushButton* m_btn_emp_query;
    QPushButton* m_btn_emp_refresh;
    QTableWidget* m_tw_employee;

    void initConnectControls(QWidget* parent);
    void initConfigControls(QWidget* parent);
    void initOperateControls(QWidget* parent);
    void initMonitorControls(QWidget* parent);
    void initStatusControls(QWidget* parent);
    void initMySqlConnectControls(QWidget* parent);
    void initEmployeeInputControls(QWidget* parent);
    void initEmployeeTable(QWidget* parent);
    void initEmployeeOperateControls(QWidget* parent);
};

#endif // PLCUICONTROLCREATOR_H
