# Student Record Management System
A menu-driven C program that stores and manages student records in a CSV file.

## Features
- Add a student with a unique ID
- List all saved records
- Search by student ID
- Update a student's name and marks
- Delete a record
- Persist records in `students.csv`

## Compile
With GCC:

```bash
gcc -std=c11 -Wall -Wextra -pedantic student_records.c -o student_records
```

## Run
On macOS/Linux:

```bash
./student_records
```

On Windows (MinGW):

```bash
student_records.exe
```

The CSV file is created in the current working directory. This is a learning project; it is intended for small local datasets, not production student records.
