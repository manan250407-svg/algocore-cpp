#include "Import.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

#include "Algorithms.h"

// True if the text is exactly one value of the wanted type.
template <typename T>
static bool parseValue(const std::string& text, T& value) {
    std::istringstream in(text);
    return (in >> value) && (in >> std::ws).eof();
}

// Splits each line on commas and keeps only the valid rows.
ImportResult importFromCSV(const std::string& path, std::vector<Student>& students) {
    std::ifstream in(path);
    if (!in) throw std::runtime_error("cannot open " + path);

    ImportResult result;
    std::string line;
    int lineNo = 0;
    while (std::getline(in, line)) {
        ++lineNo;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || (lineNo == 1 && line == "name,roll,marks")) continue;

        std::stringstream ss(line);
        std::vector<std::string> fields;
        std::string field;
        while (std::getline(ss, field, ',')) fields.push_back(field);

        int roll = 0;
        double marks = 0;
        std::string reason;
        if (fields.size() != 3 || line.back() == ',') reason = "need 3 fields";
        else if (fields[0].find_first_not_of(" \t") == std::string::npos) reason = "empty name";
        else if (!parseValue(fields[1], roll) || roll <= 0) reason = "bad roll";
        else if (!parseValue(fields[2], marks) || marks < 0 || marks > 100) reason = "bad marks";
        else if (findByRoll(students, roll) >= 0) reason = "duplicate roll";

        if (reason.empty()) {
            students.emplace_back(fields[0], roll, marks);
            ++result.added;
        } else {
            ++result.skipped;
            result.errors.push_back("line " + std::to_string(lineNo) + ": " + reason);
        }
    }
    if (in.bad()) throw std::runtime_error("reading " + path + " failed");
    return result;
}
