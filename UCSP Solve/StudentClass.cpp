#include "StudentClass.h"
#include <iostream>

StudentClass::StudentClass(int index, int file, const string& name) {
    this->index = index;
    this->file = file;
    this->name = name;
}

void StudentClass::print() {
    cout << "Class " << index << ": " << name << ", " << tasks.size() << " tasks\n";
}
