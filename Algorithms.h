#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <cstddef>
#include <vector>

#include "Student.h"

// Sorts students from highest to lowest marks.
void sortByMarks(std::vector<Student>& students);

// Recursive binary search on a list sorted highest first. Returns position or -1.
int binarySearch(const std::vector<Student>& sorted, double marks,
                 std::size_t low, std::size_t high);

// Same answer as binarySearch, but checks one student at a time.
int linearSearch(const std::vector<Student>& sorted, double marks);

// Returns the position of the student with this roll, or -1.
int findByRoll(const std::vector<Student>& students, int roll);

#endif
