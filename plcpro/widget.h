#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include "PLCUiControlCreator.h"
#include "PLCUiLayoutManager.h"
#include "PLCBusinessLogic.h"

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget() override = default;

private:
    PLCUiControlCreator* m_uiCreator;
    PLCUiLayoutManager* m_layoutManager;
    PLCBusinessLogic* m_businessLogic;

    void setupGlobalStyle();
};

#endif // WIDGET_H
