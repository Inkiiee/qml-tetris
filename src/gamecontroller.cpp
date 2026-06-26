#include "gamecontroller.h"

#include <QDebug>

GameController::GameController(QObject* parent): QObject(parent) {
    map = new Map(10, 20, this);
    cur_block = new Block(map->get_x_size()/2, 1, this);
    next_block = new Block(map->get_x_size()/2, 1, this);

    connect(map, &Map::initialized, this, [this](int x_size, int y_size){
        QVector<int> map_data;

        for(int y=0; y<y_size; y++){
            for(int x=0; x<x_size; x++){
                ELEMENT_TYPE t = map->get_map_element(x, y);
                if(t == ELEMENT_TYPE::WALL)
                    map_data.push_back(1);
                else
                    map_data.push_back(0);
            }
        }

        emit mapInit(x_size, y_size, map_data);
    });
    connect(map, &Map::clear_line, this, [this](int y){
        emit clearLine(y);
    });
    connect(map, &Map::fixed_block, this, [this](const std::vector<int>& xs, const std::vector<int>& ys){
        QVector<int> xpos, ypos;
        for(int i=0; i<xs.size(); i++){
            xpos.push_back(xs[i]);
            ypos.push_back(ys[i]);
        }
        emit fixedBlock(xpos, ypos, cur_block->get_color());
    });
    connect(map, &Map::game_over, this, [this](){
        emit gameOver();
    });

    emit_cur_block();
    emit_next_block();
}
GameController::~GameController(){
    map->deleteLater();
    cur_block->deleteLater();
    next_block->deleteLater();
}
void GameController::move_down(){
    cur_block->move_down();
    if(!map->is_empty(cur_block->get_blocks_x(), cur_block->get_blocks_y())){
        cur_block->move_up();
        map->fix_block(cur_block->get_blocks_x(), cur_block->get_blocks_y());

        cur_block->deleteLater();
        cur_block = next_block;
        next_block = new Block(map->get_x_size()/2, 1, this);

        emit_next_block();
    }

    emit_cur_block();
}
void GameController::move_left(){
    cur_block->move_left();
    if(!map->is_empty(cur_block->get_blocks_x(), cur_block->get_blocks_y())){
        cur_block->move_right();
        return;
    }

    emit_cur_block();
}
void GameController::move_right(){
    cur_block->move_right();
    if(!map->is_empty(cur_block->get_blocks_x(), cur_block->get_blocks_y())){
        cur_block->move_left();
        return;
    }

    emit_cur_block();
}
void GameController::rotation(){
    cur_block->rotation(map);

    emit_cur_block();
}

void GameController::direct_fall(){
    emit directFall();

    while(map->is_empty(cur_block->get_blocks_x(), cur_block->get_blocks_y()))
        cur_block->move_down();
    cur_block->move_up();

    map->fix_block(cur_block->get_blocks_x(), cur_block->get_blocks_y());
    cur_block->deleteLater();
    cur_block = next_block;
    next_block = new Block(map->get_x_size()/2, 1, this);

    emit_next_block();
}

void GameController::emit_cur_block(){
    const std::vector<int>& xs = cur_block->get_blocks_x();
    const std::vector<int>& ys = cur_block->get_blocks_y();

    QVector<int> xpos, ypos;
    for(int i=0; i<xs.size(); i++){
        xpos.push_back(xs[i]);
        ypos.push_back(ys[i]);
    }
    emit activeBlock(xpos, ypos, cur_block->get_color());
    predict_block();
}

void GameController::emit_next_block(){
    const std::vector<int>& xs = next_block->get_blocks_x();
    const std::vector<int>& ys = next_block->get_blocks_y();

    QVector<int> xpos, ypos;
    for(int i=0; i<xs.size(); i++){
        xpos.push_back(xs[i] - next_block->get_x());
        ypos.push_back(ys[i] - next_block->get_y());
    }
    emit nextBlock(xpos, ypos, next_block->get_color());
}

void GameController::predict_block(){
    int ori_x = cur_block->get_x();
    int ori_y = cur_block->get_y();

    while(map->is_empty(cur_block->get_blocks_x(), cur_block->get_blocks_y()))
        cur_block->move_down();
    cur_block->move_up();

    QVector<int> xpos, ypos;
    const std::vector<int>& block_xs = cur_block->get_blocks_x();
    const std::vector<int>& block_ys = cur_block->get_blocks_y();
    for(int i=0; i<block_xs.size(); i++){
        xpos.push_back(block_xs[i]);
        ypos.push_back(block_ys[i]);
    }
    cur_block->set_x(ori_x);
    cur_block->set_y(ori_y);

    emit predictedBlock(xpos, ypos, cur_block->get_color());
}

void GameController::start_game(int x_size, int y_size){
    map->init(x_size + 2, y_size + 1);
    cur_block->deleteLater();
    next_block->deleteLater();

    cur_block = new Block(map->get_x_size()/2, 1, this);
    next_block = new Block(map->get_x_size()/2, 1, this);

    emit_cur_block();
    emit_next_block();
}
void GameController::user_input(int key){
    if(key == 0) //Right
        move_right();
    else if(key == 1) //Left
        move_left();
    else if(key == 2) //Down
        move_down();
    else if(key == 3) //Rotation
        rotation();
    else if(key == 4) //Direct fall
        direct_fall();
}
void GameController::drop_block(){
    move_down();
}
