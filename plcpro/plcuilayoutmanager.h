#ifndef PLCUILAYOUTMANAGER_H
#define PLCUILAYOUTMANAGER_H

#include <QObject>
#include <QWidget>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include "PLCUiControlCreator.h"

class PLCUiLayoutManager : public QObject
{
    Q_OBJECT
public:
    explicit PLCUiLayoutManager(PLCUiControlCreator* uiCreator, QWidget* plcWidget, QWidget* empWidget, QObject *parent = nullptr);
    ~PLCUiLayoutManager() override = default;

private:
    PLCUiControlCreator* m_uiCreator;
    QWidget* m_plcWidget;
    QWidget* m_empWidget;

    void setupPlcMainLayout();
    QGroupBox* setupConnectGroup();
    QGroupBox* setupConfigGroup();
    QGroupBox* setupOperateGroup();
    QGroupBox* setupMonitorGroup();
    QGroupBox* setupStatusGroup();

    void setupEmpMainLayout();
    QGroupBox* setupMySqlConnectGroup();
    QGroupBox* setupEmployeeInputGroup();
    QGroupBox* setupEmployeeOperateGroup();
    QGroupBox* setupEmployeeTableGroup();
};

#endif // PLCUILAYOUTMANAGER_H
