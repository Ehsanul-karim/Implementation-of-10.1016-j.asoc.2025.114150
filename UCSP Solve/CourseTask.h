#pragma once
#include <string>
#include <vector>
#include "Classroom.h"
using namespace std;
// One teaching task (sheet CT_test) - the thing that gets scheduled.
//   time = number of weeks. It uses one weekly slot per week, so a task longer than
//   16 weeks is split into blocks: 20 -> {16, 4}, 36 -> {16, 16, 4}.
//   Each block later takes one (room, slot) cell in the timetable.
class CourseTask {
public:
    CourseTask(int index, int file, int id, const vector<int>& classes,
               int course, int teacher, int weeks, const string& type,
               const RoomSet& allowedRooms, int startWeek);

    int getIndex() {
        return index;
    }
    int getFile() {
        return file;
    }
    int getId() { 
        return id; 
    }
    const vector<int>& getClasses() { 
        return classes; 
    }
    int getNumClasses() { 
        return (int)classes.size(); 
    }
    int getCourse() { 
        return course; 
    }
    int getTeacher() { 
        return teacher; 
    }
    int getWeeks() { 
        return weeks; 
    }
    const string& getType() { 
        return type; 
    }
    const RoomSet& getAllowedRooms() { 
        return allowedRooms; 
    }
    int getStartWeek() { 
        return startWeek;
    }

    bool allowsRoom(RoomType roomType) { 
        return allowedRooms[roomType];
    }
    vector<int> getBlockWeeks();   // weeks of each block, e.g. 20 -> {16, 4}

    void print();

private:
    int index;                  // 0-based position in the instance
    int file;                   // which data file it came from (0 = first file of the instance)
    int id;                     // id column in CT_test
    std::vector<int> classes;   // class indices
    int course;                 // course index
    int teacher;                // teacher index
    int weeks;                  // time column
    std::string type;           // "p" or "m"
    RoomSet allowedRooms;       // cr_type column
    int startWeek;
};
