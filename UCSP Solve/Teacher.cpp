#include "Teacher.h"
#include <iostream>


Teacher::Teacher(int index, int file, const string& name,
    vector<int>& dayPreference, int continuity)
{
    this->index = index;
    this->file = file;
    this->name = name;
    this->dayPreference = dayPreference;
    this->continuity = continuity;
}

void Teacher::print() {
    cout << "Teacher " << index << ": " << name << ", days [";
    for (int d = 0; d < DAYS_PER_WEEK; d++) {
        cout << dayPreference[d] << (d + 1 < DAYS_PER_WEEK ? "," : "");
    }
    cout << "], continuity " << continuity << ", " << tasks.size() << " tasks\n";
}
