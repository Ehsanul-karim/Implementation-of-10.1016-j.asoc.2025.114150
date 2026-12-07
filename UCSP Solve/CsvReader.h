#pragma once
#include <map>
#include <string>
#include <vector>
using namespace std;

// The contents of one CSV file. Columns are looked up by their header name.
class CsvTable {
public:
    CsvTable(const vector<string>& header, const vector<vector<string>>& rows);

    int numRows() {
        return (int)rows.size();
    }
    string get(int row, const string& column);
    int getInt(int row, const string& column);

private:
    vector<string> header;
    vector<vector<string>> rows;
    map<string, int> columnIndex;   // column name -> position
};

class CsvReader {
public:
    static CsvTable read(const string& path);

    // "7,9" -> {"7", "9"}  and  "-1,0,1,0,0" -> {-1, 0, 1, 0, 0}
    static vector<string> split(const string& text, char separator = ',');
    static vector<int> splitInts(const string& text, char separator = ',');

private:
    static vector<string> parseLine(const string& line);
};
