#pragma once
#include <string>
#include <vector>
#include "Constants.h"
using namespace std;
// One teacher (sheet M_T).
//   like1 = "0,0,1,-1,-1" : preference for each weekday Mon..Fri (1 likes, 0 neutral, -1 dislikes)
//   like3 = 1 / 0 / -1    : prefers paired (continuous) slots / neutral / prefers single slots
class Teacher {
public:
    Teacher(int index, int file, const string& name,
        vector<int>& dayPreference, int continuity);

    int getIndex() {
        return index;
    }
    int getFile() {
        return file;
    }
    const std::string& getName() { 
        return name; 
    }
    const std::vector<int>& getTasks() { 
        return tasks; 
    }

    int getDayPreference(int day) { 
        return dayPreference[day]; 
    }
    int getSlotPreference(int slot) { 
        return dayPreference[dayOf(slot)]; 
    }
    int getContinuity() { 
        return continuity; 
    }

    void addTask(int taskIndex) { 
        tasks.push_back(taskIndex); 
    }
    void print() ;

private:
    int index;
    int file;                        // which data file it came from (0 = first file of the instance)
    std::string name;                // e.g. "12" (small) or "D2_MT_01" (large)
    std::vector<int> dayPreference;  // like1, 5 values
    int continuity;                  // like3
    std::vector<int> tasks;          // tasks this teacher teaches
};
