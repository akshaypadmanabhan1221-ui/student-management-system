# Student Management System (C++)

A console-based Student Management System built in C++ that manages student records using file handling and a menu-driven interface. Developed as Task 1 of the Thiranex C++ internship.

## Features

- Add new student records
- Display all records (paginated, 5 at a time)
- Modify an existing record
- Search a student by roll number
- Delete a record, with a confirmation prompt
- Persistent storage in a text file, so data is kept between runs
- Input validation for email, roll number and contact number
- Duplicate roll number detection

## Concepts Used

- Classes and member functions (OOP)
- File handling with `fstream`
- Regular expressions for validation
- Vectors and string manipulation
- Menu-driven program flow

## How It Works

Each student is stored as one line in `studentRecord.txt`, with the fields separated by `|||`:

```
Name|||RollNo|||Course|||Email|||Contact|||Address
```

When a record is modified or deleted, the updated data is written to a temporary file first and then replaces the original, so the data file is not corrupted if something fails.

## Validation Rules

| Field | Rule |
|---|---|
| Roll No. | 3-20 letters or digits, must be unique |
| Email | Must be in a valid format, like `name@example.com` |
| Contact No. | Exactly 10 digits |
| All text fields | Cannot be empty or contain the `\|` character |

## How to Run

```bash
g++ -std=c++17 student_simple.cpp -o student
./student
```

On Windows:

```bash
g++ -std=c++17 student_simple.cpp -o student.exe
student.exe
```

## Menu

```
1. Enter New Record
2. Display Record
3. Modify Record
4. Search Record
5. Delete Record
6. Exit
```

## Sample Record

```
Amit Kumar|||CS101|||BTech|||amit@mail.com|||9876543210|||Chennai
```

## Author

Akshay.P  
Thiranex C++ Internship
