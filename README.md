# AlgoCore: A Command-Line Data Toolkit (Week 1)

A small C++ console tool that stores student records in memory using a `struct` and `std::vector`.

## Build

```
g++ -Wall -Wextra -o toolkit main.cpp
```

(Needs g++ - on Windows use MinGW or WSL.)

## Run

```
./toolkit        # Linux / Mac / WSL
toolkit.exe      # Windows
```

## Menu

1. Add - enter name, roll and marks
2. Show All - prints every student in a table
3. Quit - exits cleanly

Typing letters where a number is expected will not crash the program; it just asks again.
