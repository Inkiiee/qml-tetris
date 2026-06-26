#include "map.h"

#include <QDebug>

Map::Map(int x_size, int y_size, QObject* parent): QObject(parent) {
    init(x_size, y_size);
}
Map::~Map(){
    clear_map_element();
}

void Map::clear_map_element(){
    for(Element* e: map){
        if(e) e->deleteLater();
    }
    map.clear();
}
void Map::check_clear_line(int y){
    for(int i=0; i<map_x_size; i++){
        ELEMENT_TYPE t = get_map_element(i, y);
        if(t == ELEMENT_TYPE::EMPTY || t == ELEMENT_TYPE::NONE)
            return;
    }

    remove_line(y);
    emit clear_line(y);
}
void Map::check_clear(const std::vector<int>& ys){
    for(int i=0; i<ys.size(); i++)
        check_clear_line(ys[i]);
}
void Map::remove_line(int y){
    for(int i = y; i >= 1; i--){
        for(int x=0; x < map_x_size; x++){
            ELEMENT_TYPE cur_t = get_map_element(x, i);
            if(cur_t != ELEMENT_TYPE::WALL){
                ELEMENT_TYPE t = get_map_element(x, i-1);
                set_map_element(x, i, t);
            }
        }
    }
}

void Map::init(int x_size, int y_size){
    clear_map_element();

    map_x_size = x_size;
    map_y_size = y_size;
    for(int y = 0; y < map_y_size; y++){
        for(int x = 0; x < map_x_size; x++){
            ELEMENT_TYPE type = ELEMENT_TYPE::EMPTY;
            if(x == 0 || x == (map_x_size -1) || y == (map_y_size -1)) type = ELEMENT_TYPE::WALL;

            map.push_back(new Element(x, y, type));
        }
    }
    emit initialized(x_size, y_size);
}
void Map::set_map_element(int x, int y, ELEMENT_TYPE type){
    if(map_x_size <= x || x < 0) return;
    else if(map_y_size <= y || y < 0) return;

    Element * target = map[y * map_x_size + x];
    if(target) target->set_type(type);
}
ELEMENT_TYPE Map::get_map_element(int x, int y) const {
    if(map_x_size <= x || x < 0) return ELEMENT_TYPE::NONE;
    else if(map_y_size <= y || y < 0) return ELEMENT_TYPE::NONE;

    Element * target = map[y * map_x_size + x];
    if(target) return target->get_type();

    return ELEMENT_TYPE::NONE;
}
int Map::get_x_size() const { return map_x_size; }
int Map::get_y_size() const { return map_y_size; }

void Map::fix_block(const std::vector<int>& xs, const std::vector<int>& ys){
    bool is_game_over = false;
    for(int i=0; i<xs.size(); i++){
        if(ys[i] == 0)
            is_game_over = true;

        set_map_element(xs[i], ys[i], ELEMENT_TYPE::FIXED_BLOCK);
    }
    emit fixed_block(xs, ys);

    if(is_game_over)
        emit game_over();

    std::vector<int> ypos(ys.begin(), ys.end());
    std::sort(ypos.begin(), ypos.end());
    check_clear(ypos);
}
bool Map::is_empty(const std::vector<int>& xs, const std::vector<int>& ys){
    for(int i=0; i<xs.size(); i++){
        int x = xs[i], y = ys[i];

        if(get_map_element(x, y) != ELEMENT_TYPE::EMPTY) return false;
    }
    return true;
}
