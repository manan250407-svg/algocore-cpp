# AlgoCore: A Command-Line Data Toolkit

A C++ console app to store, edit, sort and search student records.

## Build and run

```
g++ -std=c++17 -Wall -Wextra -o toolkit main.cpp Student.cpp History.cpp
./toolkit
```

On Windows, run `toolkit.exe`.

## Menu

1. Add a student
2. Show all
3. Sort by marks (highest first)
4. Search by name (partial, case-insensitive)
5. Edit (by roll number)
6. Delete (by roll number)
7. Search by exact marks (binary search)
8. Show history
9. Compare search times
0. Quit

## File format

Records are saved in `students.txt` in the folder you run the program from.
One student per line: `name,roll,marks`

```
Asha Verma,12,88.5
```

Names cannot contain commas. The file is created on first run.

## Action history

Every add, edit and delete is logged with a timestamp in a hand-built singly linked list. Each node owns the next one through `std::unique_ptr`, so memory is freed automatically. A tail pointer lets new entries be added at the end without walking the list. The history lasts only while the program is running.

## Why binary search needs sorted data

Binary search looks at the middle record and throws away half of the list. That is only safe if the list is sorted, because then we know which half the value can be in. The search therefore sorts a copy by marks first.

## Binary vs linear search

Sample run: 100,000 searches on 100 generated students.

| Search | Time |
|---|---|
| Binary, O(log n) | about 11 ms |
| Linear, O(n) | about 59 ms |

Binary search was about 7 times faster. Timings differ between computers, and the gap grows as the list gets bigger. Sorting has its own cost, so binary search pays off when the same sorted data is searched many times.

## Errors

If `students.txt` cannot be read or written, the program prints a message and keeps running.
