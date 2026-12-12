#ifndef DINO_H
#define DINO_H

#include <QObject>
#include <QWidget>
#include <QGraphicsPixmapItem>
#include <QPixmap>
#include <QPropertyAnimation>
#include <QScrollArea>
#include <QRandomGenerator>
#include <QKeyEvent>
#include <QTimer>
#include <QList>

namespace Ui {
class dino;
}

class Widget;
class Dino;

//game page
class dino : public QWidget
{
    Q_OBJECT

public:
    Widget* widgetPtr;
    Dino* player;
    explicit dino(QWidget *parent = nullptr);
    ~dino();
    void showEvent(QShowEvent* event) override;
    void hideEvent(QHideEvent* event) override;
    void GAME_OVER();
    void get_scores_and_display(int score);
    void set_widget_LCD(int score);
    void set_state_label(QString state);

private slots:
    void on_restartButton_clicked();

signals:
    void RESTART();

private:
    Ui::dino *ui;
    qreal width = 781;
    qreal height = 461;
    QTimer* uiTimer;
    qreal fps = 1000 / 60;
    bool GAMEOVER = false;
    int scores;
};

//player
class Dino : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT

public:
    Dino();
    void generate_scene(QGraphicsScene* scene);
    void jump();
    void generate_tree();
    void generate_bird();
    void keyPressEvent(QKeyEvent* event) override;
    void frame_update_dino();
    void frame_update_tree();
    void frame_update_bird();
    void frame_update_spawn();
    void frame_update_score();
    void pause();
    void restart();

signals:
    void update_scores(int score);
    void modify_highest(int score);
    void update_state(QString state);

private:
    qreal y_velocity = 0.0; //pixels / frame
    qreal gravity = 1.0; //pixels / frame ^ 2

    QList<QGraphicsPixmapItem*> trees;
    QList<QGraphicsPixmapItem*> birds;
    qreal v_tree = 7.0;
    qreal v_bird = 8.0;
    qreal a_tree = 0.0015;
    qreal a_bird = 0.0015; //32 seconds to maximum difficulty
    qreal v_tree_max = 10.0;
    qreal v_bird_max = 11.0;
    qreal spawn_interval; //60 frames to 100 frames

    qreal distance = 0.0;
    int scores = 0;

    qreal width = 781;
    qreal height = 461;
    qreal dino_width;
    qreal dino_height;
    qreal ground;
    enum class State {JUMPING, RUNNING, GAMEOVER};
    State state = State::RUNNING;
    QTimer* gameTimer;
    qreal fps = 1000 / 60; //60 FPS
};

#endif // DINO_H
