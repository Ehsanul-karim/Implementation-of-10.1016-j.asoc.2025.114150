#pragma once
#include <string>
#include <vector>
using namespace std;
// Weekly time grid used by the paper and the authors' code.
// A week has 5 days x 5 periods = 25 slots. Period 4 of each day is the evening.
const int DAYS_PER_WEEK = 5;
const int SLOTS_PER_DAY = 5;
const int SLOTS_PER_WEEK = DAYS_PER_WEEK * SLOTS_PER_DAY;   // 25
const int TOTAL_WEEKS = 16;                                 // one block runs for at most 16 weeks
const int ROOM_TYPE_COUNT = 6;
const string room_type_names[ROOM_TYPE_COUNT] = { "lc", "mc", "bc", "ml", "ll", "pg" };

inline int dayOf(int slot) {
	return slot / SLOTS_PER_DAY;
}        // 0..4 (Mon..Fri)
inline int periodOf(int slot) {
	return slot % SLOTS_PER_DAY;
}     // 0..4
inline bool isEvening(int slot) {
	return periodOf(slot) == SLOTS_PER_DAY - 1; 
}

enum RoomType { 
	LC, MC, BC, ML, LL, PG 
};

// A set of room types, e.g. the types a task may use ("lc,mc").
// One entry per room type: 1 = allowed, 0 = not allowed. "lc,mc" -> {1, 1, 0, 0, 0, 0}
typedef vector<int> RoomSet;
const RoomSet EMPTY_ROOM_SET(ROOM_TYPE_COUNT, 0);   // 6 zeros 