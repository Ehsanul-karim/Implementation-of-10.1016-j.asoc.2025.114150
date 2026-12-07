#include "Schedule.h"
#include <iomanip>
#include <iostream>

Schedule::Schedule(Instance& instance) {
    this->instance = &instance;

    // Give every block a number: task 0's blocks first, then task 1's, ...
    vector<CourseTask>& tasks = instance.getTasks();
    for (int t = 0; t < (int)tasks.size(); t++) {
        vector<int> weeks = tasks[t].getBlockWeeks();
        taskFirstBlock.push_back((int)blockTask.size()); // taskFirstBlock = [0, 2, 4, 5, 7, ...]  // index = task,  value = its first 
        taskNumBlocks.push_back((int)weeks.size());
        for (int w : weeks) {
            blockTask.push_back(t); // blockTask = [0, 0, 1, 1, 2, 3, 3, 4, 4, ...]   // index = block, value = task
            blockWeeks.push_back(w);
        }
    }

    int numRooms = (int)instance.getClassrooms().size();
    int numClasses = (int)instance.getClasses().size();
    int numTeachers = (int)instance.getTeachers().size();
    int numBlocks = (int)blockTask.size();

    grid.assign(numRooms, vector<int>(SLOTS_PER_WEEK, -1));
    blockRoom.assign(numBlocks, -1);
    blockSlot.assign(numBlocks, -1);
    classBusy.assign(numClasses, vector<bool>(SLOTS_PER_WEEK, false));
    teacherBusy.assign(numTeachers, vector<bool>(SLOTS_PER_WEEK, false));
    roomUseCount.assign(numRooms, 0);
    numPlaced = 0;
}

void Schedule::place(int block, int room, int slot) {
    CourseTask& task = instance->getTasks()[blockTask[block]];

    grid[room][slot] = block;
    blockRoom[block] = room;
    blockSlot[block] = slot;

    for (int c : task.getClasses()) {    // a task may have several classes: all become busy
        classBusy[c][slot] = true;
    }
    teacherBusy[task.getTeacher()][slot] = true;
    roomUseCount[room]++;
    numPlaced++;
}

void Schedule::remove(int block) {
    CourseTask& task = instance->getTasks()[blockTask[block]];
    int room = blockRoom[block];
    int slot = blockSlot[block];

    grid[room][slot] = -1;
    blockRoom[block] = -1;
    blockSlot[block] = -1;

    for (int c : task.getClasses()) {
        classBusy[c][slot] = false;
    }
    teacherBusy[task.getTeacher()][slot] = false;
    roomUseCount[room]--;
    numPlaced--;
}

void Schedule::clear() {
    for (int b = 0; b < getNumBlocks(); b++) {
        if (isPlaced(b)) {
            remove(b);
        }
    }
}

int Schedule::getNumRoomsUsed() {
    int count = 0;
    for (int r = 0; r < (int)roomUseCount.size(); r++) {
        if (roomUseCount[r] > 0) {
            count++;
        }
    }
    return count;
}

bool Schedule::isConsistent() {
    int numRooms = (int)grid.size();
    vector<vector<int>> newGrid(numRooms, vector<int>(SLOTS_PER_WEEK, -1));
    vector<vector<bool>> newClassBusy(classBusy.size(), vector<bool>(SLOTS_PER_WEEK, false));
    vector<vector<bool>> newTeacherBusy(teacherBusy.size(), vector<bool>(SLOTS_PER_WEEK, false));
    vector<int> newRoomUseCount(numRooms, 0);
    int newNumPlaced = 0;

    for (int b = 0; b < getNumBlocks(); b++) {
        int room = blockRoom[b];
        int slot = blockSlot[b];
        if (room == -1 && slot == -1) {
            continue;   // not placed
        }
        if (room == -1 || slot == -1) {
            cout << "  block " << b << " has only half a position\n";
            return false;
        }
        if (newGrid[room][slot] != -1) {
            cout << "  blocks " << newGrid[room][slot] << " and " << b << " share room " << room
                 << " slot " << slot << "\n";
            return false;
        }
        newGrid[room][slot] = b;
        CourseTask& task = instance->getTasks()[blockTask[b]];
        for (int c : task.getClasses()) {
            newClassBusy[c][slot] = true;
        }
        newTeacherBusy[task.getTeacher()][slot] = true;
        newRoomUseCount[room]++;
        newNumPlaced++;
    }

    bool ok = true;
    if (newGrid != grid) {
        cout << "  grid does not match block positions\n";
        ok = false;
    }
    if (newClassBusy != classBusy) {
        cout << "  classBusy is wrong\n";
        ok = false;
    }
    if (newTeacherBusy != teacherBusy) {
        cout << "  teacherBusy is wrong\n";
        ok = false;
    }
    if (newRoomUseCount != roomUseCount) {
        cout << "  roomUseCount is wrong\n";
        ok = false;
    }
    if (newNumPlaced != numPlaced) {
        cout << "  numPlaced is " << numPlaced << ", should be " << newNumPlaced << "\n";
        ok = false;
    }
    return ok;
}

void Schedule::printClassWeek(int classIndex) {
    StudentClass& sc = instance->getClasses()[classIndex];

    // Which block (if any) does this class have in each slot?
    vector<int> slotBlock(SLOTS_PER_WEEK, -1);
    for (int t : sc.getTasks()) {
        for (int b = taskFirstBlock[t]; b < taskFirstBlock[t] + taskNumBlocks[t]; b++) {
            if (isPlaced(b)) {
                slotBlock[blockSlot[b]] = b;
            }
        }
    }

    const string dayNames[DAYS_PER_WEEK] = { "Mon", "Tue", "Wed", "Thu", "Fri" };
    cout << "Week of class " << sc.getName() << " (cell = course name / room name, . = free)\n";
    cout << "     ";
    for (int p = 0; p < SLOTS_PER_DAY; p++) {
        cout << left << setw(18) << ("period " + to_string(p));
    }
    cout << "\n";
    for (int d = 0; d < DAYS_PER_WEEK; d++) {
        cout << dayNames[d] << "  ";
        for (int p = 0; p < SLOTS_PER_DAY; p++) {
            int b = slotBlock[d * SLOTS_PER_DAY + p];
            string cell = ".";
            if (b != -1) {
                CourseTask& task = instance->getTasks()[blockTask[b]];
                cell = instance->getCourses()[task.getCourse()].getName() + "/" +
                       instance->getClassrooms()[blockRoom[b]].getName();
            }
            cout << left << setw(18) << cell;
        }
        cout << "\n";
    }
}

void Schedule::printSummary() {
    cout << "Schedule of " << instance->getName() << ": " << numPlaced << " / " << getNumBlocks()
         << " blocks placed, " << getNumRoomsUsed() << " rooms used\n";
}
