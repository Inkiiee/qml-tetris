#ifndef ELEMENT_H
#define ELEMENT_H

#include <QObject>

enum ELEMENT_TYPE{
    NONE,
    ACTIVE_BLOCK,
    FIXED_BLOCK,
    PREDICT_BLOCK,
    WALL,
    EMPTY
};

class Element: public QObject
{
    Q_OBJECT
private:
    int x, y;
    ELEMENT_TYPE type;
public:
    Element(int bx, int by, ELEMENT_TYPE btype=ELEMENT_TYPE::NONE, QObject* parent=nullptr);

    void set_x(int x);
    void set_y(int y);
    int get_x() const;
    int get_y() const;

    void move_left();
    void move_right();
    void move_up();
    void move_down();

    void set_type(ELEMENT_TYPE t);
    ELEMENT_TYPE get_type() const;
};

#endif // ELEMENT_H
