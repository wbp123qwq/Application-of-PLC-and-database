#include "PLCUiControlCreator.h"
#include <QStringList>
#include <QFont>
#include <QTableWidget>

PLCUiControlCreator::PLCUiControlCreator(QWidget* plcParentWidget, QWidget* empParentWidget, QObject *objParent)
    : QObject(objParent)
{
    initConnectControls(plcParentWidget);
    initConfigControls(plcParentWidget);
    initOperateControls(plcParentWidget);
    initMonitorControls(plcParentWidget);
    initStatusControls(plcParentWidget);

    initMySqlConnectControls(empParentWidget);
    initEmployeeInputControls(empParentWidget);
    initEmployeeTable(empParentWidget);
    initEmployeeOperateControls(empParentWidget);
}

PLCUiControlCreator::~PLCUiControlCreator()
{
}

void PLCUiControlCreator::initConnectControls(QWidget* parent)
{
    m_le_ip = new QLineEdit(parent);
    m_le_ip->setPlaceholderText("请输入PLC IP地址（如：192.168.0.100）");
    m_le_ip->setMaxLength(15);
    m_le_ip->setMinimumWidth(200);

    m_btn_connect = new QPushButton("连接PLC", parent);
    m_btn_connect->setMinimumWidth(80);

    m_btn_disconnect = new QPushButton("断开PLC", parent);
    m_btn_disconnect->setEnabled(false);
    m_btn_disconnect->setMinimumWidth(80);

    m_lab_conn_status = new QLabel("未连接", parent);
    m_lab_conn_status->setFont(QFont("Microsoft YaHei", 12, QFont::Bold));
}

void PLCUiControlCreator::initConfigControls(QWidget* parent)
{
    m_cbx_area = new QComboBox(parent);
    m_cbx_area->addItems(QStringList() << "DB" << "M" << "I" << "Q");
    m_cbx_area->setMinimumWidth(80);

    m_le_db_num = new QLineEdit("1", parent);
    m_le_db_num->setMaxLength(3);
    m_le_db_num->setAlignment(Qt::AlignRight);
    m_le_db_num->setMinimumWidth(100);

    m_le_start_addr = new QLineEdit("0", parent);
    m_le_start_addr->setMaxLength(4);
    m_le_start_addr->setAlignment(Qt::AlignRight);
    m_le_start_addr->setMinimumWidth(100);

    m_cbx_data_type = new QComboBox(parent);
    m_cbx_data_type->addItems(QStringList() << "16位整数" << "32位整数" << "浮点数");
    m_cbx_data_type->setMinimumWidth(100);
}

void PLCUiControlCreator::initOperateControls(QWidget* parent)
{
    m_le_write_data = new QLineEdit(parent);
    m_le_write_data->setPlaceholderText("请输入要写入PLC的数据");
    m_le_write_data->setEnabled(false);
    m_le_write_data->setMinimumWidth(200);

    m_btn_write = new QPushButton("写入数据", parent);
    m_btn_write->setEnabled(false);
    m_btn_write->setMinimumWidth(80);

    m_le_read_result = new QLineEdit(parent);
    m_le_read_result->setPlaceholderText("读取结果将显示在此处");
    m_le_read_result->setReadOnly(true);
    m_le_read_result->setMinimumWidth(200);

    m_btn_read = new QPushButton("读取数据", parent);
    m_btn_read->setEnabled(false);
    m_btn_read->setMinimumWidth(80);
}

void PLCUiControlCreator::initMonitorControls(QWidget* parent)
{
    m_le_monitor_interval = new QLineEdit("1000", parent);
    m_le_monitor_interval->setMaxLength(5);
    m_le_monitor_interval->setAlignment(Qt::AlignRight);
    m_le_monitor_interval->setEnabled(false);
    m_le_monitor_interval->setMinimumWidth(100);

    m_btn_start_monitor = new QPushButton("启动监控", parent);
    m_btn_start_monitor->setEnabled(false);
    m_btn_start_monitor->setMinimumWidth(80);

    m_btn_stop_monitor = new QPushButton("停止监控", parent);
    m_btn_stop_monitor->setEnabled(false);
    m_btn_stop_monitor->setMinimumWidth(80);
}

void PLCUiControlCreator::initStatusControls(QWidget* parent)
{
    m_lab_tips = new QLabel("就绪，请先连接PLC", parent);
    m_lab_tips->setFont(QFont("Microsoft YaHei", 11));
    m_lab_tips->setWordWrap(true);
}

void PLCUiControlCreator::initMySqlConnectControls(QWidget* parent)
{
    m_le_mysql_host = new QLineEdit("localhost", parent);
    m_le_mysql_host->setPlaceholderText("MySQL服务器地址");
    m_le_mysql_host->setMinimumWidth(150);

    m_le_mysql_db = new QLineEdit("plcyuangong", parent);
    m_le_mysql_db->setPlaceholderText("数据库名称");
    m_le_mysql_db->setMinimumWidth(150);

    m_le_mysql_emp_table = new QLineEdit("yuangong", parent);
    m_le_mysql_emp_table->setPlaceholderText("员工表名称");
    m_le_mysql_emp_table->setMinimumWidth(150);

    m_le_mysql_user = new QLineEdit("root", parent);
    m_le_mysql_user->setPlaceholderText("MySQL用户名");
    m_le_mysql_user->setMinimumWidth(150);

    m_le_mysql_pwd = new QLineEdit(parent);
    m_le_mysql_pwd->setPlaceholderText("MySQL密码");
    m_le_mysql_pwd->setEchoMode(QLineEdit::Password);
    m_le_mysql_pwd->setMinimumWidth(150);

    m_le_mysql_port = new QLineEdit("3306", parent);
    m_le_mysql_port->setPlaceholderText("MySQL端口");
    m_le_mysql_port->setMinimumWidth(80);

    m_btn_mysql_connect = new QPushButton("连接MySQL", parent);
    m_btn_mysql_connect->setMinimumWidth(100);

    m_btn_mysql_disconnect = new QPushButton("断开MySQL", parent);
    m_btn_mysql_disconnect->setEnabled(false);
    m_btn_mysql_disconnect->setMinimumWidth(100);

    m_lab_mysql_status = new QLabel("未连接", parent);
    m_lab_mysql_status->setFont(QFont("Microsoft YaHei", 12, QFont::Bold));
}

void PLCUiControlCreator::initEmployeeInputControls(QWidget* parent)
{
    m_le_emp_id = new QLineEdit(parent);
    m_le_emp_id->setPlaceholderText("员工ID（删除/修改/查询时填写，新增时留空）");
    m_le_emp_id->setMinimumWidth(80);
    m_le_emp_id->setReadOnly(false);

    m_le_emp_name = new QLineEdit(parent);
    m_le_emp_name->setPlaceholderText("员工姓名（必填）");
    m_le_emp_name->setMinimumWidth(150);

    m_le_emp_age = new QLineEdit(parent);
    m_le_emp_age->setPlaceholderText("员工年龄（1-120）");
    m_le_emp_age->setAlignment(Qt::AlignRight);
    m_le_emp_age->setMinimumWidth(80);

    m_cbx_emp_gender = new QComboBox(parent);
    m_cbx_emp_gender->addItems(QStringList() << "女" << "男");
    m_cbx_emp_gender->setMinimumWidth(80);

    m_le_emp_dep = new QLineEdit(parent);
    m_le_emp_dep->setPlaceholderText("所属部门");
    m_le_emp_dep->setMinimumWidth(150);

    m_le_emp_job = new QLineEdit(parent);
    m_le_emp_job->setPlaceholderText("员工职位");
    m_le_emp_job->setMinimumWidth(150);

    m_le_emp_years = new QLineEdit(parent);
    m_le_emp_years->setPlaceholderText("工龄（0-100）");
    m_le_emp_years->setAlignment(Qt::AlignRight);
    m_le_emp_years->setMinimumWidth(80);

    m_le_emp_phone = new QLineEdit(parent);
    m_le_emp_phone->setPlaceholderText("联系电话（11位手机号/固定电话）");
    m_le_emp_phone->setMinimumWidth(150);

    m_le_emp_email = new QLineEdit(parent);
    m_le_emp_email->setPlaceholderText("电子邮箱（必填，格式如xxx@xxx.com）");
    m_le_emp_email->setMinimumWidth(200);

    m_de_emp_hire = new QDateEdit(QDate::currentDate(), parent);
    m_de_emp_hire->setDisplayFormat("yyyy-MM-dd");
    m_de_emp_hire->setCalendarPopup(true);
    m_de_emp_hire->setMinimumWidth(120);

    m_te_emp_remark = new QTextEdit(parent);
    m_te_emp_remark->setPlaceholderText("员工备注信息（可选）");
    m_te_emp_remark->setMinimumHeight(80);
}

void PLCUiControlCreator::initEmployeeTable(QWidget* parent)
{
    m_tw_employee = new QTableWidget(parent);
    m_tw_employee->setMinimumWidth(1000);
    m_tw_employee->setRowCount(0);
    m_tw_employee->setColumnCount(10);
    m_tw_employee->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_tw_employee->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    m_tw_employee->setSelectionMode(QTableWidget::SingleSelection);
    m_tw_employee->setSelectionBehavior(QTableWidget::SelectRows);
    m_tw_employee->setAlternatingRowColors(true);
    m_tw_employee->setEditTriggers(QTableWidget::NoEditTriggers);
}

void PLCUiControlCreator::initEmployeeOperateControls(QWidget* parent)
{
    m_btn_emp_add = new QPushButton("新增员工", parent);
    m_btn_emp_add->setEnabled(false);
    m_btn_emp_add->setMinimumWidth(80);

    m_btn_emp_delete = new QPushButton("删除员工", parent);
    m_btn_emp_delete->setEnabled(false);
    m_btn_emp_delete->setMinimumWidth(80);

    m_btn_emp_update = new QPushButton("修改员工", parent);
    m_btn_emp_update->setEnabled(false);
    m_btn_emp_update->setMinimumWidth(80);

    m_btn_emp_query = new QPushButton("查询员工", parent);
    m_btn_emp_query->setEnabled(false);
    m_btn_emp_query->setMinimumWidth(80);

    m_btn_emp_refresh = new QPushButton("刷新表格", parent);
    m_btn_emp_refresh->setEnabled(false);
    m_btn_emp_refresh->setMinimumWidth(80);
}
