// AlgoCore - Week 1: Student records with a console menu
#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include <vector>

struct Student {
    std::string name;
    int roll;
    double marks;
};

// Adds a new student to the list.
void addStudent(std::vector<Student>& students, const Student& s) {
    students.push_back(s);
}

// Prints all students in a neat table.
void printAll(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No students yet.\n";
        return;
    }
    std::cout << std::left << std::setw(20) << "Name"
              << std::setw(10) << "Roll"
              << std::setw(10) << "Marks" << "\n";
    std::cout << std::string(40, '-') << "\n";
    for (const auto& s : students) {
        std::cout << std::left << std::setw(20) << s.name
                  << std::setw(10) << s.roll
                  << std::fixed << std::setprecision(2) << s.marks << "\n";
    }
}

// Clears a failed cin state and throws away the bad line.
void recoverInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Keeps asking until the user enters a valid int.
int readInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        if (std::cin.eof()) return 0;
        std::cout << "Invalid input, please enter a whole number.\n";
        recoverInput();
    }
}

// Keeps asking until the user enters a valid number.
double readDouble(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        if (std::cin.eof()) return 0;
        std::cout << "Invalid input, please enter a number.\n";
        recoverInput();
    }
}

int main() {
    std::vector<Student> students;
    bool running = true;

    while (running) {
        std::cout << "\n=== AlgoCore ===\n"
                  << "1) Add\n2) Show All\n3) Quit\n";
        int choice = readInt("Choice: ");

        switch (choice) {
            case 1: {
                Student s;
                std::cout << "Name: ";
                std::getline(std::cin, s.name);
                s.roll = readInt("Roll: ");
                s.marks = readDouble("Marks: ");
                addStudent(students, s);
                std::cout << "Student added.\n";
                break;
            }
            case 2:
                printAll(students);
                break;
            case 3:
                std::cout << "Bye!\n";
                running = false;
                break;
            default:
                std::cout << "Please choose 1, 2 or 3.\n";
        }
        if (std::cin.eof()) break;
    }
    return 0;
}
