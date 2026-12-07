#include "ObjectiveBreakdown.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iomanip>
#include <iostream>

// Python's round(x, digits): correctly rounded from the exact binary value, as printf does
static double roundTo(double value, int digits) {
    char text[64];
    snprintf(text, sizeof(text), "%.*f", digits, value);
    return strtod(text, nullptr);
}

void ObjectiveBreakdown::addCollege(const string& fileName, const vector<double>& rawValues,
                                    const vector<double>& normValues, double value) {
    fileNames.push_back(fileName);
    raw.push_back(rawValues);
    norm.push_back(normValues);
    values.push_back(value);
}

double ObjectiveBreakdown::getValue() {
    double total = 0;
    for (double v : values) {
        total += v;
    }
    return total / getNumColleges();
}

double ObjectiveBreakdown::getMeanRaw(int term) {
    double total = 0;
    for (int c = 0; c < getNumColleges(); c++) {
        total += raw[c][term];
    }
    return total / getNumColleges();
}

double ObjectiveBreakdown::getMeanNorm(int term) {
    double total = 0;
    for (int c = 0; c < getNumColleges(); c++) {
        total += norm[c][term];
    }
    return total / getNumColleges();
}

vector<double> ObjectiveBreakdown::getAuthorsDetail() {
    vector<double> detail(2 * NUM_TERMS, 0);
    for (int c = 0; c < getNumColleges(); c++) {
        for (int k = 0; k < NUM_TERMS; k++) {
            detail[k] += roundTo(norm[c][k], 4);
            detail[NUM_TERMS + k] += (k == 1) ? roundTo(raw[c][k], 2) : raw[c][k];
        }
    }
    for (double& d : detail) {
        d /= getNumColleges();
    }
    return detail;
}

void ObjectiveBreakdown::print() {
    int n = getNumColleges();
    cout << left << setw(20) << "term";
    for (int c = 0; c < n; c++) {
        cout << setw(22) << fileNames[c];
    }
    if (n > 1) {
        cout << setw(22) << "mean";
    }
    cout << "\n" << setw(20) << "" ;
    for (int c = 0; c <= (n > 1 ? n : n - 1); c++) {
        cout << setw(11) << "raw" << setw(11) << "norm";
    }
    cout << "\n" << fixed;
    for (int k = 0; k < NUM_TERMS; k++) {
        cout << setw(20) << TERM_NAMES[k];
        for (int c = 0; c < n; c++) {
            cout << setprecision(2) << setw(11) << raw[c][k] << setprecision(4) << setw(11) << norm[c][k];
        }
        if (n > 1) {
            cout << setprecision(2) << setw(11) << getMeanRaw(k) << setprecision(4) << setw(11) << getMeanNorm(k);
        }
        cout << "\n";
    }
    cout << setw(20) << "F";
    for (int c = 0; c < n; c++) {
        cout << setw(11) << "" << setprecision(4) << setw(11) << values[c];
    }
    if (n > 1) {
        cout << setw(11) << "" << setprecision(4) << setw(11) << getValue();
    }
    cout << "\n";
    cout.unsetf(ios::fixed);
}
