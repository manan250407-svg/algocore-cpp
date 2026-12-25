#ifndef REPORT_H
#define REPORT_H

#include <cstddef>
#include <string>
#include <vector>

#include "Student.h"

// Summary statistics of a class.
struct Report {
    double average = 0;
    std::size_t highest = 0;  // position of the top scorer
    std::size_t lowest = 0;   // position of the lowest scorer
    int gradeA = 0, gradeB = 0, gradeC = 0, gradeD = 0;
};

// Calculates the statistics. The list must not be empty.
Report buildReport(const std::vector<Student>& students);

// Returns the report as printable text.
std::string formatReport(const std::vector<Student>& students);

#endif
