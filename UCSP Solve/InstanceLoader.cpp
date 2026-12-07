#include "InstanceLoader.h"
#include "CsvReader.h"

InstanceLoader::InstanceLoader(const string& dataRoot) {
    this->dataRoot = dataRoot;
}

vector<string> InstanceLoader::getDataFolders(int instanceId) {
    vector<string> folders;
    if (instanceId <= 10) {
        string number = (instanceId < 10 ? "0" : "") + to_string(instanceId);
        folders.push_back("small_new_clean/l_data" + number);
    } else {
        folders.push_back("large_new_clean/data1_4");
        for (int i = 2; i <= instanceId - 10; i++) {   // 12 -> data2, 20 -> data2..data10
            folders.push_back("large_new_clean/data" + to_string(i));
        }
    }
    return folders;
}

Instance InstanceLoader::load(int instanceId) {
    Instance instance("Instance " + to_string(instanceId));
    loadClassrooms(instance);
    //instance.getClassrooms();
    for (string& folder : getDataFolders(instanceId)) {
        loadFolder(folder, instance);
    }
    return instance;
}

void InstanceLoader::loadClassrooms(Instance& instance) {
    CsvTable rooms = CsvReader::read(dataRoot + "/classrooms.csv");
    for (int r = 0; r < rooms.numRows(); r++) {
        instance.addClassroom(rooms.get(r, "name"), parseRoomType(rooms.get(r, "type")));
    }
}

void InstanceLoader::loadFolder(const string& folder, Instance& instance) {
    string path = dataRoot + "/" + folder + "/";
    string fileName = folder.substr(folder.find('/') + 1);   // "large_new_clean/data2" -> "data2"
    int file = instance.addFile(fileName);

    // Classes, teachers and courses first, because tasks refer to them by name
    CsvTable cl = CsvReader::read(path + "CL.csv");
    for (int r = 0; r < cl.numRows(); r++) {
        instance.addClass(file, cl.get(r, "name"));
    }

    CsvTable mt = CsvReader::read(path + "M_T.csv");
    for (int r = 0; r < mt.numRows(); r++) {
        instance.addTeacher(file, mt.get(r, "name"), CsvReader::splitInts(mt.get(r, "like1")), mt.getInt(r, "like3"));
    }

    CsvTable mc = CsvReader::read(path + "M_C.csv");
    for (int r = 0; r < mc.numRows(); r++) {
        instance.addCourse(mc.get(r, "name"), CsvReader::splitInts(mc.get(r, "like")));
    }

    CsvTable ct = CsvReader::read(path + "CT_test.csv");
    for (int r = 0; r < ct.numRows(); r++) {
        vector<int> classes;
        for (string& className : CsvReader::split(ct.get(r, "class"))) {
            classes.push_back(instance.findClass(className));
        }
        RoomSet allowedRooms = EMPTY_ROOM_SET;
        for (string& roomType : CsvReader::split(ct.get(r, "cr_type"))) {
            allowedRooms[parseRoomType(roomType)] = 1;
        }
        int index = instance.getTasks().size();
        CourseTask cs = CourseTask(index, 
            file, 
            ct.getInt(r, "id"), 
            classes, 
            instance.findCourse(ct.get(r, "course")), 
            instance.findTeacher(ct.get(r, "teacher")), 
            ct.getInt(r, "time"), 
            ct.get(r, "type"), 
            allowedRooms, 
            ct.getInt(r, "start_week")
        );
        
        instance.addTask(classes, instance.findTeacher(ct.get(r, "teacher")), cs);
    }
}
