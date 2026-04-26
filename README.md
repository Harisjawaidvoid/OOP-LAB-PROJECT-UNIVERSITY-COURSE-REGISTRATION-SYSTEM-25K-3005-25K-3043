# University Course Registration System

## OOP Lab Project | 2nd Semester | Spring 2026
### FAST NUCES Karachi

---

## Group Members

| Name | Student ID |
|------|------------|
| Haris Jawaid | 25K-3005 |
| Zayan Kamran | 25K-3043 |

---

## Project Description

This is our OOP lab project. We made a University Course Registration System for Fast NUCES in C++. The basic idea is that students can register for courses and drop them, instructors can see their classes and give grades, and the admin can manage everything. We also added file handling so the data doesnt get lost when you close the program.

We tried to use as many OOP concepts as we could like inheritance, polymorphism, encapsulation etc. The project has around 2500 lines of code spread across multiple files.

---

## Use Cases

**1. Student Enrolling in a Course**
A student logs in and can see all the available courses. They can enroll in any course they want but the system checks a few things first. It checks if they have cleared the prerequisite courses, if their fee is cleared, if adding the course will exceed 18 credits, and if the class timing clashes with another course they already have. If everything is fine then they get enrolled, otherwise it shows an error message.

**2. Student Dropping a Course**
If a student doesnt want to continue a course they can drop it. The system removes it from their enrolled list and frees up a seat in that course. Their timetable also gets updated automatically.

**3. Viewing Timetable and Transcript**
Students can check their weekly schedule which shows what days and times each of their classes are and which room. They can also view their transcript which shows all the courses they completed, the grade they got, and their CGPA. The CGPA is calculated automatically.

**4. Instructor Grading Students**
An instructor can log in and see which courses they are teaching. They can open any course, see the list of students enrolled in it, and give each student a grade from A to F. Once a grade is given the student's CGPA updates on its own.

**5. Admin Adding and Managing Courses**
The admin has full control. They can add new courses to the system, remove old ones, and assign which instructor will teach which course. They can also add new students and instructors to the database.

**6. Admin Managing Fee Status**
The admin can see which students have not paid their fee. Those students are blocked from registering for courses. The admin can mark their fee as cleared once they pay.

**7. Generating Reports**
The admin can generate different reports like which courses are full, top 10 students by CGPA, how many courses each instructor is teaching, and the total enrollment per department.

---

## OOP Concepts We Used

- **Inheritance** - We made a base class called User and then Student, Instructor, and Admin all inherit from it. This way we dont repeat common things like name, email, password in every class.

- **Abstraction** - The User class has pure virtual functions like displayInfo() and displayMenu() which means every class that inherits from it HAS to implement these functions itself.

- **Polymorphism** - Because of the virtual functions, when we call displayMenu() it shows a different menu depending on whether the user is a student, instructor, or admin.

- **Encapsulation** - All the data in every class is private. You can only access or change it through getter and setter functions.

- **Composition** - The Student class contains a Timetable object inside it. So every student has their own timetable.

- **Operator Overloading** - We overloaded the == operator to compare users and courses, the << operator to print objects, and the + operator on Timetable to merge two schedules.

- **File Handling** - We have a FileManager class that saves and loads data from CSV files. So all student, course, instructor, and grade data is saved in the data/ folder.

- **Static Members** - The Registration class only has static functions because it doesnt need an object, it just does checks and operations.

---

## File Structure

```
CourseRegistrationSystem/
|
|-- main.cpp          (entry point, just calls system.run())
|-- system.h          (all class declarations)
|-- core.cpp          (User, Course, Timetable, helper structs)
|-- actors.cpp        (Student, Instructor, Admin)
|-- services.cpp      (Registration, FileManager, Reports, Utils)
|-- university.cpp    (main controller, menus, seed data)
|
|-- data/             (created automatically on first run)
    |-- students.csv
    |-- instructors.csv
    |-- admins.csv
    |-- courses.csv
    |-- enrollments.csv
    |-- grades.csv
```

When you run the program for the first time it automatically creates the data folder and fills it with 100 students, 10 instructors, and 12 courses. After that every time you run it, it loads from those files.

---

## How to Compile

Make sure you have g++ installed. Open terminal or command prompt in the project folder.

**On Linux or Mac:**
```
g++ -std=c++11 -Wall -o crs main.cpp core.cpp actors.cpp services.cpp university.cpp
```

**On Windows (MinGW):**
```
g++ -std=c++11 -Wall -o crs.exe main.cpp core.cpp actors.cpp services.cpp university.cpp
```

No extra libraries needed, just standard C++11.

**On Dev C++ :**

*STEP 1*

Click File → New → Project

Select Console Application → C++ Project

Give it a name like CRS

Click OK, it'll ask where to save — save it in the same folder as your .cpp files

*STEP 2*

Click Project in top menu → Add to Project

Select all your files one by one:

main.cpp

core.cpp

actors.cpp

services.cpp

university.cpp

Dev-C++ auto includes system.h so don't add that separately

---

## How to Run

**Linux / Mac:**
```
./crs
```

**Windows:**
```
crs.exe
```
**Dev C++**

Compile and Run

Press F11 or click Execute → Compile & Run

---

## How to Use

When you open the program it asks you to login as Student, Instructor, or Admin.

**Login as Student:**
- Enter your roll number as the ID (e.g. 25K-0001)
- Password is pass123 for all students by default
- Then you get options to enroll, drop, view timetable etc.

**Login as Instructor:**
- Enter your employee ID (e.g. E001)
- Password is pass123
- You can view your courses, see student roster, and give grades

**Login as Admin:**
- ID is ADM001
- Password is admin123
- You get full control over everything

**Test Accounts:**

| Role | ID | Password |
|------|----|----------|
| Student | 25K-0001 | pass123 |
| Student | 25K-0050 | pass123 |
| Instructor | E001 | pass123 |
| Instructor | E005 | pass123 |
| Admin | ADM001 | admin123 |

---

## Assumptions and Limitations

- Passwords are saved as plain text in the CSV files. We know this isnt secure but encryption was not part of our course outline so we kept it simple.

- The credit limit per semester is 18 for all students. We didnt add an option to change this from the menu but it can be changed in the code easily.

- The roll number format must be 25K-XXXX (like 25K-0001). The system validates this when adding a new student. If the format is wrong it wont let you add.

- The data/ folder needs to be in the same directory as the program. If it cant create that folder (like if you dont have permission) then saving wont work.

- Only one person can use the system at a time. We didnt implement anything for multiple users accessing it simultaneously because that would require something beyond what we have learned.

- The course timeslots are set when the program seeds the data. You can add new courses from the admin menu but you cant edit timeslots of existing courses from the menu directly.

- We didnot run this on linus or mac and have provided a generalized path for compile and run on those operating systems it might be incorrect.
