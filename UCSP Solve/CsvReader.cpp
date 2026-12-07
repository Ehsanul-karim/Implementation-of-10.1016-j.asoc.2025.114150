#include "CsvReader.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

CsvTable::CsvTable(const vector<string>& header, const vector<vector<string>>& rows) {
    this->header = header;
    this->rows = rows;
    for (int i = 0; i < (int)header.size(); i++) {
        columnIndex[header[i]] = i;
    }
}

string CsvTable::get(int row, const string& column) {
    return rows[row][columnIndex[column]];
}

int CsvTable::getInt(int row, const string& column) {
    return stoi(get(row, column));
}

CsvTable CsvReader::read(const string& path) {
    ifstream file(path);
    if (!file) {
        throw runtime_error("Cannot open " + path);
    }
    vector<string> header;
    vector<vector<string>> rows;
    string line;
    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();   // Windows line ending
        }
        if (line.empty()) {
            continue;
        }
        if (header.empty()) {
            header = parseLine(line);
        } else {
            rows.push_back(parseLine(line));
        }
    }
    return CsvTable(header, rows);
}

// Splits one CSV line. A field in quotes may contain commas, e.g.  1,"7,9",3
vector<string> CsvReader::parseLine(const string& line) {
    vector<string> fields;
    string field;
    bool inQuotes = false;
    for (char ch : line) {
        if (ch == '"') {
            inQuotes = !inQuotes;
        } else if (ch == ',' && !inQuotes) {
            fields.push_back(field);
            field.clear();
        } else {
            field += ch;
        }
    }
    fields.push_back(field);
    return fields;
}

vector<string> CsvReader::split(const string& text, char separator) {
    vector<string> parts;
    stringstream ss(text);
    string part;
    while (getline(ss, part, separator)) {
        parts.push_back(part);
    }
    return parts;
}

vector<int> CsvReader::splitInts(const string& text, char separator) {
    vector<int> values;
    for (string& part : split(text, separator)) {
        values.push_back(stoi(part));
    }
    return values;
}
