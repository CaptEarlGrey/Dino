#include "widget.h"
#include "ui_widget.h"

#include "dino.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    this->setWindowTitle("Welcome to Dino");
    connect(ui->playButton, &QPushButton::clicked, this, [this]{this->hide(); dinoPtr->show();});
}

Widget::~Widget()
{
    delete ui;
}

void Widget::on_exitButton_clicked()
{
    this->close();
}

int Widget::get_LCD_value()
{
    return ui->scoreLCD->value();
}

void Widget::change_LCD_value(int score)
{
    ui->scoreLCD->display(score);
}

