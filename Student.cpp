#include "Student.h"

#include <cerrno>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

// Constructor, getters and setters.
Student::Student(const std::string& name, int roll, double marks)
    : name_(name), roll_(roll), marks_(marks) {}

const std::string& Student::getName() const { return name_; }
int Student::getRoll() const { return roll_; }
double Student::getMarks() const { return marks_; }
void Student::setName(const std::string& name) { name_ = name; }
void Student::setMarks(double marks) { marks_ = marks; }

// Writes one comma-separated line per student.
void saveToFile(const std::string& path, const std::vector<Student>& students) {
    std::ofstream out(path);
    if (!out) throw std::runtime_error("cannot open " + path + " for writing");
    for (const auto& s : students) {
        out << s.getName() << ',' << s.getRoll() << ',' << s.getMarks() << '\n';
    }
    out.close();
    if (out.fail()) throw std::runtime_error("writing to " + path + " failed");
}

// Reads the saved file back into the list.
void loadFromFile(const std::string& path, std::vector<Student>& students) {
    students.clear();
    errno = 0;
    std::ifstream in(path);
    if (!in) {
        if (errno != ENOENT) throw std::runtime_error("cannot open " + path);
        saveToFile(path, students);  // first run: make an empty file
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
    if (in.bad()) throw std::runtime_error("reading " + path + " failed");
}
