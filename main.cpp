// AlgoCore - Week 3: history list, binary search and error handling
#include <algorithm>
#include <cctype>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

#include "History.h"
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

// Returns the position of the student with this roll, or -1.
int findByRoll(const std::vector<Student>& students, int roll) {
    for (std::size_t i = 0; i < students.size(); ++i) {
        if (students[i].getRoll() == roll) return static_cast<int>(i);
    }
    return -1;
}

// Recursive binary search over students sorted by marks, highest first.
// Looks in [low, high) and returns the first position with these marks, or -1.
// Base case: the range is empty, so low is the only possible position.
// Recursive case: check the middle and search the half that can hold it.
int binarySearch(const std::vector<Student>& sorted, double marks,
                 std::size_t low, std::size_t high) {
    if (low >= high) {
        const bool found = low < sorted.size() && sorted[low].getMarks() == marks;
        return found ? static_cast<int>(low) : -1;
    }
    const std::size_t mid = low + (high - low) / 2;
    if (sorted[mid].getMarks() > marks) {
        return binarySearch(sorted, marks, mid + 1, high);
    }
    return binarySearch(sorted, marks, low, mid);
}

// Same answer as binarySearch, but checks one student at a time.
int linearSearch(const std::vector<Student>& sorted, double marks) {
    auto it = std::find_if(sorted.begin(), sorted.end(), [marks](const Student& s) {
        return s.getMarks() == marks;
    });
    return it == sorted.end() ? -1 : static_cast<int>(it - sorted.begin());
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

int main() {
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
                  << "9) Compare Search Times\n0) Quit\n";
        int choice = readInt("Choice: ");
        if (std::cin.eof()) break;

        switch (choice) {
            case 1: {
                const std::string name = readName();
                const int roll = readInt("Roll: ");
                const double marks = readDouble("Marks: ");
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
                const double marks = readDouble("Marks: ");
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
            case 0:
                save(students, canSave);
                std::cout << "Bye!\n";
                running = false;
                break;
            default:
                std::cout << "Please choose 0 to 9.\n";
        }
        if (std::cin.eof()) break;
    }
    return 0;
}
