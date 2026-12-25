#include "Tests.h"

#include <cstdio>
#include <fstream>
#include <iostream>
#include <vector>

#include "Algorithms.h"
#include "Import.h"
#include "Report.h"

// Small fixed data set used by the tests.
static std::vector<Student> sample() {
    return {{"Asha", 1, 60}, {"Ravi", 2, 90}, {"Neha", 3, 75}, {"Kabir", 4, 40}};
}

// Sorting must order marks from high to low.
static bool testSort() {
    auto list = sample();
    sortByMarks(list);
    return list[0].getMarks() == 90 && list[1].getMarks() == 75 &&
           list[2].getMarks() == 60 && list[3].getMarks() == 40;
}

// Binary search must agree with linear search, also for a missing value.
static bool testBinarySearch() {
    auto list = sample();
    sortByMarks(list);
    for (double m : {90.0, 75.0, 60.0, 40.0, 55.0}) {
        if (binarySearch(list, m, 0, list.size()) != linearSearch(list, m)) return false;
    }
    return true;
}

// Good rows load and bad rows are counted.
static bool testCsvImport() {
    const char* path = "test_import_tmp.csv";
    {
        std::ofstream out(path);
        out << "name,roll,marks\nAsha,1,60\nBad,x,50\nRavi,2,101\nNeha,1,70\nKabir,4,40\n";
    }
    std::vector<Student> list;
    const ImportResult r = importFromCSV(path, list);
    std::remove(path);
    return r.added == 2 && r.skipped == 3 && list.size() == 2;
}

// Report must match a manual calculation: (60+90+75+40)/4 = 66.25.
static bool testReport() {
    const Report r = buildReport(sample());
    return r.average == 66.25 && r.highest == 1 && r.lowest == 3 &&
           r.gradeA == 1 && r.gradeB == 1 && r.gradeC == 1 && r.gradeD == 1;
}

// Prints PASS or FAIL for one test.
static bool check(const char* name, bool ok) {
    std::cout << (ok ? "PASS  " : "FAIL  ") << name << '\n';
    return ok;
}

// Runs every test, even after a failure.
bool runTests() {
    bool ok = true;
    ok &= check("testSort", testSort());
    ok &= check("testBinarySearch", testBinarySearch());
    ok &= check("testCsvImport", testCsvImport());
    ok &= check("testReport", testReport());
    return ok;
}
