#include "Instance.h"
#include <iomanip>
#include <iostream>
#include <stdexcept>

Instance::Instance(const string& name) {
    this->name = name;
}

int Instance::addFile(const string& fileName) {
    fileNames.push_back(fileName);
    return (int)fileNames.size() - 1;
}

int Instance::addClassroom(const string& roomName, RoomType type) {
    int index = (int)classrooms.size();
    classrooms.push_back(Classroom(index, roomName, type));
    roomsByType[type].push_back(index);
    return index;
}

int Instance::addClass(int file, const string& className) {
    int index = (int)classes.size();
    classes.push_back(StudentClass(index, file, className));
    classByName[className] = index;
    return index;
}

int Instance::addTeacher(int file, const string& teacherName, vector<int> dayPreference, int continuity) {
    int index = (int)teachers.size();
    teachers.push_back(Teacher(index, file, teacherName, dayPreference, continuity));
    teacherByName[teacherName] = index;
    return index;
}

int Instance::addCourse(const string& courseName, const vector<int>& periodPreference) {
    int index = (int)courses.size();
    courses.push_back(Course(index, courseName, periodPreference));
    courseByName[courseName] = index;
    return index;
}

int Instance::addTask(const vector<int>& taskClasses, int teacher, CourseTask cs) {
    int index = (int)tasks.size();
    tasks.push_back(cs);
    teachers[teacher].addTask(index);
    for (int c : taskClasses) {
        classes[c].addTask(index);
    }
    return index;
}

int Instance::findByName(map<string, int>& names, const string& key, const string& what) {
    if (names.count(key) == 0) {
        throw runtime_error("Unknown " + what + ": " + key);
    }
    return names[key];
}

int Instance::findClass(const string& key) {
    return findByName(classByName, key, "class");
}

int Instance::findTeacher(const string& key) {
    return findByName(teacherByName, key, "teacher");
}

int Instance::findCourse(const string& key) {
    return findByName(courseByName, key, "course");
}

int Instance::getNumBlocks() {
    int total = 0;
    for (CourseTask& task : tasks) {
        total += (int)task.getBlockWeeks().size();
    }
    return total;
}

void Instance::printSummary() {
    cout << left << setw(12) << name
         << " files " << setw(3) << fileNames.size()
         << " tasks " << setw(5) << tasks.size()
         << " blocks " << setw(5) << getNumBlocks()
         << " classes " << setw(4) << classes.size()
         << " teachers " << setw(4) << teachers.size()
         << " courses " << setw(5) << courses.size()
         << " rooms " << classrooms.size() << "\n";
}
