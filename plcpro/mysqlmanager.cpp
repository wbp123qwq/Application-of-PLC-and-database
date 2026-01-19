#include "MySQLManager.h"
#include <QVariant>
#include <QDateTime>

MySQLManager::MySQLManager(QObject *parent) : QObject(parent)
{
}

MySQLManager::~MySQLManager()
{
    disconnectMySQL();
}

bool MySQLManager::connectMySQL(const QString& host, const QString& dbName, const QString& empTableName,
                                const QString& user, const QString& password, int port)
{
    m_currentDbName = dbName;
    m_currentEmpTableName = empTableName;

    if (QSqlDatabase::contains("qt_sql_default_connection")) {
        m_db = QSqlDatabase::database("qt_sql_default_connection");
    } else {
        m_db = QSqlDatabase::addDatabase("QMYSQL");
    }

    m_db.setHostName(host);
    m_db.setDatabaseName(dbName);
    m_db.setUserName(user);
    m_db.setPassword(password);
    m_db.setPort(port);
    m_db.setConnectOptions("MYSQL_OPT_RECONNECT=1;MYSQL_INIT_COMMAND=SET NAMES utf8mb4");

    bool success = m_db.open();
    if (success) {
        bool tableCreated = createEmployeeTable(empTableName);
        if (tableCreated) {
            emit dbOperateResult(QString("MySQL连接成功，员工表【%1】已就绪").arg(empTableName));
        } else {
            emit dbOperateResult(QString("MySQL连接成功，员工表【%1】创建失败").arg(empTableName), true);
        }
    } else {
        recordError(m_db.lastError());
        emit dbOperateResult(m_lastError, true);
    }

    return success;
}

void MySQLManager::disconnectMySQL()
{
    if (m_db.isOpen()) {
        m_db.close();
    }
    m_currentDbName.clear();
    m_currentEmpTableName.clear();
    emit dbOperateResult("MySQL已断开连接");
}

bool MySQLManager::isConnected() const
{
    return m_db.isOpen();
}

bool MySQLManager::createEmployeeTable(const QString& empTableName)
{
    if (!m_db.isOpen()) {
        emit dbOperateResult("未连接MySQL数据库，无法创建表", true);
        return false;
    }

    QSqlQuery query;
    QString createSql = QString("CREATE TABLE IF NOT EXISTS %1 ("
                                "id INT AUTO_INCREMENT PRIMARY KEY, "
                                "name VARCHAR(50) NOT NULL, "
                                "age INT NOT NULL DEFAULT 0, "
                                "gender INT NOT NULL DEFAULT 0, "
                                "department VARCHAR(100) NOT NULL DEFAULT '', "
                                "jobtitle VARCHAR(100) NOT NULL DEFAULT '', "
                                "workyears INT NOT NULL DEFAULT 0, "
                                "phone VARCHAR(20) NOT NULL DEFAULT '', "
                                "email VARCHAR(100) NOT NULL DEFAULT '', "
                                "hiredate DATETIME NOT NULL, "
                                "remark TEXT DEFAULT ''"
                                ") ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;").arg(empTableName);

    bool success = query.exec(createSql);
    if (success) {
        emit dbOperateResult(QString("表【%1】创建成功（或已存在）").arg(empTableName));
    } else {
        recordError(query.lastError());
        emit dbOperateResult(QString("表创建失败：%1").arg(m_lastError), true);
    }
    return success;
}

bool MySQLManager::addEmployee(const Employee& emp, const QString& empTableName)
{
    if (!m_db.isOpen()) {
        QString errMsg = "未连接MySQL数据库";
        emit dbOperateResult(errMsg, true);
        return false;
    }

    if (emp.m_name.isEmpty()) {
        QString errMsg = "新增失败：员工姓名不能为空";
        emit dbOperateResult(errMsg, true);
        return false;
    }
    if (emp.m_age <= 0 || emp.m_age > 120) {
        QString errMsg = QString("新增失败：员工年龄必须在1-120之间（当前：%1）").arg(emp.m_age);
        emit dbOperateResult(errMsg, true);
        return false;
    }

    QSqlQuery query;
    QString sql = QString("INSERT INTO %1 (name, age, gender, department, jobtitle, workyears, phone, email, hiredate, remark) "
                          "VALUES (:name, :age, :gender, :department, :jobTitle, :workYears, :phone, :email, :hireDate, :remark)").arg(empTableName);

    query.prepare(sql);
    query.bindValue(":name", emp.m_name);
    query.bindValue(":age", emp.m_age);
    query.bindValue(":gender", emp.m_gender);
    query.bindValue(":department", emp.m_department);
    query.bindValue(":jobTitle", emp.m_jobTitle);
    query.bindValue(":workYears", emp.m_workYears);
    query.bindValue(":phone", emp.m_phone);
    query.bindValue(":email", emp.m_email);
    query.bindValue(":hireDate", emp.m_hireDate.toLocalTime());
    query.bindValue(":remark", emp.m_remark);

    bool success = query.exec();
    if (success) {
        QString sucMsg = QString("员工【%1】新增成功").arg(emp.m_name);
        emit dbOperateResult(sucMsg);
    } else {
        QSqlError sqlErr = query.lastError();
        QString errMsg = QString("新增失败：%1（SQL语句：%2）").arg(sqlErr.text()).arg(sql);
        emit dbOperateResult(errMsg, true);
    }

    return success;
}

bool MySQLManager::deleteEmployee(int empId, const QString& empTableName)
{
    if (!m_db.isOpen()) {
        emit dbOperateResult("未连接MySQL数据库", true);
        return false;
    }

    QSqlQuery query;
    QString sql = QString("DELETE FROM %1 WHERE id = :id").arg(empTableName);
    query.prepare(sql);
    query.bindValue(":id", empId);

    bool success = query.exec();
    if (success) {
        if (query.numRowsAffected() > 0) {
            emit dbOperateResult("员工删除成功");
        } else {
            emit dbOperateResult("未找到该员工ID", true);
            success = false;
        }
    } else {
        recordError(query.lastError());
        emit dbOperateResult(m_lastError, true);
    }

    return success;
}

bool MySQLManager::updateEmployee(const Employee& emp, const QString& empTableName)
{
    if (!m_db.isOpen()) {
        emit dbOperateResult("未连接MySQL数据库", true);
        return false;
    }

    if (emp.m_id <= 0) {
        emit dbOperateResult("修改失败：员工ID无效", true);
        return false;
    }

    if (emp.m_name.isEmpty()) {
        emit dbOperateResult("修改失败：员工姓名不能为空", true);
        return false;
    }
    if (emp.m_age <= 0 || emp.m_age > 120) {
        emit dbOperateResult("修改失败：员工年龄必须在1-120之间", true);
        return false;
    }

    QSqlQuery query;
    QString sql = QString("UPDATE %1 SET "
                          "name = :name, age = :age, gender = :gender, department = :department, "
                          "jobTitle = :jobTitle, workYears = :workYears, phone = :phone, "
                          "email = :email, hireDate = :hireDate, remark = :remark "
                          "WHERE id = :id").arg(empTableName);

    query.prepare(sql);
    query.bindValue(":name", emp.m_name);
    query.bindValue(":age", emp.m_age);
    query.bindValue(":gender", emp.m_gender);
    query.bindValue(":department", emp.m_department);
    query.bindValue(":jobTitle", emp.m_jobTitle);
    query.bindValue(":workYears", emp.m_workYears);
    query.bindValue(":phone", emp.m_phone);
    query.bindValue(":email", emp.m_email);
    query.bindValue(":hireDate", emp.m_hireDate.toString("yyyy-MM-dd HH:mm:ss"));
    query.bindValue(":remark", emp.m_remark);
    query.bindValue(":id", emp.m_id);

    bool success = query.exec();
    if (success) {
        if (query.numRowsAffected() > 0) {
            emit dbOperateResult(QString("员工【%1】信息修改成功").arg(emp.m_name));
        } else {
            emit dbOperateResult("修改失败：未找到该员工ID", true);
            success = false;
        }
    } else {
        recordError(query.lastError());
        emit dbOperateResult(m_lastError, true);
    }

    return success;
}

Employee MySQLManager::getEmployeeById(int empId, const QString& empTableName)
{
    Employee emp;
    if (!m_db.isOpen()) {
        emit dbOperateResult("未连接MySQL数据库", true);
        return emp;
    }

    QSqlQuery query;
    QString sql = QString("SELECT * FROM %1 WHERE id = :id").arg(empTableName);
    query.prepare(sql);
    query.bindValue(":id", empId);

    if (query.exec() && query.next()) {
        emp.m_id = query.value("id").toInt();
        emp.m_name = query.value("name").toString();
        emp.m_age = query.value("age").toInt();
        emp.m_gender = query.value("gender").toInt();
        emp.m_department = query.value("department").toString();
        emp.m_jobTitle = query.value("jobTitle").toString();
        emp.m_workYears = query.value("workYears").toInt();
        emp.m_phone = query.value("phone").toString();
        emp.m_email = query.value("email").toString();
        emp.m_hireDate = QDateTime::fromString(query.value("hireDate").toString(), "yyyy-MM-dd HH:mm:ss");
        emp.m_remark = query.value("remark").toString();
    } else {
        emit dbOperateResult("未找到该员工信息", true);
    }

    return emp;
}

QList<Employee> MySQLManager::getAllEmployees(const QString& empTableName)
{
    QList<Employee> empList;

    if (!m_db.isOpen()) {
        emit dbOperateResult("查询失败：数据库未连接", true);
        return empList;
    }
    if (empTableName.isEmpty()) {
        emit dbOperateResult("查询失败：表名为空", true);
        return empList;
    }

    QString sql = QString("SELECT id, name, age, gender, department, jobtitle, workyears, phone, email, hiredate FROM %1;").arg(empTableName);
    QSqlQuery query;

    bool success = query.exec(sql);
    if (!success) {
        QSqlError sqlErr = query.lastError();
        emit dbOperateResult(QString("查询员工数据失败：%1").arg(sqlErr.text()), true);
        return empList;
    }

    while (query.next()) {
        Employee emp;
        emp.m_id = query.value(0).toInt();
        emp.m_name = query.value(1).toString();
        emp.m_age = query.value(2).toInt();
        emp.m_gender = query.value(3).toInt();
        emp.m_department = query.value(4).toString();
        emp.m_jobTitle = query.value(5).toString();
        emp.m_workYears = query.value(6).toInt();
        emp.m_phone = query.value(7).toString();
        emp.m_email = query.value(8).toString();
        emp.m_hireDate = query.value(9).toDateTime();

        empList.append(emp);
    }

    return empList;
}

bool MySQLManager::isEmployeeExist(const QString& empName, const QString& empTableName)
{
    if (!m_db.isOpen()) {
        return false;
    }

    QSqlQuery query;
    QString sql = QString("SELECT id FROM %1 WHERE name = :name").arg(empTableName);
    query.prepare(sql);
    query.bindValue(":name", empName);

    if (query.exec() && query.next()) {
        return true;
    }

    return false;
}

void MySQLManager::recordError(const QSqlError& error)
{
    m_lastError = QString("数据库错误：%1（%2）").arg(error.text()).arg(error.driverText());
}
