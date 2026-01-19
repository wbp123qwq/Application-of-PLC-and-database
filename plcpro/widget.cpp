#include "Widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    m_uiCreator = new PLCUiControlCreator(this, this);
    m_layoutManager = new PLCUiLayoutManager(m_uiCreator, this, this);
    m_businessLogic = new PLCBusinessLogic(m_uiCreator, this);
    // 1. 先设置固定宽度1200，高度不限制（先重置为默认大小）
    this->setFixedWidth(1200);

    // 2. 让窗口高度随内部内容自适应（自动计算所需高度，不再固定700）
    this->adjustSize();

    // 3. 保留原有的全局样式设置
    setupGlobalStyle();
}

void Widget::setupGlobalStyle()
{
    this->setStyleSheet(R"(
        * {
            font-family: "Microsoft YaHei", "SimHei", sans-serif;
            font-size: 12px;
        }
        QWidget {
            background-color: #f8f9fa;
        }
        QGroupBox {
            font-weight: bold;
            font-size: 13px;
            color: #2c3e50;
            border: 1px solid #e0e0e0;
            border-radius: 10px;
            margin-top: 15px;
            padding-top: 20px;
            padding-left: 15px;
            padding-right: 15px;
            padding-bottom: 15px;
            background-color: white;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 20px;
            top: 0px;
            padding: 0 10px 0 10px;
            background-color: #f8f9fa;
        }
        QPushButton {
            background-color: #3498db;
            color: white;
            border: none;
            border-radius: 6px;
            padding: 8px 16px;
            min-width: 90px;
            transition: background-color 0.2s ease;
        }
        QPushButton:hover {
            background-color: #2980b9;
        }
        QPushButton:pressed {
            background-color: #1f618d;
        }
        QPushButton:disabled {
            background-color: #bdc3c7;
            color: #7f8c8d;
        }
        QLineEdit {
            border: 1px solid #dddddd;
            border-radius: 6px;
            padding: 8px 10px;
            background-color: white;
            selection-background-color: #3498db;
            transition: border-color 0.2s ease;
        }
        QLineEdit:focus {
            border-color: #3498db;
            outline: none;
        }
        QLineEdit:read-only {
            background-color: #ecf0f1;
            color: #2c3e50;
        }
        QComboBox {
            border: 1px solid #dddddd;
            border-radius: 6px;
            padding: 8px 10px;
            background-color: white;
            min-width: 120px;
            transition: border-color 0.2s ease;
        }
        QComboBox:focus {
            border-color: #3498db;
            outline: none;
        }
        QComboBox::drop-down {
            border: none;
        }
        QComboBox::down-arrow {
            image: none;
            border-left: 5px solid transparent;
            border-right: 5px solid transparent;
            border-top: 5px solid #3498db;
        }
        QLabel {
            color: #2c3e50;
        }
        QTableWidget {
            border: 1px solid #dddddd;
            border-radius: 8px;
            gridline-color: #eeeeee;
            background-color: white;
        }
        QTableWidget::item:selected {
            background-color: #3498db;
            color: white;
        }
        QTableWidget::item:hover {
            background-color: #f0f8ff;
        }
        QHeaderView::section {
            background-color: #f5f5f5;
            border: none;
            padding: 8px;
            border-radius: 4px;
        }
        QDateEdit {
            border: 1px solid #dddddd;
            border-radius: 6px;
            padding: 8px 10px;
            background-color: white;
            transition: border-color 0.2s ease;
        }
        QDateEdit:focus {
            border-color: #3498db;
            outline: none;
        }
        QTextEdit {
            border: 1px solid #dddddd;
            border-radius: 6px;
            padding: 8px 10px;
            background-color: white;
            transition: border-color 0.2s ease;
        }
        QTextEdit:focus {
            border-color: #3498db;
            outline: none;
        }
    )");
}
