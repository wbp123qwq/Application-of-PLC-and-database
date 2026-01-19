#include "PLCUiLayoutManager.h"
#include <QScrollArea>
#include <QLabel>
#include <QSizePolicy>
#include <QHeaderView>
#include <QScrollBar>
#include <QFrame>

PLCUiLayoutManager::PLCUiLayoutManager(PLCUiControlCreator* uiCreator, QWidget* plcWidget, QWidget* empWidget, QObject *parent)
    : QObject(parent)
    , m_uiCreator(uiCreator)
    , m_plcWidget(plcWidget)
    , m_empWidget(empWidget)
{
    setupPlcMainLayout();
    setupEmpMainLayout();
}

// ========== PLC布局（无修改） ==========
void PLCUiLayoutManager::setupPlcMainLayout()
{
    if (m_plcWidget->layout()) {
        delete m_plcWidget->layout();
    }

    QScrollArea* plcScrollArea = new QScrollArea(m_plcWidget);
    plcScrollArea->setWidgetResizable(true);
    plcScrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    plcScrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    QWidget* plcContentWidget = new QWidget(plcScrollArea);
    plcScrollArea->setWidget(plcContentWidget);

    QVBoxLayout* mainLayout = new QVBoxLayout(plcContentWidget);
    mainLayout->setContentsMargins(5, 5, 5, 5);
    mainLayout->setSpacing(5);

    QGroupBox* gbConn = setupConnectGroup();
    QGroupBox* gbConfig = setupConfigGroup();
    QGroupBox* gbOperate = setupOperateGroup();
    QGroupBox* gbMonitor = setupMonitorGroup();
    QGroupBox* gbStatus = setupStatusGroup();

    mainLayout->addWidget(gbConn);
    mainLayout->addWidget(gbConfig);
    mainLayout->addWidget(gbOperate);
    mainLayout->addWidget(gbMonitor);
    mainLayout->addWidget(gbStatus);

    QVBoxLayout* plcTabLayout = new QVBoxLayout(m_plcWidget);
    plcTabLayout->setContentsMargins(0, 0, 0, 0);
    plcTabLayout->addWidget(plcScrollArea);
}

QGroupBox* PLCUiLayoutManager::setupConnectGroup()
{
    QGroupBox* gbConn = new QGroupBox("PLC 连接设置", m_plcWidget);
    QGridLayout* connLayout = new QGridLayout(gbConn);
    connLayout->setSpacing(5);
    connLayout->setContentsMargins(5, 5, 5, 5);

    connLayout->addWidget(new QLabel("IP：", gbConn), 0, 0);
    connLayout->addWidget(m_uiCreator->getLeIp(), 0, 1);
    connLayout->addWidget(m_uiCreator->getBtnConnect(), 0, 2);
    connLayout->addWidget(m_uiCreator->getBtnDisconnect(), 0, 3);
    connLayout->addWidget(new QLabel("状态：", gbConn), 1, 0);
    connLayout->addWidget(m_uiCreator->getLabConnStatus(), 1, 1, 1, 3);

    return gbConn;
}

QGroupBox* PLCUiLayoutManager::setupConfigGroup()
{
    QGroupBox* gbConfig = new QGroupBox("读写配置", m_plcWidget);
    QGridLayout* configLayout = new QGridLayout(gbConfig);
    configLayout->setSpacing(5);
    configLayout->setContentsMargins(5, 5, 5, 5);

    configLayout->addWidget(new QLabel("区域：", gbConfig), 0, 0);
    configLayout->addWidget(m_uiCreator->getCbxArea(), 0, 1);
    configLayout->addWidget(new QLabel("DB号：", gbConfig), 0, 2);
    configLayout->addWidget(m_uiCreator->getLeDbNum(), 0, 3);
    configLayout->addWidget(new QLabel("地址：", gbConfig), 1, 0);
    configLayout->addWidget(m_uiCreator->getLeStartAddr(), 1, 1);
    configLayout->addWidget(new QLabel("类型：", gbConfig), 1, 2);
    configLayout->addWidget(m_uiCreator->getCbxDataType(), 1, 3);

    return gbConfig;
}

QGroupBox* PLCUiLayoutManager::setupOperateGroup()
{
    QGroupBox* gbOperate = new QGroupBox("数据操作", m_plcWidget);
    QGridLayout* operateLayout = new QGridLayout(gbOperate);
    operateLayout->setSpacing(5);
    operateLayout->setContentsMargins(5, 5, 5, 5);

    operateLayout->addWidget(new QLabel("写入：", gbOperate), 0, 0);
    operateLayout->addWidget(m_uiCreator->getLeWriteData(), 0, 1);
    operateLayout->addWidget(m_uiCreator->getBtnWrite(), 0, 2);
    operateLayout->addWidget(new QLabel("结果：", gbOperate), 1, 0);
    operateLayout->addWidget(m_uiCreator->getLeReadResult(), 1, 1);
    operateLayout->addWidget(m_uiCreator->getBtnRead(), 1, 2);

    return gbOperate;
}

QGroupBox* PLCUiLayoutManager::setupMonitorGroup()
{
    QGroupBox* gbMonitor = new QGroupBox("实时监控", m_plcWidget);
    QHBoxLayout* monitorLayout = new QHBoxLayout(gbMonitor);
    monitorLayout->setSpacing(5);
    monitorLayout->setContentsMargins(5, 5, 5, 5);

    monitorLayout->addWidget(new QLabel("间隔(ms)：", gbMonitor));
    monitorLayout->addWidget(m_uiCreator->getLeMonitorInterval());
    monitorLayout->addStretch(1);
    monitorLayout->addWidget(m_uiCreator->getBtnStartMonitor());
    monitorLayout->addWidget(m_uiCreator->getBtnStopMonitor());

    return gbMonitor;
}

QGroupBox* PLCUiLayoutManager::setupStatusGroup()
{
    QGroupBox* gbStatus = new QGroupBox("系统提示", m_plcWidget);
    QVBoxLayout* statusLayout = new QVBoxLayout(gbStatus);
    statusLayout->setContentsMargins(5, 5, 5, 5);

    statusLayout->addWidget(m_uiCreator->getLabTips());
    return gbStatus;
}

// ========== 员工布局（修改：添加表名输入框到MySQL连接组） ==========
void PLCUiLayoutManager::setupEmpMainLayout()
{
    if (m_empWidget->layout()) {
        delete m_empWidget->layout();
    }

    QVBoxLayout* mainLayout = new QVBoxLayout(m_empWidget);
    mainLayout->setContentsMargins(5, 5, 5, 5);
    mainLayout->setSpacing(5);

    mainLayout->addWidget(setupMySqlConnectGroup());
    mainLayout->addWidget(setupEmployeeInputGroup());
    mainLayout->addWidget(setupEmployeeOperateGroup());

    QGroupBox* gbEmpTable = setupEmployeeTableGroup();
    mainLayout->addWidget(gbEmpTable, 1);
}

QGroupBox* PLCUiLayoutManager::setupMySqlConnectGroup()
{
    QGroupBox* gbMysqlConn = new QGroupBox("MySQL 连接", m_empWidget);
    QGridLayout* mysqlLayout = new QGridLayout(gbMysqlConn);
    mysqlLayout->setSpacing(5);
    mysqlLayout->setContentsMargins(5, 5, 5, 5);

    mysqlLayout->addWidget(new QLabel("地址：", gbMysqlConn), 0, 0);
    mysqlLayout->addWidget(m_uiCreator->getLeMysqlHost(), 0, 1);
    mysqlLayout->addWidget(new QLabel("库名：", gbMysqlConn), 0, 2);
    mysqlLayout->addWidget(m_uiCreator->getLeMysqlDb(), 0, 3);
    mysqlLayout->addWidget(new QLabel("表名：", gbMysqlConn), 0, 4);
    mysqlLayout->addWidget(m_uiCreator->getLeMysqlEmpTable(), 0, 5);
    mysqlLayout->addWidget(new QLabel("端口：", gbMysqlConn), 0, 6);
    mysqlLayout->addWidget(m_uiCreator->getLeMysqlPort(), 0, 7);

    // 仅让最右侧列（端口列）拉伸，避免中间列间距过大
    mysqlLayout->setColumnStretch(7, 1);

    // 第1行：账号、密码、连接/断开按钮（优化对齐，可选：给按钮设置跨列实现对齐）
    mysqlLayout->addWidget(new QLabel("账号：", gbMysqlConn), 1, 0);
    mysqlLayout->addWidget(m_uiCreator->getLeMysqlUser(), 1, 1);
    mysqlLayout->addWidget(new QLabel("密码：", gbMysqlConn), 1, 2);
    mysqlLayout->addWidget(m_uiCreator->getLeMysqlPwd(), 1, 3);
    // 修正：添加控件时直接指定跨列数（参数5：跨列数，这里设为1保持原有布局，如需拉伸可设为2）
    mysqlLayout->addWidget(m_uiCreator->getBtnMysqlConnect(), 1, 4, 1, 1);
    mysqlLayout->addWidget(m_uiCreator->getBtnMysqlDisconnect(), 1, 5, 1, 1);

    // 可选：设置列拉伸权重，实现布局自适应（替代无效的 setColumnSpan，优化对齐）
    // 第7列（端口列后）设置拉伸，让右侧空白区域自动填充，控件更整齐
    mysqlLayout->setColumnStretch(7, 1);

    // 第2行：连接状态（跨8列显示，实现整行对齐，这里演示QGridLayout控件跨列的正确用法）
    mysqlLayout->addWidget(new QLabel("状态：", gbMysqlConn), 2, 0);
    // 参数说明：addWidget(控件, 行, 列, 跨行数, 跨列数)
    mysqlLayout->addWidget(m_uiCreator->getLabMysqlStatus(), 2, 1, 1, 7);

    return gbMysqlConn;
}

QGroupBox* PLCUiLayoutManager::setupEmployeeInputGroup()
{
    QGroupBox* gbEmpInput = new QGroupBox("员工信息", m_empWidget);
    QGridLayout* empInputLayout = new QGridLayout(gbEmpInput);
    empInputLayout->setSpacing(5);
    empInputLayout->setContentsMargins(5, 5, 5, 5);

    int row = 0;
    empInputLayout->addWidget(new QLabel("ID：", gbEmpInput), row, 0);
    empInputLayout->addWidget(m_uiCreator->getLeEmpId(), row, 1);
    empInputLayout->addWidget(new QLabel("姓名：", gbEmpInput), row, 2);
    empInputLayout->addWidget(m_uiCreator->getLeEmpName(), row, 3);
    empInputLayout->addWidget(new QLabel("年龄：", gbEmpInput), row, 4);
    empInputLayout->addWidget(m_uiCreator->getLeEmpAge(), row, 5);
    empInputLayout->addWidget(new QLabel("性别：", gbEmpInput), row, 6);
    empInputLayout->addWidget(m_uiCreator->getCbxEmpGender(), row, 7);
    row++;

    empInputLayout->addWidget(new QLabel("部门：", gbEmpInput), row, 0);
    empInputLayout->addWidget(m_uiCreator->getLeEmpDep(), row, 1);
    empInputLayout->addWidget(new QLabel("职位：", gbEmpInput), row, 2);
    empInputLayout->addWidget(m_uiCreator->getLeEmpJob(), row, 3);
    empInputLayout->addWidget(new QLabel("工龄：", gbEmpInput), row, 4);
    empInputLayout->addWidget(m_uiCreator->getLeEmpYears(), row, 5);
    empInputLayout->addWidget(new QLabel("电话：", gbEmpInput), row, 6);
    empInputLayout->addWidget(m_uiCreator->getLeEmpPhone(), row, 7);
    row++;

    empInputLayout->addWidget(new QLabel("邮箱：", gbEmpInput), row, 0);
    empInputLayout->addWidget(m_uiCreator->getLeEmpEmail(), row, 1);
    empInputLayout->addWidget(new QLabel("入职：", gbEmpInput), row, 2);
    empInputLayout->addWidget(m_uiCreator->getDeEmpHire(), row, 3);
    empInputLayout->addWidget(new QLabel("备注：", gbEmpInput), row, 4);
    empInputLayout->addWidget(m_uiCreator->getTeEmpRemark(), row, 5, 1, 3);

    return gbEmpInput;
}

QGroupBox* PLCUiLayoutManager::setupEmployeeOperateGroup()
{
    QGroupBox* gbEmpOperate = new QGroupBox("操作控制", m_empWidget);
    QHBoxLayout* empOperateLayout = new QHBoxLayout(gbEmpOperate);
    empOperateLayout->setSpacing(5);
    empOperateLayout->setContentsMargins(5, 5, 5, 5);

    empOperateLayout->addWidget(m_uiCreator->getBtnEmpAdd());
    empOperateLayout->addWidget(m_uiCreator->getBtnEmpDelete());
    empOperateLayout->addWidget(m_uiCreator->getBtnEmpUpdate());
    empOperateLayout->addWidget(m_uiCreator->getBtnEmpQuery());
    empOperateLayout->addWidget(m_uiCreator->getBtnEmpRefresh());
    empOperateLayout->addStretch(1);

    return gbEmpOperate;
}
QGroupBox* PLCUiLayoutManager::setupEmployeeTableGroup()
{
    QGroupBox* gbEmpTable = new QGroupBox("员工列表", m_empWidget);
    QVBoxLayout* empTableLayout = new QVBoxLayout(gbEmpTable);
    empTableLayout->setContentsMargins(5, 5, 5, 5);

    QTableWidget* empTable = m_uiCreator->getTwEmployee();
    empTable->setMinimumHeight(150);
    empTable->setAlternatingRowColors(true);
    empTable->setSelectionBehavior(QTableWidget::SelectRows);
    empTable->setEditTriggers(QTableWidget::NoEditTriggers);

    QStringList headers = {"ID", "姓名", "年龄", "性别", "部门", "职位", "工龄", "电话", "邮箱", "入职日期"};
    empTable->setColumnCount(headers.size());
    empTable->setHorizontalHeaderLabels(headers);

    // 强制设置入职日期列宽（关键修复）
    for (int i = 0; i < headers.size(); ++i) {
        if (i == 9) { // 入职日期列（索引9）
            empTable->horizontalHeader()->setSectionResizeMode(i, QHeaderView::Fixed);
            empTable->setColumnWidth(i, 120); // 固定120像素，确保显示
        } else {
            empTable->horizontalHeader()->setSectionResizeMode(i, QHeaderView::ResizeToContents);
        }
    }

    empTableLayout->addWidget(empTable);
    return gbEmpTable;
}
