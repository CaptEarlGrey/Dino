#include "dino.h"
#include "ui_dino.h"
#include "widget.h"

dino::dino(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::dino)
{
    ui->setupUi(this);
    this->setWindowTitle("Dino Game");
    connect(ui->backButton, &QPushButton::clicked, this, [this]{this->hide(); widgetPtr->show();});

    ui->graphicsView->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    ui->graphicsView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->graphicsView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->restartButton->setFocusPolicy(Qt::NoFocus);
    ui->backButton->setFocusPolicy(Qt::NoFocus);

    QGraphicsScene* scene = new QGraphicsScene;
    scene->setSceneRect(0, 0, width, height);
    player = new Dino;
    player->generate_scene(scene);
    ui->graphicsView->setScene(scene);

    connect(this, &dino::RESTART, this, [&](){player->restart();});
    connect(player, &Dino::update_scores, this, &dino::get_scores_and_display);
    connect(player, &Dino::modify_highest, this, &dino::set_widget_LCD);
    connect(player, &Dino::update_state, this, &dino::set_state_label);

}

dino::~dino()
{
    delete ui;
}

void dino::get_scores_and_display(int score)
{
    ui->scoreLCD->display(score);
}

void dino::set_widget_LCD(int score)
{
    int history = widgetPtr->get_LCD_value();
    if(score > history)
        widgetPtr->change_LCD_value(score);
}

void dino::set_state_label(QString state)
{
    ui->stateLabel->setText(state);
}

void dino::GAME_OVER()
{
    ui->stateLabel->setText("Game Over");
}

void Dino::generate_scene(QGraphicsScene* scene)
{
    this->setPos(100, 250);
    scene->addItem(this);
    //actually have focus on Dino when scene is generated
    this->setFocus();
    scene->addLine(0, 250 + dino_height, width, 250 + dino_height);

    QPixmap sunImage("assets/sun.png");
    QGraphicsPixmapItem* sun = new QGraphicsPixmapItem(sunImage);
    sun->setScale(0.1);
    sun->setPos(30, 20);
    scene->addItem(sun);

    spawn_interval = 60 + QRandomGenerator::global()->generateDouble() * 40;

    gameTimer = new QTimer(scene);
    gameTimer->setInterval(fps);
    //QGraphicsPixmapItem is not inheritated from QObject so connect must specify it comes from QObject
    //the receiver (third parameter) in connect must be inherited from QObject
    QObject::connect(gameTimer, &QTimer::timeout, scene, [this](){this->frame_update_dino();});
    QObject::connect(gameTimer, &QTimer::timeout, scene, [this](){this->frame_update_tree();});
    QObject::connect(gameTimer, &QTimer::timeout, scene, [this](){this->frame_update_bird();});
    QObject::connect(gameTimer, &QTimer::timeout, scene, [this](){this->frame_update_spawn();});
    QObject::connect(gameTimer, &QTimer::timeout, scene, [this](){this->frame_update_score();});
}

Dino::Dino()
{
    QPixmap dinoImage("assets/dino.png");
    setPixmap(dinoImage);
    setScale(0.2);
    dino_width = dinoImage.width() * 0.2;
    dino_height = dinoImage.height() * 0.2;
    ground = 250 + dino_height;
    //scene only calls QGraphicsScene::keyPressEvent on scene's focused items
    //so we need to tell it Dino is focusable (next, see generate_scene)
    setFlag(QGraphicsItem::ItemIsFocusable);
}

void dino::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    player->restart();
}

void dino::hideEvent(QHideEvent* event)
{
    QWidget::hideEvent(event);
    player->pause();
}

void Dino::jump()
{
    if(state != State::RUNNING)
        return;
    y_velocity = -18.0;
    state = State::JUMPING;
}

void Dino::frame_update_dino()
{
    if(state == State::GAMEOVER) {
        gameTimer->stop();
        emit update_state("GAME OVER");
        return;
    }
    if(state == State::RUNNING) {
        emit update_state("RUNNING");
        return;
    }
    emit update_state("JUMPING");
    qreal dy = y_velocity + gravity / 2;
    if(y() + dy >= ground - dino_height){
        y_velocity = 0.0;
        setPos(x(), ground - dino_height);
        state = State::RUNNING;
        return;
    }
    y_velocity += gravity;
    setPos(x(),y() + dy);
}

void Dino::frame_update_tree()
{
    if(state == State::GAMEOVER)
        return;
    if(v_tree < v_tree_max)
        v_tree += a_tree;
    for(int i = trees.size() - 1; i >= 0; i--) {
        QGraphicsPixmapItem* tree = trees[i];
        tree->setPos(tree->x() - v_tree, tree->y());
        if(tree->x() < -tree->boundingRect().width() * tree->scale()) {
            scene()->removeItem(tree);
            trees.removeAt(i);
            delete tree;
            continue;
        }
        if(tree->collidesWithItem(this)) {
            state = State::GAMEOVER;
            return;
        }
    }
}

void Dino::frame_update_bird()
{
    if(state == State::GAMEOVER)
        return;
    if(v_bird < v_bird_max)
        v_bird += a_bird;
    for(int i = birds.size() - 1; i >= 0; i--) {
        QGraphicsPixmapItem* bird = birds[i];
        bird->setPos(bird->x() - v_bird, bird->y());
        if(bird->x() < -bird->boundingRect().width() * bird->scale()) {
            scene()->removeItem(bird);
            birds.removeAt(i);
            delete bird;
            continue;
        }
        if(bird->collidesWithItem(this)) {
            state = State::GAMEOVER;
            return;
        }
    }
}

void Dino::frame_update_spawn()
{
    if(state == State::GAMEOVER)
        return;
    if(--spawn_interval > 0)
        return;
    if(QRandomGenerator::global()->generateDouble() < 0.5)
        generate_tree();
    else
        generate_bird();
    spawn_interval = 60 + QRandomGenerator::global()->generateDouble() * 40;
}

void Dino::frame_update_score()
{
    if(state == State::GAMEOVER) {
        emit modify_highest(scores);
        return;
    }
    distance += (v_tree + v_bird) / 2;
    int s = (int)(distance / 20.0);
    if(scores != s){
        scores = s;
        emit update_scores(scores);
    }
}

void Dino::generate_tree()
{
    QGraphicsScene* s = scene();
    QPixmap treeImage("assets/obstacle_tree.png");
    QGraphicsPixmapItem* tree = new QGraphicsPixmapItem(treeImage);
    qreal scalar = (50.0 + QRandomGenerator::global()->generateDouble() * 15.0) / treeImage.height();
    tree->setScale(scalar);
    tree->setPos(width, ground - treeImage.height() * scalar - 0.5);
    s->addItem(tree);
    trees.append(tree);
}

void Dino::generate_bird()
{
    QGraphicsScene* s = scene();
    QPixmap birdImage("assets/obstacle_bird.png");
    QGraphicsPixmapItem* bird = new QGraphicsPixmapItem(birdImage);
    qreal altitude = 70.0 + QRandomGenerator::global()->generateDouble() * 5.0;
    qreal scalar = 20.0 / birdImage.height();
    bird->setScale(scalar);
    bird->setPos(width, ground - altitude - birdImage.height() * scalar);
    s->addItem(bird);
    birds.append(bird);
}

void Dino::keyPressEvent(QKeyEvent* event)
{
    if(event->key() == Qt::Key_Space && state == State::RUNNING)
        this->jump();
    else
        QGraphicsPixmapItem::keyPressEvent(event);
}

void Dino::pause()
{
    gameTimer->stop();
}

void Dino::restart()
{
    for(int i = trees.size() - 1; i >= 0; i--) {
        QGraphicsPixmapItem* tree = trees[i];
        scene()->removeItem(tree);
        trees.removeAt(i);
        delete tree;
    }
    for(int i = birds.size() - 1; i >= 0; i--){
        QGraphicsPixmapItem* bird = birds[i];
        birds.removeAt(i);
        delete bird;
    }
    state = State::RUNNING;
    y_velocity = 0.0;
    distance = 0.0;
    scores = 0;
    this->setPos(100, 250);
    v_tree = 7.0;
    v_bird = 8.0;
    spawn_interval = 60 + QRandomGenerator::global()->generateDouble() * 40;
    gameTimer->start(fps);
}

void dino::on_restartButton_clicked()
{
    emit RESTART();
    ui->graphicsView->setFocus();
}

