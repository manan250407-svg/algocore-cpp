#ifndef IMPORT_H
#define IMPORT_H

#include <string>
#include <vector>

#include "Student.h"

// Summary of one CSV import.
struct ImportResult {
    int added = 0;
    int skipped = 0;
    std::vector<std::string> errors;
};

// Adds valid "name,roll,marks" rows to the list and reports the bad ones.
// Throws std::runtime_error if the file cannot be opened or read.
ImportResult importFromCSV(const std::string& path, std::vector<Student>& students);

#endif
