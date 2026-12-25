#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <vector>

// One student record.
class Student {
public:
    Student(const std::string& name, int roll, double marks);

    const std::string& getName() const;
    int getRoll() const;
    double getMarks() const;
    void setName(const std::string& name);
    void setMarks(double marks);

private:
    std::string name_;
    int roll_;
    double marks_;
};

// Writes one "name,roll,marks" line per student. Throws std::runtime_error on failure.
void saveToFile(const std::string& path, const std::vector<Student>& students);

// Rebuilds the list from the file, creating the file if it is missing.
// Throws std::runtime_error if the file cannot be opened or read.
void loadFromFile(const std::string& path, std::vector<Student>& students);

#endif
