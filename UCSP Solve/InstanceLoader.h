#pragma once
#include <string>
#include <vector>
#include "Instance.h"
using namespace std;

// Builds an Instance from the CSV files made by tools/export_csv.py:
//   <dataRoot>/classrooms.csv                        384 rooms, used by every instance
//   <dataRoot>/small_new_clean/l_data01/CT_test.csv  (also CL.csv, M_T.csv, M_C.csv)
//   <dataRoot>/large_new_clean/data1_4/CT_test.csv   ...
//
// Paper instances:  1..10  = l_data01 .. l_data10
//                   11     = data1_4
//                   12..20 = data1_4 + data2 + ... (one more data file each time).
//                            Every class, teacher and task remembers its file number,
//                            so each file can be scored separately (as in the paper).
class InstanceLoader {
public:
    InstanceLoader(const string& dataRoot);

    Instance load(int instanceId);
    static vector<string> getDataFolders(int instanceId);

private:
    void loadClassrooms(Instance& instance);
    void loadFolder(const string& folder, Instance& instance);

    string dataRoot;
};
