#include "Classroom.h"
#include <iostream>
#include <stdexcept>

RoomType parseRoomType(const string& text) {
    if (text == "lc") return LC;
    if (text == "mc") return MC;
    if (text == "bc") return BC;
    if (text == "ml") return ML;
    if (text == "ll") return LL;
    if (text == "pg") return PG;
    throw std::runtime_error("Unknown room type: " + text);
}

Classroom::Classroom(int index, const string& name, RoomType type) {
    this->index = index;
    this->name = name;
    this->type = type;
}

void Classroom::print() {
    cout << "Room " << index << ": " << name << " (" << room_type_names[type] << ")\n";
}
