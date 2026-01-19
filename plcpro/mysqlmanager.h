#ifndef MYSQLMANAGER_H
#define MYSQLMANAGER_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QList>
#include "Employee.h"

class MySQLManager : public QObject
{
    Q_OBJECT
public:
    bool isDbConnected() const;

    explicit MySQLManager(QObject *parent = nullptr);
    ~MySQLManager() override;

    bool connectMySQL(const QString& host, const QString& dbName, const QString& empTableName,
                      const QString& user, const QString& password, int port = 3306);
    void disconnectMySQL();
    bool isConnected() const;

    bool createEmployeeTable(const QString& empTableName = "yuangong");
    bool addEmployee(const Employee& emp, const QString& empTableName = "yuangong");
    bool deleteEmployee(int empId, const QString& empTableName = "yuangong");
    bool updateEmployee(const Employee& emp, const QString& empTableName = "yuangong");
    Employee getEmployeeById(int empId, const QString& empTableName = "yuangong");
    QList<Employee> getAllEmployees(const QString& empTableName = "yuangong");
    bool isEmployeeExist(const QString& empName, const QString& empTableName = "yuangong");

    QString getCurrentDbName() const { return m_currentDbName; }
    QString getCurrentEmpTableName() const { return m_currentEmpTableName; }

signals:
    void dbOperateResult(const QString& msg, bool isError = false);

private:
    QSqlDatabase m_db;
    QString m_lastError;
    QString m_currentDbName;
    QString m_currentEmpTableName;

    void recordError(const QSqlError& error);
};

#endif // MYSQLMANAGER_H
