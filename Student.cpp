#include "Student.h"

#include <fstream>
#include <iostream>
#include <sstream>

Student::Student(const std::string& name, int roll, double marks)
    : name_(name), roll_(roll), marks_(marks) {}

const std::string& Student::getName() const { return name_; }
int Student::getRoll() const { return roll_; }
double Student::getMarks() const { return marks_; }

bool saveToFile(const std::string& path, const std::vector<Student>& students) {
    std::ofstream out(path);
    if (!out) return false;
    for (const auto& s : students) {
        out << s.getName() << ',' << s.getRoll() << ',' << s.getMarks() << '\n';
    }
    out.close();
    return !out.fail();
}

void loadFromFile(const std::string& path, std::vector<Student>& students) {
    students.clear();
    std::ifstream in(path);
    if (!in) {
        std::ofstream create(path);  // first run: make an empty file
        return;
    }
    std::string line;
    while (std::getline(in, line)) {
        std::istringstream ss(line);
        std::string name;
        int roll = 0;
        double marks = 0;
        char comma = 0;
        if (std::getline(ss, name, ',') && !name.empty() &&
            ss >> roll >> comma && comma == ',' && ss >> marks) {
            students.emplace_back(name, roll, marks);
        } else if (!line.empty()) {
            std::cout << "Skipped a bad line: " << line << "\n";
        }
    }
}
