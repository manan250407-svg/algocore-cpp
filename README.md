# AlgoCore: A Command-Line Data Toolkit

A C++ console app to store, sort and search student records.

## Build and run

```
g++ -Wall -Wextra -o toolkit main.cpp Student.cpp
./toolkit
```

On Windows, run `toolkit.exe`.

## Menu

1. Add a student
2. Show all
3. Sort by marks (highest first)
4. Search by name (partial, case-insensitive)
5. Quit

## File format

Records are saved in `students.txt` in the folder you run the program from.
One student per line: `name,roll,marks`

```
Asha Verma,12,88.5
```

Names cannot contain commas. The file is created on first run.
