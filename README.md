# College Management System

A modular **College Management System** developed using **C and MySQL**
to organize core college records, including students, courses,
departments, and employees.

> **Project status:** Initial project design / implementation in
> progress. The modules and data fields below are based on the current
> project design. Update this README as features are implemented and
> tested.

------------------------------------------------------------------------

## Table of Contents

-   [Overview](#overview)
-   [Objectives](#objectives)
-   [Proposed Modules](#proposed-modules)
-   [Data Model](#data-model)
-   [Technology Stack](#technology-stack)
-   [Project Structure](#project-structure)
-   [Getting Started](#getting-started)
-   [Configuration](#configuration)
-   [Build and Run](#build-and-run)
-   [Testing](#testing)
-   [Team](#team)
-   [Responsibilities](#responsibilities)
-   [Future Enhancements](#future-enhancements)
-   [Contributing](#contributing)
-   [License](#license)
-   [Contact](#contact)

------------------------------------------------------------------------

## Overview

The College Management System is intended to provide a centralized way
to manage important college information. The proposed design separates
the application into modules so that student, course, department, and
employee records can be maintained independently while being connected
through a main management module.

The application is planned in **C**, with **MySQL** used for persistent
data storage.

## Objectives

-   Organize student information in a structured way.
-   Maintain course details and course-credit information.
-   Store department and Head of Department (HOD) details.
-   Maintain employee information and department associations.
-   Connect the application to a MySQL database.
-   Keep the code modular so that the project can be extended and
    maintained.

## Proposed Modules

### 1. Student Management

Designed to maintain student records.

  Field          Description
  -------------- ------------------------------
  `student_id`   Unique student identifier
  `name`         Student name
  `age`          Student age
  `email`        Student email address
  `course_id`    Associated course identifier
  `branch`       Student branch / programme
  `year`         Current academic year

### 2. Course Management

Designed to maintain course information.

  Field             Description
  ----------------- --------------------------
  `course_id`       Unique course identifier
  `course_name`     Course name
  `course_credit`   Course credit value

### 3. Department Management

Designed to maintain department information.

  Field         Description
  ------------- --------------------------------
  `dept_id`     Unique department identifier
  `dept_name`   Department name
  `hod_id`      Head of Department identifier
  `contact`     Department contact information

### 4. Employee Management

Designed to maintain employee information.

  Field           Description
  --------------- ----------------------------------
  `emp_id`        Unique employee identifier
  `emp_name`      Employee name
  `age`           Employee age
  `salary`        Employee salary
  `contact`       Contact number / details
  `address`       Employee address
  `email`         Employee email address
  `dept_id`       Associated department identifier
  `designation`   Employee designation

### 5. Main Management Module

The main management module is the central entry point intended to
connect and coordinate the following modules:

-   Student Management
-   Course Management
-   Department Management
-   Employee Management

### 6. Documentation and Testing

Documentation and testing are included as project activities. Test
cases, test results, and module documentation should be added as
development progresses.

------------------------------------------------------------------------

## Data Model

The following is a **conceptual relationship outline**, based on the
current design. Confirm the exact database relationships and constraints
when creating the MySQL schema.

-   A student record contains a `course_id` to identify its associated
    course.
-   An employee record contains a `dept_id` to identify its associated
    department.
-   The main management module coordinates the student, course,
    department, and employee modules.

Suggested database constraints to consider during implementation:

-   Use primary keys for `student_id`, `course_id`, `dept_id`, and
    `emp_id`.
-   Use a foreign key from the student table's `course_id` to the course
    table.
-   Use a foreign key from the employee table's `dept_id` to the
    department table.
-   Add suitable validation for required fields, email addresses,
    contact details, and numeric values.

> These constraints are recommendations for implementation; verify them
> against the final database design.

## Technology Stack

  Technology                Purpose
  ------------------------- --------------------------------------
  C                         Application programming language
  MySQL                     Relational database
  MySQL Connector / C API   Planned database connectivity from C
  GCC / MinGW               C compiler
  Visual Studio Code        Development environment
  Git and GitHub            Version control and collaboration

Adjust this list if your actual compiler, connector, or development
tools differ.

## Project Structure

The following is a suggested modular structure. Change file and folder
names to match the actual repository.

``` text
college-management-system/
│
├── src/
│   ├── main.c
│   ├── student.c
│   ├── course.c
│   ├── department.c
│   ├── employee.c
│   └── database.c
│
├── include/
│   ├── student.h
│   ├── course.h
│   ├── department.h
│   ├── employee.h
│   └── database.h
│
├── database/
│   ├── schema.sql
│   └── sample_data.sql
│
├── docs/
│   ├── database-design.md
│   └── test-cases.md
│
├── tests/
│   └── README.md
│
├── .gitignore
└── README.md
```

## Getting Started

### Prerequisites

Install the following before building the project:

1.  A C compiler such as GCC.
2.  MySQL Server.
3.  MySQL development headers and the MySQL C client library / connector
    required by your environment.
4.  Visual Studio Code (or another C development environment).
5.  Git.

### Clone the Repository

Replace the placeholder with the repository URL after creating it on
GitHub.

``` bash
git clone <YOUR_REPOSITORY_URL>
cd college-management-system
```

## Configuration

Before running the application:

1.  Start your MySQL server.
2.  Create the project database.
3.  Execute the SQL schema file after it has been added.
4.  Configure the database connection in the project configuration used
    by your implementation.
5.  Build the application with the appropriate MySQL include and library
    paths for your operating system.

**Security note:** Do not commit database passwords, API keys, or other
secrets. Keep credentials in a local configuration file or environment
variables, and add that file to `.gitignore`.

Example database settings to fill in locally:

  Setting    Value
  ---------- ----------------------------
  Host       `<YOUR_DATABASE_HOST>`
  Port       `<YOUR_DATABASE_PORT>`
  Database   `<YOUR_DATABASE_NAME>`
  Username   `<YOUR_DATABASE_USERNAME>`
  Password   `<YOUR_DATABASE_PASSWORD>`

## Build and Run

The exact build command depends on your source-file names and MySQL
connector installation.

For a simple C program that does not yet use MySQL:

``` bash
gcc src/main.c -o college-management
```

Run on Windows PowerShell:

``` powershell
.\college-management.exe
```

Run on Linux / macOS:

``` bash
./college-management
```

When MySQL connectivity is added, update the build command with the
correct MySQL include and linker flags for your installed connector. Do
not use the simple command above as the final database-connected build
command unless all required source files and libraries are included.

## Testing

Test each module independently and then test the integration through the
main management module.

Suggested test areas:

-   Add, view, update, and delete student records.
-   Add, view, update, and delete course records.
-   Add, view, update, and delete department records.
-   Add, view, update, and delete employee records.
-   Verify student-to-course and employee-to-department references.
-   Check invalid input, missing values, duplicate identifiers, and
    database connection failures.
-   Confirm that records remain available after the application is
    restarted.

Record completed test cases and actual results in `docs/test-cases.md`.
Do not mark a test as passed until it has been run.

------------------------------------------------------------------------

## Team

Replace or complete the placeholders below with confirmed contributor
details.

  ----------------------------------------------------------------------------------------------
  Name              Role              GitHub                   Email
  ----------------- ----------------- ------------------------ ---------------------------------
  Harsh Kokare      Main Management   `BlizzHBK`               `Harshkokare2007@gmail.com`
                    (*Team Leader*)                              

  Harsh Jaiswal     Course Management `Harshjaiswal2006`       `harshgulabchand2006@gmail.com`

  Abhijit Jadhav    Employee          `Abhi123-2!`             `jadhavabhi978@gmail.com`
                    Management                                 

  Parth Raut        Department        `<GITHUB_PROFILE_URL>`   `<EMAIL_ADDRESS>`
                    Management                                 

  Dhananjay Gupta   Documentation and `gdhananjay561-gupta`    `gdhananjay561@gmail.com`
                    Testing                                    

  Pankaj Kumhar     Student           `kumhaarpankaj52-hub`    `kumharpankaj52@gmail.com`
                    Management                                 
  ----------------------------------------------------------------------------------------------

> Verify all GitHub usernames, email addresses, and role assignments
> with the contributors before publishing.

## Responsibilities

  Contributor       Responsibility
  ----------------- ------------------------------------------------
  Harsh Kokare      Main Management (Team Leader)
  Harsh Jaiswal     Course Management
  Abhijit Jadhav    Employee Management
  Parth Raut        Department Management
  Pankaj Kumhar     Student Management
  Dhananjay Gupta   Documentation, Testing, and README Maintenance

Possible responsibility areas include module development, MySQL database
design, C--MySQL connectivity, testing, documentation, and GitHub
repository maintenance. Assign these only after the team agrees.

## Future Enhancements

Possible improvements, subject to project scope:

-   Role-based login and access control.
-   Search, filtering, and report generation.
-   Attendance management.
-   Examination and result management.
-   Fee management.
-   Data backup and restore.
-   Input validation and audit logs.

## Contributing

Contributions from project team members are welcome.

1.  Create a branch for your task.
2.  Make focused changes.
3.  Test the affected module.
4.  Commit your changes with a clear message.
5.  Open a pull request for review.

Follow the team's agreed coding style and avoid committing generated
executable files, local credentials, or temporary build artifacts.

## License

License: `<CHOOSE_A_LICENSE>`

Add a `LICENSE` file to the repository once the project team has
selected a license. Do not claim a license until it has been chosen.

## Contact

For project-related questions or collaboration:

-   **Project:** College Management System
-   **Maintainer:** Dhananjay Gupta
-   **GitHub:** `gdhananjay561-gupta`
-   **Email:** `gdhananjay561@gmail.com`

------------------------------------------------------------------------

**Note:** This README describes the proposed design from the project
planning notes. Update the project status, implemented features, setup
commands, database schema, screenshots, and test results as the actual
implementation is completed.
