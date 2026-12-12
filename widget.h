#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class dino;

class Widget : public QWidget
{
    Q_OBJECT

public:
    dino* dinoPtr;
    explicit Widget(QWidget *parent = nullptr);
    ~Widget() override;
    int get_LCD_value();
    void change_LCD_value(int score);

private slots:
    void on_exitButton_clicked();

private:
    Ui::Widget *ui;
};
#endif // WIDGET_H
