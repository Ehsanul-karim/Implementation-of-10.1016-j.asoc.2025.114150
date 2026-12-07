#include "Operators.h"
#include <algorithm>

// slot -> the slot it pairs with for teacher continuity (periods 0-1 and 2-3), -1 for the evening
static int partnerOf(int slot) {
    int period = periodOf(slot);
    if (period == 0 || period == 2) {
        return slot + 1;
    }
    if (period == 1 || period == 3) {
        return slot - 1;
    }
    return -1;
}

static int pick(vector<int>& list, mt19937& rng) {
    return list[rng() % list.size()];
}

Operators::Operators(Instance& instance, ConstraintChecker& checker) {
    this->instance = &instance;
    this->checker = &checker;
}

void Operators::apply(int op, Schedule& schedule, mt19937& rng) {
    for (int f = 0; f < instance->getNumFiles(); f++) {
        vector<int> rooms = usedRooms(schedule, f);
        if (rooms.empty()) {
            continue;
        }
        if (op == 0) {
            swapSlots(schedule, f, rooms, rng);
        }
        else if (op == 1 || op == 4) {
            evening(schedule, f, rooms, rng);
        }
        else if (op == 2) {
            RoomType type = RoomType(rng() % ROOM_TYPE_COUNT);
            swapSlots(schedule, f, instance->getRoomsOfType(type), rng);
        }
        else if (op == 3) {
            randomMove(schedule, f, rooms, rng);
        }
        else if (op == 5) {
            sameCourseDay(schedule, f, rooms, rng);
        }
        else if (op == 6) {
            coursePeriod(schedule, f, rooms, rng);
        }
        else if (op == 7) {
            teacherDay(schedule, f, rooms, rng);
        }
        else if (op == 8) {
            continuity(schedule, f, rooms, rng);
        }
        // op 9: do nothing
    }
}

bool Operators::canSwap(Schedule& schedule, int b1, int room, int slot) {
    int slot1 = schedule.getSlot(b1);
    if (slot1 == slot) {
        return false;
    }
    // b1 goes to slot: its teacher and classes must be free there
    if (!checker->isSlotFree(schedule, schedule.getBlockTask(b1), slot)) {
        return false;
    }
    // the block in the cell (if any) goes to b1's slot
    int b2 = schedule.getBlockAt(room, slot);
    if (b2 != -1 && !checker->isSlotFree(schedule, schedule.getBlockTask(b2), slot1)) {
        return false;
    }
    return true;
}

bool Operators::targetOk(Schedule& schedule, int b1, int room, int slot, int maxWeight) {
    int b2 = schedule.getBlockAt(room, slot);
    if (b2 == -1) {
        return true;
    }
    if (b2 == b1) {
        return false;
    }
    CourseTask& task1 = taskOf(schedule, b1);
    CourseTask& task2 = taskOf(schedule, b2);
    if (task2.getFile() != task1.getFile()) {
        return false;   // a block of another college is never moved
    }
    if (task2.getCourse() == task1.getCourse() || weight(schedule, b2) >= maxWeight) {
        return false;
    }
    // b2 moves into b1's old room, so that room's type must suit b2
    RoomType oldType = instance->getClassrooms()[schedule.getRoom(b1)].getType();
    return task2.allowsRoom(oldType);
}

void Operators::swapCells(Schedule& schedule, int b1, int room, int slot) {
    int room1 = schedule.getRoom(b1);
    int slot1 = schedule.getSlot(b1);
    int b2 = schedule.getBlockAt(room, slot);
    schedule.remove(b1);
    if (b2 != -1) {
        schedule.remove(b2);
    }
    schedule.place(b1, room, slot);
    if (b2 != -1) {
        schedule.place(b2, room1, slot1);
    }
}

bool Operators::tryMove(Schedule& schedule, int b1, vector<int> slots, vector<int> rooms, mt19937& rng,
                        int maxWeight) {
    shuffle(slots.begin(), slots.end(), rng);
    for (int slot : slots) {
        shuffle(rooms.begin(), rooms.end(), rng);
        for (int room : rooms) {
            if (targetOk(schedule, b1, room, slot, maxWeight) && canSwap(schedule, b1, room, slot)) {
                swapCells(schedule, b1, room, slot);
                return true;
            }
        }
    }
    return false;
}

vector<int> Operators::blocksOf(Schedule& schedule, int file) {
    vector<int> blocks;
    for (int b = 0; b < schedule.getNumBlocks(); b++) {
        if (schedule.isPlaced(b) && taskOf(schedule, b).getFile() == file) {
            blocks.push_back(b);
        }
    }
    return blocks;
}

vector<int> Operators::usedRooms(Schedule& schedule, int file) {
    vector<bool> used(instance->getClassrooms().size(), false);
    for (int b : blocksOf(schedule, file)) {
        used[schedule.getRoom(b)] = true;
    }
    vector<int> rooms;
    for (int r = 0; r < (int)used.size(); r++) {
        if (used[r]) {
            rooms.push_back(r);
        }
    }
    return rooms;
}

vector<int> Operators::suitableRooms(Schedule& schedule, vector<int>& rooms, int block) {
    vector<int> result;
    CourseTask& task = taskOf(schedule, block);
    for (int r : rooms) {
        if (task.allowsRoom(instance->getClassrooms()[r].getType())) {
            result.push_back(r);
        }
    }
    return result;
}

// L1 / L3: pick two slots of the same kind, then in every given room swap what this college has there.
// A cell holding another college's block is left alone.
void Operators::swapSlots(Schedule& schedule, int file, vector<int>& rooms, mt19937& rng) {
    int slot1 = rng() % SLOTS_PER_WEEK;
    vector<int> sameKind;
    for (int s = 0; s < SLOTS_PER_WEEK; s++) {
        if (s != slot1 && isEvening(s) == isEvening(slot1)) {
            sameKind.push_back(s);
        }
    }
    int slot2 = pick(sameKind, rng);

    for (int room : rooms) {
        int b1 = schedule.getBlockAt(room, slot1);
        int b2 = schedule.getBlockAt(room, slot2);
        bool mine1 = b1 != -1 && taskOf(schedule, b1).getFile() == file;
        bool mine2 = b2 != -1 && taskOf(schedule, b2).getFile() == file;
        if (mine1 && (mine2 || b2 == -1)) {
            if (canSwap(schedule, b1, room, slot2)) {
                swapCells(schedule, b1, room, slot2);
            }
        }
        else if (mine2 && b1 == -1) {
            if (canSwap(schedule, b2, room, slot1)) {
                swapCells(schedule, b2, room, slot1);
            }
        }
    }
}

// L4: a random used room, a random block of this college in it, moved anywhere it may go
void Operators::randomMove(Schedule& schedule, int file, vector<int>& rooms, mt19937& rng) {
    int room = pick(rooms, rng);
    vector<int> blocks;
    for (int s = 0; s < SLOTS_PER_WEEK; s++) {
        int b = schedule.getBlockAt(room, s);
        if (b != -1 && taskOf(schedule, b).getFile() == file) {
            blocks.push_back(b);
        }
    }
    int b1 = pick(blocks, rng);
    vector<int> allSlots;
    for (int s = 0; s < SLOTS_PER_WEEK; s++) {
        allSlots.push_back(s);
    }
    tryMove(schedule, b1, allSlots, suitableRooms(schedule, rooms, b1), rng);
}

// L5: 10 times: in a random evening slot, take this college's heaviest block and move it to a day
// slot, into an empty cell or swapping with a lighter block
void Operators::evening(Schedule& schedule, int file, vector<int>& rooms, mt19937& rng) {
    vector<int> daySlots;
    for (int s = 0; s < SLOTS_PER_WEEK; s++) {
        if (!isEvening(s)) {
            daySlots.push_back(s);
        }
    }
    for (int x = 0; x < 10; x++) {
        int slot = (rng() % DAYS_PER_WEEK) * SLOTS_PER_DAY + SLOTS_PER_DAY - 1;
        int b1 = -1;
        int heaviest = 0;
        for (int room : rooms) {
            int b = schedule.getBlockAt(room, slot);
            if (b != -1 && taskOf(schedule, b).getFile() == file && weight(schedule, b) > heaviest) {
                b1 = b;
                heaviest = weight(schedule, b);
            }
        }
        if (b1 != -1) {
            tryMove(schedule, b1, daySlots, suitableRooms(schedule, rooms, b1), rng, heaviest);
        }
    }
}

// L6: 10 times: find the blocks whose course one of their classes already has on that day
// (rooms in order, then slots, like the authors' loop) and move one of them
void Operators::sameCourseDay(Schedule& schedule, int file, vector<int>& rooms, mt19937& rng) {
    int numClasses = (int)instance->getClasses().size();
    vector<int> allSlots;
    for (int s = 0; s < SLOTS_PER_WEEK; s++) {
        allSlots.push_back(s);
    }
    for (int x = 0; x < 10; x++) {
        vector<vector<int>> seen(numClasses * DAYS_PER_WEEK);   // [class * 5 + day] -> courses so far
        vector<int> repeats;
        for (int room : rooms) {
            for (int s = 0; s < SLOTS_PER_WEEK; s++) {
                int b = schedule.getBlockAt(room, s);
                if (b == -1 || taskOf(schedule, b).getFile() != file) {
                    continue;
                }
                CourseTask& task = taskOf(schedule, b);
                bool repeated = false;
                for (int c : task.getClasses()) {
                    vector<int>& courses = seen[c * DAYS_PER_WEEK + dayOf(s)];
                    if (find(courses.begin(), courses.end(), task.getCourse()) != courses.end()) {
                        repeated = true;
                    }
                    else {
                        courses.push_back(task.getCourse());
                    }
                }
                if (repeated) {
                    repeats.push_back(b);
                }
            }
        }
        if (repeats.empty()) {
            return;
        }
        int b1 = pick(repeats, rng);
        tryMove(schedule, b1, allSlots, suitableRooms(schedule, rooms, b1), rng);
    }
}

// L7: 2 times: a block in a period its course dislikes (-1) goes to a period with like >= 0;
// a block in a neutral period (0) goes to a period with like = 1
void Operators::coursePeriod(Schedule& schedule, int file, vector<int>& rooms, mt19937& rng) {
    vector<Course>& courses = instance->getCourses();
    for (int x = 0; x < 2; x++) {
        vector<int> candidates;
        for (int b : blocksOf(schedule, file)) {
            int like = courses[taskOf(schedule, b).getCourse()].getSlotPreference(schedule.getSlot(b));
            if (like < 1) {
                candidates.push_back(b);   // whether a better period exists is checked below
            }
        }
        shuffle(candidates.begin(), candidates.end(), rng);
        for (int b1 : candidates) {
            Course& course = courses[taskOf(schedule, b1).getCourse()];
            int like = course.getSlotPreference(schedule.getSlot(b1));
            vector<int> slots;
            for (int s = 0; s < SLOTS_PER_WEEK; s++) {
                if (course.getSlotPreference(s) > like) {
                    slots.push_back(s);   // -1 -> 0 or 1,  0 -> 1
                }
            }
            if (!slots.empty()) {
                tryMove(schedule, b1, slots, suitableRooms(schedule, rooms, b1), rng);
                break;
            }
        }
    }
}

// L8: 2 times, the same as L7 with the teacher's day preference (like1)
void Operators::teacherDay(Schedule& schedule, int file, vector<int>& rooms, mt19937& rng) {
    vector<Teacher>& teachers = instance->getTeachers();
    for (int x = 0; x < 2; x++) {
        vector<int> candidates = blocksOf(schedule, file);
        shuffle(candidates.begin(), candidates.end(), rng);
        for (int b1 : candidates) {
            Teacher& teacher = teachers[taskOf(schedule, b1).getTeacher()];
            int like = teacher.getSlotPreference(schedule.getSlot(b1));
            if (like >= 1) {
                continue;
            }
            vector<int> slots;
            for (int s = 0; s < SLOTS_PER_WEEK; s++) {
                if (teacher.getSlotPreference(s) > like) {
                    slots.push_back(s);
                }
            }
            if (!slots.empty()) {
                tryMove(schedule, b1, slots, suitableRooms(schedule, rooms, b1), rng);
                break;
            }
        }
    }
}

// L9: 10 times: a teacher who likes pairs (like3 = 1) teaches one slot of a pair but not the other.
// Move another of its blocks (one that is not already in a full pair) into the missing slot.
void Operators::continuity(Schedule& schedule, int file, vector<int>& rooms, mt19937& rng) {
    vector<Teacher>& teachers = instance->getTeachers();
    for (int x = 0; x < 10; x++) {
        vector<int> blocks = blocksOf(schedule, file);
        shuffle(blocks.begin(), blocks.end(), rng);

        for (int b : blocks) {
            int t = taskOf(schedule, b).getTeacher();
            if (teachers[t].getContinuity() != 1) {
                continue;
            }
            // slots that would complete a half pair of this teacher
            vector<int> missing;
            for (int s = 0; s < SLOTS_PER_WEEK; s++) {
                int p = partnerOf(s);
                if (p != -1 && schedule.isTeacherBusy(t, s) && !schedule.isTeacherBusy(t, p)) {
                    missing.push_back(p);
                }
            }
            if (missing.empty()) {
                continue;
            }
            int target = pick(missing, rng);

            // the teacher's blocks that may move: not in a full pair, not the partner of the target
            vector<int> movable;
            for (int task : teachers[t].getTasks()) {
                int first = schedule.getFirstBlock(task);
                for (int tb = first; tb < first + schedule.getNumBlocksOf(task); tb++) {
                    if (!schedule.isPlaced(tb) || taskOf(schedule, tb).getFile() != file) {
                        continue;
                    }
                    int s = schedule.getSlot(tb);
                    int p = partnerOf(s);
                    bool inFullPair = p != -1 && schedule.isTeacherBusy(t, p);
                    if (!inFullPair && s != partnerOf(target)) {
                        movable.push_back(tb);
                    }
                }
            }
            shuffle(movable.begin(), movable.end(), rng);
            for (int tb : movable) {
                if (tryMove(schedule, tb, { target }, suitableRooms(schedule, rooms, tb), rng)) {
                    break;
                }
            }
            break;   // one teacher per round
        }
    }
}
