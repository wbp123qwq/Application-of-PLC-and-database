#include "PLCBusinessLogic.h"
#include <QString>
#include <QRegularExpression>
#include <QTableWidgetItem>
#include <QDate>
#include <QHeaderView>
#include <QTimer>
#include <QIntValidator>
#include <QPushButton>
#include <QTableWidget>

PLCBusinessLogic::PLCBusinessLogic(PLCUiControlCreator* uiCreator, QObject *parent)
    : QObject(parent)
    , m_uiCreator(uiCreator)
    , m_plc(new TS7Client())
    , m_monitorTimer(new QTimer(this))
    , m_isMonitoring(false)
    , m_mysqlManager(new MySQLManager(this))
{
    connect(m_uiCreator->getBtnConnect(), &QPushButton::clicked, this, &PLCBusinessLogic::on_btn_connect_clicked);
    connect(m_uiCreator->getBtnDisconnect(), &QPushButton::clicked, this, &PLCBusinessLogic::on_btn_disconnect_clicked);
    connect(m_uiCreator->getBtnWrite(), &QPushButton::clicked, this, &PLCBusinessLogic::on_btn_write_clicked);
    connect(m_uiCreator->getBtnRead(), &QPushButton::clicked, this, &PLCBusinessLogic::on_btn_read_clicked);
    connect(m_uiCreator->getBtnStartMonitor(), &QPushButton::clicked, this, &PLCBusinessLogic::on_btn_start_monitor_clicked);
    connect(m_uiCreator->getBtnStopMonitor(), &QPushButton::clicked, this, &PLCBusinessLogic::on_btn_stop_monitor_clicked);
    connect(m_monitorTimer, &QTimer::timeout, this, &PLCBusinessLogic::monitorPLCData);

    connect(m_uiCreator->getBtnMysqlConnect(), &QPushButton::clicked, this, &PLCBusinessLogic::on_btn_mysql_connect_clicked);
    connect(m_uiCreator->getBtnMysqlDisconnect(), &QPushButton::clicked, this, &PLCBusinessLogic::on_btn_mysql_disconnect_clicked);
    connect(m_mysqlManager, &MySQLManager::dbOperateResult, this, &PLCBusinessLogic::on_mysql_operate_result);

    connect(m_uiCreator->getBtnEmpAdd(), &QPushButton::clicked, this, &PLCBusinessLogic::on_btn_emp_add_clicked);
    connect(m_uiCreator->getBtnEmpDelete(), &QPushButton::clicked, this, &PLCBusinessLogic::on_btn_emp_delete_clicked);
    connect(m_uiCreator->getBtnEmpUpdate(), &QPushButton::clicked, this, &PLCBusinessLogic::on_btn_emp_update_clicked);
    connect(m_uiCreator->getBtnEmpQuery(), &QPushButton::clicked, this, &PLCBusinessLogic::on_btn_emp_query_clicked);
    connect(m_uiCreator->getBtnEmpRefresh(), &QPushButton::clicked, this, &PLCBusinessLogic::on_btn_emp_refresh_clicked);
    connect(m_uiCreator->getTwEmployee(), &QTableWidget::itemClicked, this, &PLCBusinessLogic::on_emp_table_item_clicked);

    m_uiCreator->getLeMysqlPort()->setValidator(new QIntValidator(1, 65535, this));
    m_uiCreator->getLeEmpAge()->setValidator(new QIntValidator(1, 120, this));
    m_uiCreator->getLeEmpYears()->setValidator(new QIntValidator(0, 100, this));
}

PLCBusinessLogic::~PLCBusinessLogic()
{
    if (m_monitorTimer->isActive()) m_monitorTimer->stop();
    if (m_plc->Connected()) m_plc->Disconnect();
    delete m_plc;
}

void PLCBusinessLogic::updateConnStatus(bool isConnected)
{
    if (isConnected) {
        m_uiCreator->getLabConnStatus()->setText("已连接");
        m_uiCreator->getLabConnStatus()->setStyleSheet("color: #2ecc71; font-weight: bold;");
        m_uiCreator->getBtnWrite()->setEnabled(true);
        m_uiCreator->getBtnRead()->setEnabled(true);
        m_uiCreator->getBtnStartMonitor()->setEnabled(true);
        m_uiCreator->getBtnDisconnect()->setEnabled(true);
        m_uiCreator->getLeWriteData()->setEnabled(true);
        m_uiCreator->getLeMonitorInterval()->setEnabled(true);
    } else {
        m_uiCreator->getLabConnStatus()->setText("未连接");
        m_uiCreator->getLabConnStatus()->setStyleSheet("color: #e74c3c; font-weight: bold;");
        m_uiCreator->getBtnWrite()->setEnabled(false);
        m_uiCreator->getBtnRead()->setEnabled(false);
        m_uiCreator->getBtnStartMonitor()->setEnabled(false);
        m_uiCreator->getBtnStopMonitor()->setEnabled(false);
        m_uiCreator->getBtnDisconnect()->setEnabled(false);
        m_uiCreator->getLeWriteData()->setEnabled(false);
        m_uiCreator->getLeMonitorInterval()->setEnabled(false);
        m_isMonitoring = false;
    }
}

void PLCBusinessLogic::updateMysqlConnStatus(bool isConnected)
{
    if (isConnected) {
        m_uiCreator->getLabMysqlStatus()->setText("已连接");
        m_uiCreator->getLabMysqlStatus()->setStyleSheet("color: #2ecc71; font-weight: bold;");
        m_uiCreator->getBtnMysqlDisconnect()->setEnabled(true);
        m_uiCreator->getBtnEmpAdd()->setEnabled(true);
        m_uiCreator->getBtnEmpDelete()->setEnabled(true);
        m_uiCreator->getBtnEmpUpdate()->setEnabled(true);
        m_uiCreator->getBtnEmpQuery()->setEnabled(true);
        m_uiCreator->getBtnEmpRefresh()->setEnabled(true);
        m_uiCreator->getBtnMysqlConnect()->setEnabled(false);
        on_btn_emp_refresh_clicked();
    } else {
        m_uiCreator->getLabMysqlStatus()->setText("未连接");
        m_uiCreator->getLabMysqlStatus()->setStyleSheet("color: #e74c3c; font-weight: bold;");
        m_uiCreator->getBtnMysqlDisconnect()->setEnabled(false);
        m_uiCreator->getBtnEmpAdd()->setEnabled(false);
        m_uiCreator->getBtnEmpDelete()->setEnabled(false);
        m_uiCreator->getBtnEmpUpdate()->setEnabled(false);
        m_uiCreator->getBtnEmpQuery()->setEnabled(false);
        m_uiCreator->getBtnEmpRefresh()->setEnabled(false);
        m_uiCreator->getBtnMysqlConnect()->setEnabled(true);
        m_uiCreator->getTwEmployee()->setRowCount(0);
    }
}

int PLCBusinessLogic::getS7AreaCode()
{
    QString area = m_uiCreator->getCbxArea()->currentText();
    if (area == "DB") return S7AreaDB;
    if (area == "M") return S7AreaMK;
    if (area == "I") return S7AreaPI;
    if (area == "Q") return S7AreaPQ;
    return S7AreaDB;
}

DataType PLCBusinessLogic::getSelectedDataType()
{
    QString type = m_uiCreator->getCbxDataType()->currentText();
    if (type == "16位整数") return Int16;
    if (type == "32位整数") return Int32;
    if (type == "浮点数") return Float32;
    return Int16;
}

int PLCBusinessLogic::getWordLenByDataType(DataType type)
{
    if (type == Int16) return S7WLWord;
    if (type == Int32) return S7WLDWord;
    if (type == Float32) return S7WLReal;
    return S7WLWord;
}

void PLCBusinessLogic::showTips(const QString &text, bool isError)
{
    m_uiCreator->getLabTips()->setText(text);
    if (isError) {
        m_uiCreator->getLabTips()->setStyleSheet("color: #e74c3c;");
    } else {
        m_uiCreator->getLabTips()->setStyleSheet("color: #34495e;");
    }
}

void PLCBusinessLogic::on_btn_mysql_connect_clicked()
{
    QString host = m_uiCreator->getLeMysqlHost()->text().trimmed();
    QString dbName = m_uiCreator->getLeMysqlDb()->text().trimmed();
    QString empTableName = m_uiCreator->getLeMysqlEmpTable()->text().trimmed();
    QString user = m_uiCreator->getLeMysqlUser()->text().trimmed();
    QString pwd = m_uiCreator->getLeMysqlPwd()->text().trimmed();
    QString portStr = m_uiCreator->getLeMysqlPort()->text().trimmed();

    if (empTableName.isEmpty()) {
        on_mysql_operate_result("错误：员工表名不能为空！", true);
        return;
    }

    if (host.isEmpty() || dbName.isEmpty() || user.isEmpty() || portStr.isEmpty()) {
        on_mysql_operate_result("错误：MySQL连接参数不能为空！", true);
        return;
    }
    int port = portStr.toInt();
    if (port <= 0 || port > 65535) {
        on_mysql_operate_result("错误：端口号必须是1-65535之间的整数！", true);
        return;
    }

    bool isSuccess = m_mysqlManager->connectMySQL(host, dbName, empTableName, user, pwd, port);
    updateMysqlConnStatus(isSuccess);
    if (isSuccess) {
        on_btn_emp_refresh_clicked();
    }
}

void PLCBusinessLogic::on_btn_mysql_disconnect_clicked()
{
    m_mysqlManager->disconnectMySQL();
    updateMysqlConnStatus(false);
}

void PLCBusinessLogic::on_mysql_operate_result(const QString& msg, bool isError)
{
    showTips(msg, isError);
}

Employee PLCBusinessLogic::getEmployeeFromUI()
{
    Employee emp;
    bool idOk;
    emp.m_id = m_uiCreator->getLeEmpId()->text().toInt(&idOk);
    emp.m_name = m_uiCreator->getLeEmpName()->text().trimmed();
    emp.m_age = m_uiCreator->getLeEmpAge()->text().toInt();
    emp.m_gender = m_uiCreator->getCbxEmpGender()->currentIndex();
    emp.m_department = m_uiCreator->getLeEmpDep()->text().trimmed();
    emp.m_jobTitle = m_uiCreator->getLeEmpJob()->text().trimmed();
    emp.m_workYears = m_uiCreator->getLeEmpYears()->text().toInt();
    emp.m_phone = m_uiCreator->getLeEmpPhone()->text().trimmed();
    emp.m_email = m_uiCreator->getLeEmpEmail()->text().trimmed();
    emp.m_hireDate = m_uiCreator->getDeEmpHire()->dateTime();
    emp.m_remark = m_uiCreator->getTeEmpRemark()->toPlainText().trimmed();

    return emp;
}

void PLCBusinessLogic::fillEmployeeToUI(const Employee& emp)
{
    m_uiCreator->getLeEmpId()->setText(QString::number(emp.m_id));
    m_uiCreator->getLeEmpName()->setText(emp.m_name);
    m_uiCreator->getLeEmpAge()->setText(QString::number(emp.m_age));
    m_uiCreator->getCbxEmpGender()->setCurrentIndex(emp.m_gender);
    m_uiCreator->getLeEmpDep()->setText(emp.m_department);
    m_uiCreator->getLeEmpJob()->setText(emp.m_jobTitle);
    m_uiCreator->getLeEmpYears()->setText(QString::number(emp.m_workYears));
    m_uiCreator->getLeEmpPhone()->setText(emp.m_phone);
    m_uiCreator->getLeEmpEmail()->setText(emp.m_email);
    m_uiCreator->getDeEmpHire()->setDateTime(emp.m_hireDate);
    m_uiCreator->getDeEmpHire()->setDisplayFormat("yyyy-MM-dd");
    m_uiCreator->getTeEmpRemark()->setText(emp.m_remark);
}

void PLCBusinessLogic::fillEmployeeTable(const QList<Employee>& empList)
{
    QTableWidget* table = m_uiCreator->getTwEmployee();
    if (!table) {
        showTips("错误：员工表格控件未初始化！", true);
        return;
    }
    table->setRowCount(0);

    QStringList headers = {"ID", "姓名", "年龄", "性别", "部门", "职位", "工龄", "电话", "邮箱", "入职日期"};
    table->setColumnCount(headers.count());
    table->setHorizontalHeaderLabels(headers);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    for (int i = 0; i < empList.count(); ++i) {
        const Employee& emp = empList.at(i);
        table->insertRow(i);

        table->setItem(i, 0, new QTableWidgetItem(QString::number(emp.m_id)));
        table->setItem(i, 1, new QTableWidgetItem(emp.m_name));
        table->setItem(i, 2, new QTableWidgetItem(QString::number(emp.m_age)));
        table->setItem(i, 3, new QTableWidgetItem(emp.m_gender == 0 ? "女" : "男"));
        table->setItem(i, 4, new QTableWidgetItem(emp.m_department));
        table->setItem(i, 5, new QTableWidgetItem(emp.m_jobTitle));
        table->setItem(i, 6, new QTableWidgetItem(QString::number(emp.m_workYears)));
        table->setItem(i, 7, new QTableWidgetItem(emp.m_phone));
        table->setItem(i, 8, new QTableWidgetItem(emp.m_email));
        table->setItem(i, 9, new QTableWidgetItem(emp.m_hireDate.toString("yyyy-MM-dd")));

        for (int j = 0; j < table->columnCount(); ++j) {
            QTableWidgetItem* item = table->item(i, j);
            if (item) {
                item->setFlags(item->flags() & ~Qt::ItemIsEditable);
            }
        }
    }

    table->setSelectionMode(QTableWidget::SingleSelection);
    table->setSelectionBehavior(QTableWidget::SelectRows);
}

bool PLCBusinessLogic::validateEmployeeData(const Employee& emp, bool isUpdate)
{
    if (isUpdate && emp.m_id <= 0) {
        showTips("错误：修改员工必须填写有效的员工ID！", true);
        return false;
    }

    if (emp.m_name.isEmpty()) {
        showTips("错误：员工姓名不能为空！", true);
        return false;
    }

    if (emp.m_age <= 0 || emp.m_age > 120) {
        showTips("错误：员工年龄必须在1-120之间！", true);
        return false;
    }

    if (emp.m_workYears < 0 || emp.m_workYears > 100) {
        showTips("错误：员工工龄必须在0-100之间！", true);
        return false;
    }

    QRegularExpression phoneRegex("^1[3-9]\\d{9}$|^0\\d{2,3}-\\d{7,8}$");
    if (!emp.m_phone.isEmpty() && !phoneRegex.match(emp.m_phone).hasMatch()) {
        showTips("警告：电话号码格式不正确（支持11位手机号或0xx-xxxxxxx固定电话）", false);
    }

    QRegularExpression emailRegex("^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}$");
    if (!emp.m_email.isEmpty() && !emailRegex.match(emp.m_email).hasMatch()) {
        showTips("错误：电子邮箱格式不正确！", true);
        return false;
    }

    return true;
}

void PLCBusinessLogic::on_btn_emp_add_clicked()
{
    m_uiCreator->getLeEmpId()->clear();
    Employee emp = getEmployeeFromUI();
    emp.m_id = 0;
    if (emp.m_gender < 0 || emp.m_gender > 1) emp.m_gender = 0;

    if (!validateEmployeeData(emp, false)) {
        return;
    }

    QString empTableName = m_mysqlManager->getCurrentEmpTableName();
    bool success = m_mysqlManager->addEmployee(emp, empTableName);

    if (success) {
        clearEmployeeUI();
        on_btn_emp_refresh_clicked();
    }
}

void PLCBusinessLogic::on_btn_emp_delete_clicked()
{
    QTableWidget* table = m_uiCreator->getTwEmployee();
    int selectedRow = table->currentRow();
    QString empTableName = m_mysqlManager->getCurrentEmpTableName();

    if (selectedRow >= 0) {
        bool idOk;
        int empId = table->item(selectedRow, 0)->text().toInt(&idOk);
        if (idOk && empId > 0) {
            bool success = m_mysqlManager->deleteEmployee(empId, empTableName);
            if (success) {
                clearEmployeeUI();
                on_btn_emp_refresh_clicked();
            }
            return;
        }
    }

    bool idOk;
    int empId = m_uiCreator->getLeEmpId()->text().toInt(&idOk);
    if (!idOk || empId <= 0) {
        showTips("错误：请先选择表格中的员工行，或填写有效的员工ID！", true);
        return;
    }

    bool success = m_mysqlManager->deleteEmployee(empId, empTableName);
    if (success) {
        clearEmployeeUI();
        on_btn_emp_refresh_clicked();
    }
}

void PLCBusinessLogic::on_btn_emp_update_clicked()
{
    Employee emp = getEmployeeFromUI();

    if (!validateEmployeeData(emp, true)) {
        return;
    }

    QString empTableName = m_mysqlManager->getCurrentEmpTableName();
    bool success = m_mysqlManager->updateEmployee(emp, empTableName);

    if (success) {
        on_btn_emp_refresh_clicked();
    }
}

void PLCBusinessLogic::on_btn_emp_query_clicked()
{
    bool idOk;
    int empId = m_uiCreator->getLeEmpId()->text().toInt(&idOk);
    QString empTableName = m_mysqlManager->getCurrentEmpTableName();

    if (!idOk || empId <= 0) {
        showTips("错误：查询员工必须填写有效的员工ID！", true);
        return;
    }

    Employee emp = m_mysqlManager->getEmployeeById(empId, empTableName);
    if (emp.m_id > 0) {
        fillEmployeeToUI(emp);
    }
}

void PLCBusinessLogic::on_btn_connect_clicked()
{
    QString ip = m_uiCreator->getLeIp()->text().trimmed();
    if (ip.isEmpty()) {
        showTips("错误：PLC IP地址不能为空！", true);
        return;
    }

    if (m_plc->Connected()) {
        m_plc->Disconnect();
    }

    int ret = m_plc->ConnectTo(ip.toStdString().c_str(), 0, 1);
    if (ret == 0) {
        updateConnStatus(true);
        showTips(QString("成功：已连接到 PLC [%1]").arg(ip), false);
    } else {
        updateConnStatus(false);
        showTips(QString("错误：PLC连接失败，错误码：%1").arg(ret), true);
    }
}

void PLCBusinessLogic::on_btn_disconnect_clicked()
{
    if (m_plc->Connected()) {
        m_plc->Disconnect();
        updateConnStatus(false);
        showTips("提示：已断开与PLC的连接", false);
    } else {
        showTips("提示：未连接到任何PLC，无需断开", true);
    }
}

void PLCBusinessLogic::on_btn_write_clicked()
{
    if (!m_plc->Connected()) {
        showTips("错误：请先连接PLC！", true);
        return;
    }

    QString writeData = m_uiCreator->getLeWriteData()->text().trimmed();
    if (writeData.isEmpty()) {
        showTips("错误：写入数据不能为空！", true);
        return;
    }

    bool dbOk;
    int dbNum = m_uiCreator->getLeDbNum()->text().toInt(&dbOk, 10);
    if (!dbOk || dbNum < 1) {
        showTips("错误：DB编号必须为正整数！", true);
        return;
    }

    bool addrOk;
    int startAddr = m_uiCreator->getLeStartAddr()->text().toInt(&addrOk, 10);
    if (!addrOk || startAddr < 0) {
        showTips("错误：起始地址必须为非负整数！", true);
        return;
    }

    DataType dataType = getSelectedDataType();
    int dataLen = (dataType == Int16) ? 2 : 4;
    int wordLen = getWordLenByDataType(dataType);
    void* dataBuf = nullptr;
    bool convertOk = false;

    if (dataType == Int16) {
        uint16_t* buf = new uint16_t;
        *buf = writeData.toUInt(&convertOk, 10);
        dataBuf = buf;
    } else if (dataType == Int32) {
        uint32_t* buf = new uint32_t;
        *buf = writeData.toUInt(&convertOk, 10);
        dataBuf = buf;
    } else if (dataType == Float32) {
        float* buf = new float;
        *buf = writeData.toFloat(&convertOk);
        dataBuf = buf;
    }

    if (!convertOk) {
        showTips("错误：数据格式不匹配，请输入对应类型的数值！", true);
        if (dataType == Int16 && dataBuf) delete (uint16_t*)dataBuf;
        else if (dataType == Int32 && dataBuf) delete (uint32_t*)dataBuf;
        else if (dataType == Float32 && dataBuf) delete (float*)dataBuf;
        return;
    }

    int ret = -1;
    int areaCode = getS7AreaCode();
    if (areaCode == S7AreaDB) {
        ret = m_plc->DBWrite(dbNum, startAddr, dataLen, dataBuf);
    } else {
        ret = m_plc->WriteArea(areaCode, 0, startAddr, dataLen, wordLen, dataBuf);
    }

    if (ret == 0) {
        showTips(QString("成功：数据已写入PLC [区域：%1 | DB：%2 | 地址：%3]")
                     .arg(m_uiCreator->getCbxArea()->currentText())
                     .arg(dbNum)
                     .arg(startAddr), false);
    } else {
        showTips(QString("错误：数据写入失败，错误码：%1").arg(ret), true);
    }

    if (dataType == Int16 && dataBuf) delete (uint16_t*)dataBuf;
    else if (dataType == Int32 && dataBuf) delete (uint32_t*)dataBuf;
    else if (dataType == Float32 && dataBuf) delete (float*)dataBuf;
}

void PLCBusinessLogic::on_btn_read_clicked()
{
    if (!m_plc->Connected()) {
        showTips("错误：请先连接PLC！", true);
        return;
    }

    bool dbOk;
    int dbNum = m_uiCreator->getLeDbNum()->text().toInt(&dbOk, 10);
    if (!dbOk || dbNum < 1) {
        showTips("错误：DB编号必须为正整数！", true);
        return;
    }

    bool addrOk;
    int startAddr = m_uiCreator->getLeStartAddr()->text().toInt(&addrOk, 10);
    if (!addrOk || startAddr < 0) {
        showTips("错误：起始地址必须为非负整数！", true);
        return;
    }

    DataType dataType = getSelectedDataType();
    int dataLen = (dataType == Int16) ? 2 : 4;
    int wordLen = getWordLenByDataType(dataType);
    void* dataBuf = nullptr;

    if (dataType == Int16) dataBuf = new uint16_t;
    else if (dataType == Int32) dataBuf = new uint32_t;
    else if (dataType == Float32) dataBuf = new float;

    int ret = -1;
    int areaCode = getS7AreaCode();
    if (areaCode == S7AreaDB) {
        ret = m_plc->DBRead(dbNum, startAddr, dataLen, dataBuf);
    } else {
        ret = m_plc->ReadArea(areaCode, 0, startAddr, dataLen, wordLen, dataBuf);
    }

    if (ret == 0) {
        QString readResult;
        if (dataType == Int16) {
            readResult = QString::number(*(uint16_t*)dataBuf);
        } else if (dataType == Int32) {
            readResult = QString::number(*(uint32_t*)dataBuf);
        } else if (dataType == Float32) {
            readResult = QString::number(*(float*)dataBuf, 'f', 4);
        }

        m_uiCreator->getLeReadResult()->setText(readResult);
        showTips(QString("成功：已从PLC读取数据 [区域：%1 | DB：%2 | 地址：%3]")
                     .arg(m_uiCreator->getCbxArea()->currentText())
                     .arg(dbNum)
                     .arg(startAddr), false);
    } else {
        m_uiCreator->getLeReadResult()->clear();
        showTips(QString("错误：数据读取失败，错误码：%1").arg(ret), true);
    }

    if (dataType == Int16 && dataBuf) delete (uint16_t*)dataBuf;
    else if (dataType == Int32 && dataBuf) delete (uint32_t*)dataBuf;
    else if (dataType == Float32 && dataBuf) delete (float*)dataBuf;
}

void PLCBusinessLogic::on_btn_start_monitor_clicked()
{
    if (m_isMonitoring) {
        showTips("提示：已在监控中，无需重复启动！", true);
        return;
    }

    bool intervalOk;
    int interval = m_uiCreator->getLeMonitorInterval()->text().toInt(&intervalOk);
    if (!intervalOk || interval < 100) {
        showTips("错误：监控间隔必须为≥100的整数！", true);
        return;
    }

    m_monitorTimer->setInterval(interval);
    m_monitorTimer->start();
    m_isMonitoring = true;

    m_uiCreator->getBtnStartMonitor()->setEnabled(false);
    m_uiCreator->getBtnStopMonitor()->setEnabled(true);
    showTips(QString("提示：实时监控已启动，间隔：%1ms").arg(interval), false);
}

void PLCBusinessLogic::on_btn_stop_monitor_clicked()
{
    if (!m_isMonitoring) {
        showTips("提示：未在监控中，无需停止！", true);
        return;
    }

    m_monitorTimer->stop();
    m_isMonitoring = false;

    m_uiCreator->getBtnStartMonitor()->setEnabled(true);
    m_uiCreator->getBtnStopMonitor()->setEnabled(false);
    showTips("提示：实时监控已停止", false);
}

void PLCBusinessLogic::monitorPLCData()
{
    on_btn_read_clicked();
}

void PLCBusinessLogic::clearEmployeeUI()
{
    m_uiCreator->getLeEmpId()->clear();
    m_uiCreator->getLeEmpName()->clear();
    m_uiCreator->getLeEmpAge()->clear();
    m_uiCreator->getCbxEmpGender()->setCurrentIndex(0);
    m_uiCreator->getLeEmpDep()->clear();
    m_uiCreator->getLeEmpJob()->clear();
    m_uiCreator->getLeEmpYears()->clear();
    m_uiCreator->getLeEmpPhone()->clear();
    m_uiCreator->getLeEmpEmail()->clear();
    m_uiCreator->getDeEmpHire()->setDate(QDate::currentDate());
    m_uiCreator->getTeEmpRemark()->clear();
    m_uiCreator->getTwEmployee()->clearSelection();
}

void PLCBusinessLogic::on_btn_emp_refresh_clicked()
{
    QString empTableName = m_mysqlManager->getCurrentEmpTableName();
    if (empTableName.isEmpty()) {
        showTips("错误：员工表名不能为空！", true);
        return;
    }

    QList<Employee> empList = m_mysqlManager->getAllEmployees(empTableName);
    fillEmployeeTable(empList);
}

void PLCBusinessLogic::on_emp_table_item_clicked(QTableWidgetItem* item)
{
    if (!item) return;
    int row = item->row();
    QTableWidget* table = m_uiCreator->getTwEmployee();

    bool idOk;
    int empId = table->item(row, 0)->text().toInt(&idOk);
    if (!idOk || empId <= 0) return;

    QString empTableName = m_mysqlManager->getCurrentEmpTableName();
    Employee emp = m_mysqlManager->getEmployeeById(empId, empTableName);
    if (emp.m_id > 0) {
        fillEmployeeToUI(emp);
    }
}
