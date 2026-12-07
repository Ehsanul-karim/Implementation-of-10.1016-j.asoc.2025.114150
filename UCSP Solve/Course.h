#pragma once
#include <string>
#include <vector>
#include "Constants.h"
using namespace std;
// One course (sheet M_C).
//   like = "-1,1,1,0,0" : suitability of each period of the day (period 4 = evening)
class Course {
public:
    Course(int index, const string& name, const vector<int>& periodPreference);

    int getIndex() {
        return index;
    }
    const string& getName() { 
        return name; 
    }

    int getPeriodPreference(int period) { 
        return periodPreference[period]; 
    }
    int getSlotPreference(int slot) { 
        return periodPreference[periodOf(slot)]; 
    }

    void print();

private:
    int index;
    string name;                  // e.g. "5" (small) or "D1_L_02" (large)
    vector<int> periodPreference;  // like, 5 values
};
