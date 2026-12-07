#include "Course.h"
#include <iostream>

Course::Course(int index, const string& name, const vector<int>& periodPreference) {
    this->index = index;
    this->name = name;
    this->periodPreference = periodPreference;
}

void Course::print() {
    cout << "Course " << index << ": " << name << ", periods [";
    for (int i = 0; i < SLOTS_PER_DAY; i++) {
        cout << periodPreference[i] << (i + 1 < SLOTS_PER_DAY ? "," : "");
    }
    cout << "]\n";
}
