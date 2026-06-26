#include "element.h"

Element::Element(int bx, int by, ELEMENT_TYPE btype, QObject* parent):
    x{bx}, y{by}, type{btype},QObject{parent} {}

void Element::set_x(int x){this->x = x;}
void Element::set_y(int y){this->y = y;}
int Element::get_x() const {return x;}
int Element::get_y() const {return y;}

void Element::move_left(){x--;}
void Element::move_right(){x++;}
void Element::move_up(){y--;}
void Element::move_down(){y++;}

void Element::set_type(ELEMENT_TYPE t){type = t;}
ELEMENT_TYPE Element::get_type() const {return type;}
