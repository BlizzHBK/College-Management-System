DROP DATABASE IF EXISTS college;
CREATE DATABASE college;
USE college;

CREATE TABLE department (
    id INT PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    hod VARCHAR(50),
    contact VARCHAR(10)
);

CREATE TABLE employee (
    id INT PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    dept_id INT,
    address VARCHAR(100),
    post VARCHAR(30),
    age INT,
    salary INT,
    phone VARCHAR(10),
    FOREIGN KEY (dept_id) REFERENCES department(id)
);

CREATE TABLE course (
    id INT PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    code VARCHAR(10),
    credits INT,
    teacher_id INT,
    dept_id INT,
    FOREIGN KEY (teacher_id) REFERENCES employee(id),
    FOREIGN KEY (dept_id) REFERENCES department(id)
);

CREATE TABLE student (
    id INT PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    age INT,
    gender VARCHAR(10),
    contact VARCHAR(10),
    email VARCHAR(50),
    course_id INT,
    address VARCHAR(100),
    FOREIGN KEY (course_id) REFERENCES course(id)
);

-- the user the C program logs in with
CREATE USER IF NOT EXISTS 'collegeuser'@'localhost' IDENTIFIED BY 'college123';
CREATE USER IF NOT EXISTS 'collegeuser'@'127.0.0.1' IDENTIFIED BY 'college123';
GRANT ALL PRIVILEGES ON college.* TO 'collegeuser'@'localhost';
GRANT ALL PRIVILEGES ON college.* TO 'collegeuser'@'127.0.0.1';
FLUSH PRIVILEGES;
