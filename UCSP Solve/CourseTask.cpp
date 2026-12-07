#include "CourseTask.h"
#include "Constants.h"
#include <iostream>

CourseTask::CourseTask(int index, int file, int id, const vector<int>& classes,
                       int course, int teacher, int weeks, const string& type,
                       const RoomSet& allowedRooms, int startWeek) {
    this->index = index;
    this->file = file;
    this->id = id;
    this->classes = classes;
    this->course = course;
    this->teacher = teacher;
    this->weeks = weeks;
    this->type = type;
    this->allowedRooms = allowedRooms;
    this->startWeek = startWeek;
}

vector<int> CourseTask::getBlockWeeks() {
    vector<int> blocks;
    int remaining = weeks;
    while (remaining > 0) {
        int w = remaining < TOTAL_WEEKS ? remaining : TOTAL_WEEKS;
        blocks.push_back(w);
        remaining -= w;
    }
    return blocks;
}

void CourseTask::print() {
    cout << "Task " << index << " (file " << file << ", id " << id << "): " << classes.size() << " classes, course "
         << course << ", teacher " << teacher << ", " << weeks << " weeks, " << getBlockWeeks().size()
         << " blocks, rooms ";
    for (int t = 0; t < ROOM_TYPE_COUNT; t++) {
        if (allowedRooms[t] == 1) {
            cout << room_type_names[t] << " ";
        }
    }
    cout << "\n";
}
