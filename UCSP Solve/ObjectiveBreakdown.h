#pragma once
#include <string>
#include <vector>
using namespace std;

const int NUM_TERMS = 7;
const string TERM_NAMES[NUM_TERMS] = { "F1 evening", "F2 balance", "F3 continuity", "F4 teacher day",
                                       "F5 course period", "F6 same course/day", "F7 rooms" };

// The objective of one timetable, split into its 7 terms, for every college and averaged.
// Filled by Evaluator::breakdown(). Needed for the paper's Tables 11 and 13.
//   raw  : value of the term before normalising (F2 raw = p22 = p2 x class hours)
//   norm : normalised value (what enters F with its weight)
//   value: F of the college, rounded to 4 decimals
class ObjectiveBreakdown {
public:
    void addCollege(const string& fileName, const vector<double>& raw, const vector<double>& norm, double value);

    int getNumColleges() {
        return (int)fileNames.size();
    }
    const string& getFileName(int college) {
        return fileNames[college];
    }
    double getRaw(int college, int term) {
        return raw[college][term];
    }
    double getNorm(int college, int term) {
        return norm[college][term];
    }
    double getCollegeValue(int college) {
        return values[college];
    }

    // F of the whole timetable = mean of the college values (same as Evaluator::evaluate)
    double getValue();
    // A term averaged over the colleges
    double getMeanRaw(int term);
    double getMeanNorm(int term);

    // The 14 numbers the authors' GA_RG_HH() returns as "detail" (and the paper's tables use):
    // per college, obj_func_detail() rounds the normalised terms to 4 decimals and raw p22 to 2,
    // then GA_RG_HH() averages them over colleges. Result: 7 normalised, then 7 raw values.
    vector<double> getAuthorsDetail();

    void print();   // table: one row per term, one column per college, plus the mean

private:
    vector<string> fileNames;
    vector<vector<double>> raw;    // [college][term]
    vector<vector<double>> norm;   // [college][term]
    vector<double> values;         // [college]
};
