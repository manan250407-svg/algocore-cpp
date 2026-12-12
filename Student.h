#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <vector>

class Student {
public:
    Student(const std::string& name, int roll, double marks);

    const std::string& getName() const;
    int getRoll() const;
    double getMarks() const;

private:
    std::string name_;
    int roll_;
    double marks_;
};

// Writes one "name,roll,marks" line per student. Returns false on failure.
bool saveToFile(const std::string& path, const std::vector<Student>& students);

// Rebuilds the list from the file, creating the file if it is missing.
void loadFromFile(const std::string& path, std::vector<Student>& students);

#endif
