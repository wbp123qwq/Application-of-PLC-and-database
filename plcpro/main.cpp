#include <QApplication>
#include <QMainWindow>
#include <QWidget>
#include <QTabWidget>
#include <QVBoxLayout>
#include "PLCUiControlCreator.h"
#include "PLCUiLayoutManager.h"
#include "PLCBusinessLogic.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setApplicationName("PLC+员工管理系统");
    a.setApplicationVersion("1.0.0");

    QMainWindow w;
    w.setWindowTitle("PLC+员工管理系统");
    w.setMinimumSize(1200, 600);

    QWidget* centralWidget = new QWidget(&w);
    QVBoxLayout* centralLayout = new QVBoxLayout(centralWidget);

    QTabWidget* mainTabWidget = new QTabWidget(centralWidget);
    centralLayout->addWidget(mainTabWidget);
    w.setCentralWidget(centralWidget);

    QWidget* plcTabWidget = new QWidget(mainTabWidget);
    QWidget* empTabWidget = new QWidget(mainTabWidget);
    mainTabWidget->addTab(plcTabWidget, "PLC上位机");
    mainTabWidget->addTab(empTabWidget, "员工管理");

    PLCUiControlCreator* uiCreator = new PLCUiControlCreator(plcTabWidget, empTabWidget, &w);
    PLCUiLayoutManager* layoutManager = new PLCUiLayoutManager(uiCreator, plcTabWidget, empTabWidget, &w);
    PLCBusinessLogic* businessLogic = new PLCBusinessLogic(uiCreator, &w);

    QString globalStyle = R"(
        * {
            font-family: "Microsoft YaHei", sans-serif;
            font-size: 11px;
        }
        QMainWindow, QWidget {
            background-color: #f8f9fa;
        }
        QGroupBox {
            font-weight: bold;
            color: #2c3e50;
            border: 1px solid #e0e0e0;
            border-radius: 6px;
            margin-top: 8px;
            padding-top: 10px;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 8px;
            top: 0px;
            padding: 0 6px;
            background-color: #f8f9fa;
        }
        QPushButton {
            background-color: #3498db;
            color: white;
            border: none;
            border-radius: 4px;
            padding: 4px 8px;
        }
        QPushButton:hover {
            background-color: #2980b9;
        }
        QPushButton:disabled {
            background-color: #bdc3c7;
            color: #7f8c8d;
        }
        QLineEdit, QComboBox, QDateEdit, QTextEdit {
            border: 1px solid #dddddd;
            border-radius: 4px;
            padding: 4px 6px;
            background-color: white;
        }
        QLineEdit:focus, QComboBox:focus, QDateEdit:focus {
            border-color: #3498db;
            outline: none;
        }
        QTableWidget {
            border: 1px solid #dddddd;
            border-radius: 4px;
            gridline-color: #eeeeee;
        }
        QTableWidget::item:selected {
            background-color: #3498db;
            color: white;
        }
        QHeaderView::section {
            background-color: #f5f5f5;
            border: none;
            padding: 4px;
        }
    )";
    a.setStyleSheet(globalStyle);

    Q_UNUSED(layoutManager);
    Q_UNUSED(businessLogic);

    w.show();
    return a.exec();
}
