#ifndef MAP_H
#define MAP_H

#include <QObject>
#include <vector>

#include "element.h"

class Map: public QObject{
Q_OBJECT
private:
    int map_x_size;
    int map_y_size;
    std::vector<Element*> map;

    void clear_map_element();
    void check_clear_line(int y);
    void check_clear(const std::vector<int>& ys);
    void remove_line(int y);
public:
    Map(int x_size, int y_size, QObject* parent=nullptr);
    ~Map();

    void init(int x_size, int y_size);
    void set_map_element(int x, int y, ELEMENT_TYPE type);
    ELEMENT_TYPE get_map_element(int x, int y) const;
    int get_x_size() const;
    int get_y_size() const;
    void fix_block(const std::vector<int>& xs, const std::vector<int>& ys);
    bool is_empty(const std::vector<int>& xs, const std::vector<int>& ys);

signals:
    void initialized(int x_size, int y_size);
    void fixed_block(const std::vector<int>& xs, const std::vector<int>& ys);
    void clear_line(int ypos);
    void game_over();
};

#endif // MAP_H
