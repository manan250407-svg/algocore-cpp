#include "Algorithms.h"

#include <algorithm>

// Sorts students from highest to lowest marks.
void sortByMarks(std::vector<Student>& students) {
    std::sort(students.begin(), students.end(),
              [](const Student& a, const Student& b) {
                  return a.getMarks() > b.getMarks();
              });
}

// Looks in [low, high) for the first position with these marks.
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

// Checks one student at a time.
int linearSearch(const std::vector<Student>& sorted, double marks) {
    auto it = std::find_if(sorted.begin(), sorted.end(), [marks](const Student& s) {
        return s.getMarks() == marks;
    });
    return it == sorted.end() ? -1 : static_cast<int>(it - sorted.begin());
}

// Walks the list until the roll number matches.
int findByRoll(const std::vector<Student>& students, int roll) {
    for (std::size_t i = 0; i < students.size(); ++i) {
        if (students[i].getRoll() == roll) return static_cast<int>(i);
    }
    return -1;
}
