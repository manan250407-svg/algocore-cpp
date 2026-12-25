// AlgoCore: a command-line student record toolkit.
#include <algorithm>
#include <cctype>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

#include "Algorithms.h"
#include "History.h"
#include "Import.h"
#include "Report.h"
#include "Student.h"
#include "Tests.h"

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

// Keeps asking until the roll number is positive.
int readRoll(const std::string& prompt) {
    int roll = readInt(prompt);
    while (roll <= 0 && !std::cin.eof()) {
        std::cout << "Roll must be positive.\n";
        roll = readInt(prompt);
    }
    return roll;
}

// Keeps asking until marks are between 0 and 100.
double readMarks(const std::string& prompt) {
    double marks = readDouble(prompt);
    while (!(marks >= 0 && marks <= 100) && !std::cin.eof()) {
        std::cout << "Marks must be from 0 to 100.\n";
        marks = readDouble(prompt);
    }
    return marks;
}

// Saves the list and shows a friendly message if it fails.
void save(const std::vector<Student>& students, bool canSave) {
    if (!canSave) {
        std::cout << "Not saved, so that the unread file is not overwritten.\n";
        return;
    }
    try {
        saveToFile(DATA_FILE, students);
    } catch (const std::runtime_error& e) {
        std::cout << "Sorry, could not save: " << e.what() << "\n";
    }
}

// Finds students with exact marks. Works on a copy so the list order is kept.
void searchByMarks(std::vector<Student> sorted, double marks) {
    sortByMarks(sorted);
    const int pos = binarySearch(sorted, marks, 0, sorted.size());
    std::cout << "Matches linear search: "
              << (pos == linearSearch(sorted, marks) ? "yes" : "no") << "\n";
    if (pos < 0) {
        std::cout << "No student found.\n";
        return;
    }
    printHeader();
    for (std::size_t i = pos; i < sorted.size() && sorted[i].getMarks() == marks; ++i) {
        printRow(sorted[i]);
    }
}

// Times both searches on 100 generated students. Real data is not touched.
void compareSearchTimes() {
    std::vector<Student> data;
    for (int i = 0; i < 100; ++i) data.emplace_back("Student", i, 100 - i);
    const int repeats = 100000;

    // volatile stops the compiler from skipping the loops
    volatile long long check = 0;
    auto timeIt = [&](auto search) {
        const auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < repeats; ++i) check = check + search(100 - i % 100);
        const std::chrono::duration<double, std::milli> ms =
            std::chrono::steady_clock::now() - start;
        return ms.count();
    };

    const double binary = timeIt([&](double m) {
        return binarySearch(data, m, 0, data.size());
    });
    const double linear = timeIt([&](double m) { return linearSearch(data, m); });

    std::cout << std::fixed << std::setprecision(2) << repeats
              << " searches on 100 students\n"
              << "Binary search: " << binary << " ms\n"
              << "Linear search: " << linear << " ms\n";
}

// Imports a CSV file, prints the summary and saves the new records.
void importStudents(std::vector<Student>& students, History& history, bool canSave) {
    std::string path;
    std::cout << "CSV file path: ";
    if (!std::getline(std::cin, path)) return;
    try {
        std::cout << "Importing...\n";
        const ImportResult result = importFromCSV(path, students);
        for (const auto& error : result.errors) std::cout << "Skipped " << error << "\n";
        std::cout << "Imported: " << result.added << ", skipped: " << result.skipped << "\n";
        if (result.added > 0) {
            history.add("Imported " + std::to_string(result.added) + " students from " + path);
            save(students, canSave);
        }
    } catch (const std::runtime_error& e) {
        std::cout << "Sorry, could not import: " << e.what() << "\n";
    }
}

// Shows the report and can also write it to report.txt.
void generateReport(const std::vector<Student>& students) {
    const std::string report = formatReport(students);
    std::cout << report;
    if (students.empty()) return;
    std::string answer;
    std::cout << "Save to report.txt? (y/n): ";
    std::getline(std::cin, answer);
    if (answer != "y" && answer != "Y") return;
    std::ofstream out("report.txt");
    out << report;
    out.close();
    std::cout << (out.fail() ? "Could not write report.txt\n" : "Saved report.txt\n");
}

// Runs the tests with --test, otherwise shows the menu until the user quits.
int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--test") {
        try {
            return runTests() ? 0 : 1;
        } catch (const std::runtime_error& e) {
            std::cout << "FAIL  " << e.what() << "\n";
            return 1;
        }
    }

    std::vector<Student> students;
    History history;
    bool canSave = true;
    try {
        loadFromFile(DATA_FILE, students);
    } catch (const std::runtime_error& e) {
        std::cout << "Sorry, could not load your data: " << e.what() << "\n";
        canSave = false;
    }
    bool running = true;

    while (running) {
        std::cout << "\n=== AlgoCore ===\n"
                  << "1) Add\n2) Show All\n3) Sort by Marks\n4) Search by Name\n"
                  << "5) Edit\n6) Delete\n7) Search by Marks\n8) Show History\n"
                  << "9) Compare Search Times\n10) Import CSV\n11) Generate Report\n0) Quit\n";
        int choice = readInt("Choice: ");
        if (std::cin.eof()) break;

        switch (choice) {
            case 1: {
                const std::string name = readName();
                const int roll = readRoll("Roll: ");
                const double marks = readMarks("Marks: ");
                if (std::cin.eof()) break;
                if (findByRoll(students, roll) >= 0) {
                    std::cout << "That roll number already exists.\n";
                    break;
                }
                students.emplace_back(name, roll, marks);
                history.add("Added " + name + " (roll " + std::to_string(roll) + ")");
                std::cout << "Student added.\n";
                save(students, canSave);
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
            case 5: {
                const int roll = readInt("Roll to edit: ");
                const int pos = findByRoll(students, roll);
                if (pos < 0) {
                    std::cout << "No student found.\n";
                    break;
                }
                const std::string name = readName();
                const double marks = readMarks("Marks: ");
                if (std::cin.eof()) break;
                students[pos].setName(name);
                students[pos].setMarks(marks);
                history.add("Edited " + name + " (roll " + std::to_string(roll) + ")");
                std::cout << "Student updated.\n";
                save(students, canSave);
                break;
            }
            case 6: {
                const int roll = readInt("Roll to delete: ");
                const int pos = findByRoll(students, roll);
                if (pos < 0) {
                    std::cout << "No student found.\n";
                    break;
                }
                const std::string name = students[pos].getName();
                students.erase(students.begin() + pos);
                history.add("Deleted " + name + " (roll " + std::to_string(roll) + ")");
                std::cout << "Student deleted.\n";
                save(students, canSave);
                break;
            }
            case 7: {
                const double marks = readDouble("Marks to find: ");
                if (!std::cin.eof()) searchByMarks(students, marks);
                break;
            }
            case 8:
                history.print();
                break;
            case 9:
                compareSearchTimes();
                break;
            case 10:
                importStudents(students, history, canSave);
                break;
            case 11:
                generateReport(students);
                break;
            case 0:
                save(students, canSave);
                std::cout << "Bye!\n";
                running = false;
                break;
            default:
                std::cout << "Please choose 0 to 11.\n";
        }
        if (std::cin.eof()) break;
    }
    return 0;
}
