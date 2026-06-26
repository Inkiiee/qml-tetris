#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include <QObject>

#include "map.h"
#include "block.h"

class GameController: public QObject
{
    Q_OBJECT
private:
    Block* cur_block;
    Block* next_block;
    Map * map;

    void emit_cur_block();
    void emit_next_block();
    void move_down();
    void move_left();
    void move_right();
    void rotation();
    void direct_fall();
    void predict_block();
public:
    GameController(QObject* parent=nullptr);
    ~GameController();

    Q_INVOKABLE void start_game(int x_size, int y_size);
    Q_INVOKABLE void user_input(int key);
    Q_INVOKABLE void drop_block();

signals:
    void mapInit(int x_size, int y_size, const QVector<int>& map);
    void gameOver();
    void clearLine(int y);
    void fixedBlock(const QVector<int>& xs, const QVector<int>& ys, const QString& color);
    void activeBlock(const QVector<int>& xs, const QVector<int>& ys, const QString& color);
    void nextBlock(const QVector<int>& xs, const QVector<int>& ys, const QString& color);
    void predictedBlock(const QVector<int>& xs, const QVector<int>& ys, const QString& color);
    void directFall();
};

#endif // GAMECONTROLLER_H
