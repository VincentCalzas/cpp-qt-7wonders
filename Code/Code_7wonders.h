#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_Code_7wonders.h"

class Code_7wonders : public QMainWindow
{
    Q_OBJECT

public:
    Code_7wonders(QWidget *parent = nullptr);
    ~Code_7wonders();

private:
    Ui::Code_7wondersClass ui;
};
