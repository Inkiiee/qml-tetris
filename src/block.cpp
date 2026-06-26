#include "block.h"

#include <QRandomGenerator>

std::vector<std::pair<int, int>> init_blocks = {{-1, 0}, {0, 0}, {1, 0}, {2, 0}, //I형 블록
                                                {-1, 0}, {0, 0}, {-1, 1}, {0, 1},//O형 블록
                                                {-1, 0}, {-1, 1}, {0, 1}, {1, 1},//L형 블록
                                                {-1, 1}, {0, 1}, {1, 0}, {1, 1}, //J형 블록
                                                {-1, 1}, {0, 0}, {0, 1}, {1, 0}, //S형 블록
                                                {-1, 1}, {0, 0}, {0, 1}, {1, 1}, //T형 블록
                                                {-1, 0}, {0, 0}, {0, 1}, {1, 1} //Z형 블록
};
QString init_colors[] = {"sky blue", "yellow", "orange", "blue", "green", "purple", "red"};

Block::Block(int x, int y, QObject* parent): Element{x, y, ELEMENT_TYPE::ACTIVE_BLOCK, parent} {
    int r = QRandomGenerator::global()->bounded(7);
    for(int i=0; i<4; i++){
        const std::pair<int, int>&block = init_blocks[r * 4 + i];
        blocks.push_back(new Element(block.first, block.second));
    }
    color = init_colors[r];

    r = QRandomGenerator::global()->bounded(4);
    for(int i=0; i<r; i++)
        rotation_();
}

Block::~Block(){
    for(Element* e: blocks){
        if(e) e->deleteLater();
    }
    blocks.clear();
}

void Block::rotation_(){
    for(Element* e: blocks){
        int tx = e->get_x();
        int ty = e->get_y();
        e->set_x(-ty);
        e->set_y(tx);
    }
}

void Block::rotation(const Map* map){
    int x = get_x();
    int y = get_y();

    for(Element* e: blocks){
        int real_r_x = x - e->get_y();
        int real_r_y = y + e->get_x();

        if(map->get_map_element(real_r_x, real_r_y) != ELEMENT_TYPE::EMPTY) return;
    }

    rotation_();
    return;
}
int Block::get_block_num() const {
    return blocks.size();
}
std::vector<int> Block::get_blocks_x() const {
    std::vector<int> xpos;

    for(Element* e: blocks)
        if(e)
            xpos.push_back(e->get_x() + get_x());

    return xpos;
}
std::vector<int> Block::get_blocks_y() const {
    std::vector<int> ypos;

    for(Element* e: blocks)
        if(e)
            ypos.push_back(e->get_y() + get_y());

    return ypos;
}

void Block::set_color(const QString& c){
    color = c;
}
QString Block::get_color() const {
    return color;
}
