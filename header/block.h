#ifndef BLOCK_H
#define BLOCK_H

#include <QObject>
#include <vector>

#include "element.h"
#include "map.h"

class Block: public Element
{
    Q_OBJECT
private:
    std::vector<Element*> blocks;
    QString color;

    Block(Block&&) = delete;
    Block(const Block&) = delete;
    Block& operator=(const Block&) = delete;

    void rotation_();
public:
    Block(int x, int y, QObject* parent=nullptr);
    ~Block();

    void rotation(const Map* map);
    int get_block_num() const;
    std::vector<int> get_blocks_x() const;
    std::vector<int> get_blocks_y() const;
    void set_color(const QString& c);
    QString get_color() const;
};

#endif // BLOCK_H
