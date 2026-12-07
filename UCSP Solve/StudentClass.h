#pragma once
#include <string>
#include <vector>
using namespace std;
// One student class (sheet CL).
class StudentClass {
public:
    StudentClass(int index, int file, const string& name);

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

    void addTask(int taskIndex) { 
        tasks.push_back(taskIndex); 
    }
    void print();

private:
    int index;               // 0-based position in the instance
    int file;                // which data file it came from (0 = first file of the instance)
    std::string name;        // e.g. "7" (small) or "D2_24_A_01" (large)
    std::vector<int> tasks;  // tasks this class attends
};
