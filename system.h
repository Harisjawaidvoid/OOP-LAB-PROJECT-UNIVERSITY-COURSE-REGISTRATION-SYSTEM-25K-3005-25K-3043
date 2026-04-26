#ifndef SYSTEM_H
#define SYSTEM_H

// ============================================================
//  FAST NUCES - University Course Registration System
//  OOP Lab Project | 2nd Semester | Spring 2025
//
//  OOP Concepts Used:
//    - Inheritance        (Student/Instructor/Admin <- User)
//    - Polymorphism       (virtual functions, overriding)
//    - Abstraction        (pure virtual in User)
//    - Encapsulation      (private data + getters/setters)
//    - Composition        (Student has-a Timetable)
//    - Operator Overload  (==, <<, +)
//    - File Handling      (CSV read/write)
//    - Static Members     (Registration checks)
//    - Dynamic Memory     (new / delete for User* pointers)
//    - Exception Handling (custom exception hierarchy)
// ============================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <ctime>
#include <stdexcept>

using namespace std;

// ============================================================
//  CUSTOM EXCEPTION CLASSES
// ============================================================
class RegistrationException : public exception {
private:
    string msg;
public:
    RegistrationException(const string& m) : msg(m) {}
    const char* what() const throw() { return msg.c_str(); }
};

class PrerequisiteException : public RegistrationException {
public:
    PrerequisiteException(const string& m)
        : RegistrationException("Prerequisite Error: " + m) {}
};

class CreditLimitException : public RegistrationException {
public:
    CreditLimitException(const string& m)
        : RegistrationException("Credit Limit Error: " + m) {}
};

class TimetableClashException : public RegistrationException {
public:
    TimetableClashException(const string& m)
        : RegistrationException("Timetable Clash: " + m) {}
};

class FeeException : public RegistrationException {
public:
    FeeException(const string& m)
        : RegistrationException("Fee Error: " + m) {}
};

class FileException : public exception {
private:
    string msg;
public:
    FileException(const string& m) : msg(m) {}
    const char* what() const throw() { return msg.c_str(); }
};

// ============================================================
//  FORWARD DECLARATIONS
// ============================================================
class Course;
class Student;
class Instructor;
class Admin;

// ============================================================
//  ENUMS
// ============================================================
enum UserRole { STUDENT, INSTRUCTOR, ADMIN };
enum Day      { MON, TUE, WED, THU, FRI };
enum Grade    { GRADE_A, GRADE_B_PLUS, GRADE_B, GRADE_C_PLUS,
                GRADE_C, GRADE_D, GRADE_F, NOT_GRADED };

// ============================================================
//  STRUCT: TimeSlot
// ============================================================
struct TimeSlot {
    Day    day;
    int    startHour;
    int    endHour;
    string room;

    TimeSlot();
    TimeSlot(Day d, int s, int e, const string& r);

    bool   clashesWith(const TimeSlot& other) const;
    string dayToString()                       const;
    string toString()                          const;
};

// ============================================================
//  STRUCT: GradeRecord
// ============================================================
struct GradeRecord {
    string courseID;
    string courseName;
    int    credits;
    Grade  grade;
    string semester;

    GradeRecord();
    GradeRecord(const string& cid, const string& cname,
                int cr, Grade g, const string& sem);

    double gradePoints() const;
    string gradeString() const;
};

// ============================================================
//  ABSTRACT BASE CLASS: User
// ============================================================
class User {
protected:
    string   userID;
    string   name;
    string   email;
    string   password;
    string   phone;
    UserRole role;

public:
    User();
    User(const string& id, const string& nm, const string& em,
         const string& pw, const string& ph, UserRole r);
    virtual ~User() {}

    // Pure virtual (Abstraction)
    virtual void   displayInfo() const = 0;
    virtual void   displayMenu() const = 0;
    virtual string getType()     const = 0;

    // Getters (Encapsulation)
    string   getUserID()  const { return userID;  }
    string   getName()    const { return name;     }
    string   getEmail()   const { return email;    }
    string   getPhone()   const { return phone;    }
    UserRole getRole()    const { return role;     }

    // Setters
    void setName(const string& nm)  { name  = nm; }
    void setEmail(const string& em) { email = em; }
    void setPhone(const string& ph) { phone = ph; }
    bool changePassword(const string& oldPw, const string& newPw);

    bool authenticate(const string& pw) const { return password == pw; }

    // Operator overloading
    bool operator==(const User& other) const { return userID == other.userID; }
    bool operator!=(const User& other) const { return userID != other.userID; }

    friend ostream& operator<<(ostream& os, const User& u);
};

// ============================================================
//  CLASS: Course
// ============================================================
class Course {
private:
    string         courseID;
    string         courseName;
    int            credits;
    int            maxCapacity;
    int            currentEnrolled;
    string         instructorID;
    string         instructorName;
    string         department;
    string         description;
    string         semester;
    bool           isActive;
    vector<string>   prerequisites;
    vector<TimeSlot> timeSlots;

public:
    Course();
    Course(const string& cid, const string& cname, int cr, int cap,
           const string& dept, const string& desc, const string& sem);

    // Getters
    string   getCourseID()          const { return courseID;         }
    string   getCourseName()        const { return courseName;       }
    int      getCredits()           const { return credits;          }
    int      getMaxCapacity()       const { return maxCapacity;      }
    int      getCurrentEnrolled()   const { return currentEnrolled;  }
    string   getInstructorID()      const { return instructorID;     }
    string   getInstructorName()    const { return instructorName;   }
    string   getDepartment()        const { return department;       }
    string   getDescription()       const { return description;      }
    string   getSemester()          const { return semester;         }
    bool     getIsActive()          const { return isActive;         }
    int      getAvailableSeats()    const { return maxCapacity - currentEnrolled; }
    const vector<string>&   getPrerequisites() const { return prerequisites; }
    const vector<TimeSlot>& getTimeSlots()     const { return timeSlots;     }

    // Setters
    void setInstructor(const string& iid, const string& iname);
    void setIsActive(bool a)             { isActive = a;                  }
    void addPrerequisite(const string& c){ prerequisites.push_back(c);    }
    void addTimeSlot(const TimeSlot& ts) { timeSlots.push_back(ts);       }

    // Seat management
    bool isFull()       const { return currentEnrolled >= maxCapacity; }
    bool addSeat()      { if(isFull()) return false; currentEnrolled++; return true; }
    bool removeSeat()   { if(currentEnrolled<=0) return false; currentEnrolled--; return true; }
    void setEnrolled(int n) { currentEnrolled = n; }

    // Display
    void displayInfo()    const;
    void displayCompact() const;

    bool operator==(const Course& other) const { return courseID == other.courseID; }
    friend ostream& operator<<(ostream& os, const Course& c);
};

// ============================================================
//  CLASS: Timetable
// ============================================================
class Timetable {
private:
    vector<string>   courseIDs;
    vector<TimeSlot> slots;

public:
    Timetable() {}

    bool hasClash(const Course& newCourse) const;
    void addCourse(const string& courseID, const vector<TimeSlot>& ts);
    void removeCourse(const string& courseID);
    void display() const;

    // Operator overloading
    Timetable operator+(const Timetable& other) const;
};

// ============================================================
//  CLASS: Student  (inherits User)
// ============================================================
class Student : public User {
private:
    string   rollNumber;
    string   program;
    int      semester;
    int      maxCredits;
    string   section;
    double   cgpa;
    bool     feeCleared;

    vector<string>      enrolledCourseIDs;
    vector<GradeRecord> transcript;
    Timetable           timetable;

public:
    Student();
    Student(const string& uid, const string& rn, const string& nm,
            const string& em, const string& pw, const string& ph,
            const string& prog, int sem, const string& sec);

    // Overrides (Polymorphism)
    void   displayInfo() const override;
    void   displayMenu() const override;
    string getType()     const override { return "Student"; }

    // Getters
    string getRollNumber()    const { return rollNumber;  }
    string getProgram()       const { return program;     }
    int    getSemester()      const { return semester;    }
    int    getMaxCredits()    const { return maxCredits;  }
    string getSection()       const { return section;     }
    double getCGPA()          const { return cgpa;        }
    bool   getFeeCleared()    const { return feeCleared;  }
    int    getCurrentCredits() const;
    Timetable& getTimetable()       { return timetable;   }
    const vector<string>& getEnrolledCourseIDs() const { return enrolledCourseIDs; }
    const vector<GradeRecord>& getTranscript()   const { return transcript;        }

    // Setters
    void setSemester(int s)       { semester   = s; }
    void setCGPA(double g)        { cgpa       = g; }
    void setFeeCleared(bool fc)   { feeCleared = fc;}
    void setMaxCredits(int mc)    { maxCredits = mc;}

    // Course management
    bool isEnrolledIn(const string& courseID)   const;
    bool hasCompleted(const string& courseID)    const;
    void addEnrolledCourse(const string& courseID, const vector<TimeSlot>& ts);
    void removeEnrolledCourse(const string& courseID);
    void addGradeRecord(const GradeRecord& gr);
    void recalcCGPA();

    // Display helpers
    void displayTranscript()                                const;
    void displayEnrolledCourses(const vector<Course>& all)  const;

    bool operator<(const Student& o) const { return rollNumber < o.rollNumber; }
    friend ostream& operator<<(ostream& os, const Student& s);
};

// ============================================================
//  CLASS: Instructor  (inherits User)
// ============================================================
class Instructor : public User {
private:
    string employeeID;
    string department;
    string designation;
    string qualification;
    int    yearsOfExp;
    vector<string> assignedCourseIDs;

public:
    Instructor();
    Instructor(const string& uid, const string& eid, const string& nm,
               const string& em, const string& pw, const string& ph,
               const string& dept, const string& desig,
               const string& qual, int yoe);

    void   displayInfo() const override;
    void   displayMenu() const override;
    string getType()     const override { return "Instructor"; }

    string getEmployeeID()   const { return employeeID;   }
    string getDepartment()   const { return department;   }
    string getDesignation()  const { return designation;  }
    string getQualification()const { return qualification;}
    int    getYearsOfExp()   const { return yearsOfExp;   }
    const vector<string>& getAssignedCourseIDs() const { return assignedCourseIDs; }

    void assignCourse(const string& cid);
    void unassignCourse(const string& cid);
    bool isTeaching(const string& cid) const;

    void displayAssignedCourses(const vector<Course>& all) const;
    void displayRoster(const string& cid, const vector<Student>& all) const;

    friend ostream& operator<<(ostream& os, const Instructor& i);
};

// ============================================================
//  CLASS: Admin  (inherits User)
// ============================================================
class Admin : public User {
private:
    string adminLevel;
    string department;

public:
    Admin();
    Admin(const string& uid, const string& nm, const string& em,
          const string& pw, const string& ph,
          const string& lvl, const string& dept);

    void   displayInfo() const override;
    void   displayMenu() const override;
    string getType()     const override { return "Admin"; }

    string getAdminLevel() const { return adminLevel; }
    string getDepartment() const { return department; }

    friend ostream& operator<<(ostream& os, const Admin& a);
};

// ============================================================
//  CLASS: Registration  (static methods — throws exceptions)
// ============================================================
class Registration {
public:
    // Throws RegistrationException (or subclass) on failure
    static bool enrollStudent(Student& s, Course& c,
                              const vector<Course>& allCourses);
    static bool dropCourse(Student& s, Course& c);
    static bool gradeStudent(Student& s, const string& courseID,
                             Grade g, const string& sem,
                             const vector<Course>& allCourses);
    static bool validateRollNumber(const string& rn);

private:
    static void checkFee(const Student& s);
    static void checkAlreadyEnrolled(const Student& s, const string& cid);
    static void checkCapacity(const Course& c);
    static void checkPrerequisites(const Student& s, const Course& c);
    static void checkCreditLimit(const Student& s, const Course& c,
                                 const vector<Course>& allCourses);
    static void checkClash(Student& s, const Course& c);
};

// ============================================================
//  CLASS: FileManager
// ============================================================
class FileManager {
public:
    static bool saveStudents(const vector<Student>& v);
    static bool saveInstructors(const vector<Instructor>& v);
    static bool saveAdmins(const vector<Admin>& v);
    static bool saveCourses(const vector<Course>& v);
    static bool saveEnrollments(const vector<Student>& v);
    static bool saveGrades(const vector<Student>& v);

    static bool loadStudents(vector<Student>& v);
    static bool loadInstructors(vector<Instructor>& v);
    static bool loadAdmins(vector<Admin>& v);
    static bool loadCourses(vector<Course>& v);
    static bool loadEnrollments(vector<Student>& students,
                                vector<Course>& courses);
    static bool loadGrades(vector<Student>& students);

    static bool   fileExists(const string& fn);
    static string timestamp();

private:
    static const string DIR;
    static string gradeStr(Grade g);
    static Grade  gradeVal(const string& s);
    static string dayStr(Day d);
    static Day    dayVal(const string& s);
};

// ============================================================
//  CLASS: ReportGenerator
// ============================================================
class ReportGenerator {
public:
    static void printSeparator(char ch = '=', int w = 60);
    static void printTitle(const string& title);
    static void courseEnrollmentReport(const vector<Course>& courses,
                                       const vector<Student>& students);
    static void topStudentsReport(const vector<Student>& students, int n = 10);
    static void instructorReport(const vector<Instructor>& instructors,
                                 const vector<Course>& courses);
    static void departmentReport(const vector<Course>& courses);
};

// ============================================================
//  NAMESPACE: Utils
// ============================================================
namespace Utils {
    string centerStr(const string& s, int w);
    void   clearScreen();
    void   pause();
    int    getInt(const string& prompt, int lo, int hi);
    string getLine(const string& prompt);
    void   tableHeader(const vector<string>& cols, const vector<int>& widths);
    void   tableRow(const vector<string>& cols, const vector<int>& widths);
    void   tableSep(const vector<int>& widths);
}

// ============================================================
//  CLASS: UniversitySystem  (main controller)
//  Uses dynamic memory (new/delete) for currentUser pointer
// ============================================================
class UniversitySystem {
private:
    vector<Student>    students;
    vector<Instructor> instructors;
    vector<Admin>      admins;
    vector<Course>     courses;

    User* currentUser;   // dynamically allocated with new, freed with delete
    bool  running;
    string semester;

    void loadAll();
    void saveAll();
    void seedData();

    Student*    findStudent(const string& id);
    Instructor* findInstructor(const string& id);
    Admin*      findAdmin(const string& id);
    Course*     findCourse(const string& id);

    User* tryLogin(int role, const string& id, const string& pw);

    void studentMenu(Student* s);
    void instructorMenu(Instructor* ins);
    void adminMenu(Admin* a);

    void doEnroll(Student* s);
    void doDrop(Student* s);
    void doViewSchedule(Student* s);
    void doViewTranscript(Student* s);
    void doChangePw(User* u);

    void doViewMyCourses(Instructor* ins);
    void doViewRoster(Instructor* ins);
    void doGradeStudents(Instructor* ins);

    void doAddCourse();
    void doRemoveCourse();
    void doViewAllCourses();
    void doAssignInstructor();
    void doAddStudent();
    void doViewAllStudents();
    void doManageFees();
    void doAddInstructor();
    void doReports();
    void doBroadcast();

    void showAllCourses()     const;
    void showOpenCourses()    const;

public:
    UniversitySystem();
    ~UniversitySystem();
    void run();
};

#endif
