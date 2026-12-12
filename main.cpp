// AlgoCore - Week 2: classes, file saving, sorting and search
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

#include "Student.h"

const std::string DATA_FILE = "students.txt";

// Prints the table heading.
void printHeader() {
    std::cout << std::left << std::setw(20) << "Name"
              << std::setw(10) << "Roll"
              << std::setw(10) << "Marks" << "\n";
    std::cout << std::string(40, '-') << "\n";
}

// Prints one student as a table row.
void printRow(const Student& s) {
    std::cout << std::left << std::setw(20) << s.getName()
              << std::setw(10) << s.getRoll()
              << std::fixed << std::setprecision(2) << s.getMarks() << "\n";
}

// Prints all students in a neat table.
void printAll(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No students yet.\n";
        return;
    }
    printHeader();
    for (const auto& s : students) printRow(s);
}

// Returns a lowercase copy, used for case-insensitive search.
std::string toLower(std::string text) {
    for (char& c : text) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return text;
}

// Sorts students from highest to lowest marks.
void sortByMarks(std::vector<Student>& students) {
    std::sort(students.begin(), students.end(),
              [](const Student& a, const Student& b) {
                  return a.getMarks() > b.getMarks();
              });
}

// Prints every student whose name contains the query, ignoring case.
void searchByName(const std::vector<Student>& students, const std::string& query) {
    const std::string needle = toLower(query);
    if (needle.empty()) {
        std::cout << "Please type a name to search.\n";
        return;
    }
    auto matches = [&needle](const Student& s) {
        return toLower(s.getName()).find(needle) != std::string::npos;
    };
    auto it = std::find_if(students.begin(), students.end(), matches);
    if (it == students.end()) {
        std::cout << "No student found.\n";
        return;
    }
    printHeader();
    while (it != students.end()) {
        printRow(*it);
        it = std::find_if(it + 1, students.end(), matches);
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

// Asks for a name that is not empty and has no comma (comma splits the file).
std::string readName() {
    std::string name;
    while (true) {
        std::cout << "Name: ";
        if (!std::getline(std::cin, name)) return "";
        if (!name.empty() && name.find(',') == std::string::npos) return name;
        std::cout << "Name cannot be empty or contain a comma.\n";
    }
}

// Saves the list and reports a problem if it fails.
void save(const std::vector<Student>& students) {
    if (!saveToFile(DATA_FILE, students)) {
        std::cout << "Warning: could not save to " << DATA_FILE << "\n";
    }
}

int main() {
    std::vector<Student> students;
    loadFromFile(DATA_FILE, students);
    bool running = true;

    while (running) {
        std::cout << "\n=== AlgoCore ===\n"
                  << "1) Add\n2) Show All\n3) Sort by Marks\n"
                  << "4) Search by Name\n5) Quit\n";
        int choice = readInt("Choice: ");
        if (std::cin.eof()) break;

        switch (choice) {
            case 1: {
                const std::string name = readName();
                const int roll = readInt("Roll: ");
                const double marks = readDouble("Marks: ");
                if (std::cin.eof()) break;
                students.emplace_back(name, roll, marks);
                save(students);
                std::cout << "Student added.\n";
                break;
            }
            case 2:
                printAll(students);
                break;
            case 3:
                sortByMarks(students);
                printAll(students);
                break;
            case 4: {
                std::string query;
                std::cout << "Search name: ";
                std::getline(std::cin, query);
                searchByName(students, query);
                break;
            }
            case 5:
                save(students);
                std::cout << "Bye!\n";
                running = false;
                break;
            default:
                std::cout << "Please choose 1 to 5.\n";
        }
        if (std::cin.eof()) break;
    }
    return 0;
}
