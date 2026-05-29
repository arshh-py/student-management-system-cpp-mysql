# Student Management System (C++ + MySQL)

A console-based Student Management System developed using C++ and MySQL.

## Features

* User Login Authentication
* Add Student
* View All Students
* Search Student
* Update Student Marks
* Delete Student
* Menu Driven Interface

## Technologies Used

* C++
* MySQL
* MySQL Connector/C API

## Database Setup

```sql
CREATE DATABASE student_management;

USE student_management;

CREATE TABLE students(
    student_id INT PRIMARY KEY,
    name VARCHAR(100),
    course VARCHAR(100),
    marks FLOAT
);

CREATE TABLE users(
    username VARCHAR(50),
    password VARCHAR(50)
);
```

## How to Run

1. Open the project in VS Code
2. Connect MySQL
3. Compile the C++ file
4. Run the program

## Author

ARSH KUMAR SETHI
