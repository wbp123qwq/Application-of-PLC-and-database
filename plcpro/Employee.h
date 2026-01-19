#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <QString>
#include <QDateTime>

class Employee
{
public:
    Employee() : m_id(0), m_age(0), m_gender(0), m_workYears(0) {}

    int m_id;
    QString m_name;
    int m_age;
    int m_gender;
    QString m_department;
    QString m_jobTitle;
    int m_workYears;
    QString m_phone;
    QString m_email;
    QDateTime m_hireDate;
    QString m_remark;

    void clear() {
        m_id = 0;
        m_name.clear();
        m_age = 0;
        m_gender = 0;
        m_department.clear();
        m_jobTitle.clear();
        m_workYears = 0;
        m_phone.clear();
        m_email.clear();
        m_hireDate = QDateTime::currentDateTime();
        m_remark.clear();
    }
};

#endif // EMPLOYEE_H
