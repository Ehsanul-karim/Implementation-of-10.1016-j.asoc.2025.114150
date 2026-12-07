#pragma once
#include <vector>
#include "Instance.h"
using namespace std;

// One timetable: a grid of rooms x 25 weekly slots.
//
// The things that get placed are BLOCKS, not tasks. A task of 16 weeks or less is
// one block; a longer task is split by CourseTask::getBlockWeeks() (20 -> {16, 4}).
// Every block of every task gets one global number 0..numBlocks-1, and each placed
// block sits in exactly one (room, slot) cell.
//
// Besides the grid, Schedule keeps lookup tables (who is busy when, where each block is)
// so the checker and the GA never have to scan the whole grid.
//
// place() and remove() do NOT check the rules. Ask ConstraintChecker first (Task 2).
class Schedule {
public:
    Schedule(Instance& instance);

    // Put a block into (room, slot), or take it out again.
    // remove() is the exact reverse of place().
    void place(int block, int room, int slot);
    void remove(int block);
    void clear();   // remove every block

    // Blocks
    int getNumBlocks() {
        return (int)blockTask.size();
    }
    int getNumPlaced() {
        return numPlaced;
    }
    int getBlockTask(int block) {
        return blockTask[block];
    }
    int getBlockWeeks(int block) {
        return blockWeeks[block];
    }
    int getFirstBlock(int task) {       // blocks of a task are numbered one after another:
        return taskFirstBlock[task];    // getFirstBlock(t) .. getFirstBlock(t) + getNumBlocksOf(t) - 1
    }
    int getNumBlocksOf(int task) {
        return taskNumBlocks[task];
    }

    // Where is a block? (-1 if it is not placed)
    bool isPlaced(int block) {
        return blockRoom[block] != -1;
    }
    int getRoom(int block) {
        return blockRoom[block];
    }
    int getSlot(int block) {
        return blockSlot[block];
    }

    // What is in a cell? (-1 = empty)
    int getBlockAt(int room, int slot) {
        return grid[room][slot];
    }
    bool isRoomFree(int room, int slot) {
        return grid[room][slot] == -1;
    }

    // Who is busy when?
    bool isClassBusy(int classIndex, int slot) {
        return classBusy[classIndex][slot];
    }
    bool isTeacherBusy(int teacher, int slot) {
        return teacherBusy[teacher][slot];
    }
    int getRoomUseCount(int room) {     // blocks in this room over the whole week
        return roomUseCount[room];
    }
    int getNumRoomsUsed();              // rooms holding at least one block

    // Self-test: rebuild every lookup table from blockRoom/blockSlot and compare.
    // Returns true if grid, busy tables, room counts and numPlaced all agree.
    bool isConsistent();

    void printClassWeek(int classIndex);   // 5 x 5 table of one class's week
    void printSummary();

private:
    Instance* instance;

    // Block list, made once in the constructor
    vector<int> blockTask;        // [block] -> task index
    vector<int> blockWeeks;       // [block] -> weeks of this block (16, 4, ...)
    vector<int> taskFirstBlock;   // [task]  -> number of its first block
    vector<int> taskNumBlocks;    // [task]  -> how many blocks it has

    // The timetable
    vector<vector<int>> grid;            // [room][slot] -> block, -1 = empty
    vector<int> blockRoom;               // [block] -> room, -1 = not placed
    vector<int> blockSlot;               // [block] -> slot, -1 = not placed

    // Lookup tables, kept up to date by place() and remove()
    vector<vector<bool>> classBusy;      // [class][slot]
    vector<vector<bool>> teacherBusy;    // [teacher][slot]
    vector<int> roomUseCount;            // [room] -> blocks in that room
    int numPlaced;
};
