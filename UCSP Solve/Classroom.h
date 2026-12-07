#pragma once
#include <string>
#include "Constants.h"
using namespace std;

RoomType parseRoomType(const string& text);   // "mc" -> MC

// One room. All instances share the 384 rooms in classrooms.csv.
class Classroom {
public:
    Classroom(int index, const string& name, RoomType type);

    int getIndex() { 
        return index; 
    }
    const string& getName() { 
        return name; 
    }
    RoomType getType() { 
        return type; 
    }

    void print();

private:
    int index;          // 0-based position in the room list
    string name;   // e.g. "mc_01"
    RoomType type;
};
