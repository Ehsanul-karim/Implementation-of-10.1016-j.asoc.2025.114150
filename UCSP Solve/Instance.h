#pragma once
#include <map>
#include <string>
#include <vector>
#include "Classroom.h"
#include "Course.h"
#include "CourseTask.h"
#include "StudentClass.h"
#include "Teacher.h"
using namespace std;

// Everything loaded for one problem instance. Built once by InstanceLoader.
// Every object is stored in a vector and referred to by its 0-based index.
class Instance {
public:
    Instance(const string& name);

    // Used by InstanceLoader. Each returns the index of the new object.
    // "file" = which data file of the instance it came from (0, 1, 2, ...).
    int addFile(const string& fileName);
    int addClassroom(const string& name, RoomType type);
    int addClass(int file, const string& name);
    int addTeacher(int file, const string& name, vector<int> dayPreference, int continuity);
    int addCourse(const string& name, const vector<int>& periodPreference);
    int addTask(const vector<int>& taskClasses, int teacher, CourseTask cs);

    // Find an object index by its name (names are unique in the clean data)
    int findClass(const string& name);
    int findTeacher(const string& name);
    int findCourse(const string& name);

    const string& getName() {
        return name;
    }
    vector<string>& getFileNames() {
        return fileNames;
    }
    int getNumFiles() {
        return (int)fileNames.size();
    }
    vector<Classroom>& getClassrooms() {
        return classrooms;
    }
    vector<StudentClass>& getClasses() {
        return classes;
    }
    vector<Teacher>& getTeachers() {
        return teachers;
    }
    vector<Course>& getCourses() {
        return courses;
    }
    vector<CourseTask>& getTasks() {
        return tasks;
    }
    vector<int>& getRoomsOfType(RoomType type) {
        return roomsByType[type];
    }

    int getNumBlocks();   // timetable cells needed by all tasks
    void printSummary();

private:
    int findByName(map<string, int>& names, const string& name, const string& what);

    string name;
    vector<string> fileNames;   // data files of this instance, e.g. {"data1_4", "data2"}
    vector<Classroom> classrooms;
    vector<StudentClass> classes;
    vector<Teacher> teachers;
    vector<Course> courses;
    vector<CourseTask> tasks;

    map<string, int> classByName;
    map<string, int> teacherByName;
    map<string, int> courseByName;
    vector<int> roomsByType[ROOM_TYPE_COUNT];   // room indices of each type
};
