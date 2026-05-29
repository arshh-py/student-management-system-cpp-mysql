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

INSERT INTO users VALUES ('admin','1234');