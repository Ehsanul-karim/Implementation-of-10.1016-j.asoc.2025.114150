//#include <iostream>
//#include <string>
//#include "InstanceLoader.h"
//
//#define DISPLAY_Instance(item) for(int q=0; q<instance.get##item().size(); q++)  instance.get##item()[q].print();
//
//using namespace std;
//
//// Day 1 check: load all 20 paper instances and print their sizes.
//// Usage: "UCSP Solve.exe" [dataRoot]     (default ../data, i.e. UCSP Solve/data
////                                         when run from Visual Studio)
//int main(int argc, char* argv[]) {
//    string dataRoot = "../data";
//    if (argc > 1) {
//        dataRoot = argv[1];
//    }
//
//    InstanceLoader loader(dataRoot);
//    try {
//        for (int id = 1; id <= 20; id++) {
//            Instance instance = loader.load(id);
//            instance.printSummary();
//        }
//
//        // A closer look at a few objects of Instance 11
//        Instance instance = loader.load(11);
//        cout << "\nSample objects from " << instance.getName() << ":\n";
//        //DISPLAY_Instance(Tasks);
//        //DISPLAY_Instance(Teachers);
//        //DISPLAY_Instance(Courses);
//        //DISPLAY_Instance(Classrooms);
//        instance.getTasks()[0].print();
//        instance.getClasses()[0].print();
//        instance.getTeachers()[0].print();
//        instance.getCourses()[0].print();
//        instance.getClassrooms()[0].print();
//        instance.printSummary();
//
//
//        // Per-file counts of Instance 12 (each file will be scored separately)
//        Instance big = loader.load(12);
//        cout << "\nFiles of " << big.getName() << ":\n";
//        for (int f = 0; f < big.getNumFiles(); f++) {
//            int numTasks = 0;
//            int numClasses = 0;
//            int numTeachers = 0;
//            for (CourseTask& task : big.getTasks()) {
//                if (task.getFile() == f) {
//                    numTasks++;
//                }
//            }
//            for (StudentClass& c : big.getClasses()) {
//                if (c.getFile() == f) {
//                    numClasses++;
//                }
//            }
//            for (Teacher& t : big.getTeachers()) {
//                if (t.getFile() == f) {
//                    numTeachers++;
//                }
//            }
//            cout << "  file " << f << " (" << big.getFileNames()[f] << "): " << numTasks << " tasks, "
//                << numClasses << " classes, " << numTeachers << " teachers\n";
//        }
//    }
//    catch (exception& e) {
//        cout << "Error: " << e.what() << "\n";
//        return 1;
//    }
//    return 0;
//}
