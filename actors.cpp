// ============================================================
//  actors.cpp  —  Student, Instructor, Admin
// ============================================================
#include "system.h"

// ============================================================
//  Student
// ============================================================
Student::Student()
    : User(), semester(1), maxCredits(18), cgpa(0.0), feeCleared(true) {}

Student::Student(const string& uid, const string& rn, const string& nm,
                 const string& em, const string& pw, const string& ph,
                 const string& prog, int sem, const string& sec)
    : User(uid, nm, em, pw, ph, STUDENT),
      rollNumber(rn), program(prog), semester(sem),
      maxCredits(18), section(sec), cgpa(0.0), feeCleared(true) {}

int Student::getCurrentCredits() const {
    // We don't store this directly — but we need it for checks.
    // It is computed externally by Registration using the course list.
    // Here we return a sentinel; the actual check uses allCourses.
    return 0;
}

bool Student::isEnrolledIn(const string& courseID) const {
    for (int i = 0; i < (int)enrolledCourseIDs.size(); i++)
        if (enrolledCourseIDs[i] == courseID) return true;
    return false;
}

bool Student::hasCompleted(const string& courseID) const {
    for (int i = 0; i < (int)transcript.size(); i++) {
        if (transcript[i].courseID == courseID
            && transcript[i].grade != GRADE_F
            && transcript[i].grade != NOT_GRADED)
            return true;
    }
    return false;
}

void Student::addEnrolledCourse(const string& courseID,
                                 const vector<TimeSlot>& ts) {
    enrolledCourseIDs.push_back(courseID);
    timetable.addCourse(courseID, ts);
}

void Student::removeEnrolledCourse(const string& courseID) {
    vector<string> updated;
    for (int i = 0; i < (int)enrolledCourseIDs.size(); i++)
        if (enrolledCourseIDs[i] != courseID)
            updated.push_back(enrolledCourseIDs[i]);
    enrolledCourseIDs = updated;
    timetable.removeCourse(courseID);
}

void Student::addGradeRecord(const GradeRecord& gr) {
    for (int i = 0; i < (int)transcript.size(); i++) {
        if (transcript[i].courseID == gr.courseID
            && transcript[i].semester == gr.semester) {
            transcript[i] = gr;
            recalcCGPA();
            return;
        }
    }
    transcript.push_back(gr);
    recalcCGPA();
}

void Student::recalcCGPA() {
    double totalPts = 0.0;
    int    totalCr  = 0;
    for (int i = 0; i < (int)transcript.size(); i++) {
        if (transcript[i].grade == NOT_GRADED) continue;
        totalPts += transcript[i].gradePoints() * transcript[i].credits;
        totalCr  += transcript[i].credits;
    }
    cgpa = (totalCr > 0) ? (totalPts / totalCr) : 0.0;
}

void Student::displayInfo() const {
    ReportGenerator::printSeparator('=');
    cout << "  STUDENT PROFILE\n";
    ReportGenerator::printSeparator('-');
    cout << "  Roll No    : " << rollNumber             << "\n";
    cout << "  Name       : " << name                   << "\n";
    cout << "  Program    : " << program                << "\n";
    cout << "  Semester   : " << semester               << "\n";
    cout << "  Section    : " << section                << "\n";
    cout << "  Email      : " << email                  << "\n";
    cout << "  Phone      : " << phone                  << "\n";
    cout << "  CGPA       : " << fixed << setprecision(2) << cgpa << "\n";
    cout << "  Fee Status : " << (feeCleared ? "Cleared" : "PENDING") << "\n";
    ReportGenerator::printSeparator('=');
}

void Student::displayMenu() const {
    ReportGenerator::printSeparator('=');
    cout << Utils::centerStr("STUDENT PORTAL", 60) << "\n";
    cout << Utils::centerStr("Welcome, " + name, 60) << "\n";
    ReportGenerator::printSeparator('=');
    cout << "  [1] Enroll in a Course\n";
    cout << "  [2] Drop a Course\n";
    cout << "  [3] View My Timetable / Schedule\n";
    cout << "  [4] View My Transcript\n";
    cout << "  [5] View Available Courses\n";
    cout << "  [6] View My Profile\n";
    cout << "  [7] Change Password\n";
    cout << "  [0] Logout\n";
    ReportGenerator::printSeparator('-');
    cout << "  Choice: ";
}

void Student::displayTranscript() const {
    ReportGenerator::printTitle("OFFICIAL TRANSCRIPT");
    cout << "  Student : " << name       << "\n";
    cout << "  Roll No : " << rollNumber << "\n";
    cout << "  Program : " << program    << "\n";
    cout << "  CGPA    : " << fixed << setprecision(2) << cgpa << "\n";
    ReportGenerator::printSeparator('-');
    if (transcript.empty()) {
        cout << "  No completed courses on record.\n";
        return;
    }
    vector<int> w = {12, 30, 8, 6, 14};
    Utils::tableHeader({"Course ID","Course Name","Credits","Grade","Semester"}, w);
    int totCr = 0;
    for (int i = 0; i < (int)transcript.size(); i++) {
        Utils::tableRow({transcript[i].courseID,
                         transcript[i].courseName.substr(0,28),
                         to_string(transcript[i].credits),
                         transcript[i].gradeString(),
                         transcript[i].semester}, w);
        if (transcript[i].grade != NOT_GRADED)
            totCr += transcript[i].credits;
    }
    Utils::tableSep(w);
    cout << "\n  Total Credits Completed : " << totCr   << "\n";
    cout << "  Cumulative GPA          : "
         << fixed << setprecision(2) << cgpa << "\n";
}

void Student::displayEnrolledCourses(const vector<Course>& all) const {
    ReportGenerator::printTitle("ENROLLED COURSES");
    if (enrolledCourseIDs.empty()) {
        cout << "  Not enrolled in any course this semester.\n";
        return;
    }
    vector<int> w = {12, 30, 8, 14};
    Utils::tableHeader({"Course ID","Name","Credits","Instructor"}, w);
    int total = 0;
    for (int i = 0; i < (int)enrolledCourseIDs.size(); i++) {
        for (int j = 0; j < (int)all.size(); j++) {
            if (all[j].getCourseID() == enrolledCourseIDs[i]) {
                string instr = all[j].getInstructorName().empty()
                               ? "TBA" : all[j].getInstructorName();
                Utils::tableRow({all[j].getCourseID(),
                                 all[j].getCourseName().substr(0,28),
                                 to_string(all[j].getCredits()),
                                 instr.substr(0,12)}, w);
                total += all[j].getCredits();
                break;
            }
        }
    }
    Utils::tableSep(w);
    cout << "  Total Credits This Semester: " << total << "\n";
}

ostream& operator<<(ostream& os, const Student& s) {
    os << s.rollNumber << " | " << s.name
       << " | " << s.program << " Sem-" << s.semester
       << " | CGPA: " << fixed << setprecision(2) << s.cgpa;
    return os;
}

// ============================================================
//  Instructor
// ============================================================
Instructor::Instructor()
    : User(), yearsOfExp(0) {}

Instructor::Instructor(const string& uid, const string& eid, const string& nm,
                       const string& em, const string& pw, const string& ph,
                       const string& dept, const string& desig,
                       const string& qual, int yoe)
    : User(uid, nm, em, pw, ph, INSTRUCTOR),
      employeeID(eid), department(dept), designation(desig),
      qualification(qual), yearsOfExp(yoe) {}

void Instructor::displayInfo() const {
    ReportGenerator::printSeparator('=');
    cout << "  INSTRUCTOR PROFILE\n";
    ReportGenerator::printSeparator('-');
    cout << "  Employee ID  : " << employeeID    << "\n";
    cout << "  Name         : " << name          << "\n";
    cout << "  Department   : " << department    << "\n";
    cout << "  Designation  : " << designation   << "\n";
    cout << "  Qualification: " << qualification << "\n";
    cout << "  Experience   : " << yearsOfExp    << " years\n";
    cout << "  Email        : " << email         << "\n";
    cout << "  Phone        : " << phone         << "\n";
    cout << "  Courses      : " << assignedCourseIDs.size() << " assigned\n";
    ReportGenerator::printSeparator('=');
}

void Instructor::displayMenu() const {
    ReportGenerator::printSeparator('=');
    cout << Utils::centerStr("INSTRUCTOR PORTAL", 60) << "\n";
    cout << Utils::centerStr("Welcome, " + designation + " " + name, 60) << "\n";
    ReportGenerator::printSeparator('=');
    cout << "  [1] View My Assigned Courses\n";
    cout << "  [2] View Student Roster\n";
    cout << "  [3] Grade Students\n";
    cout << "  [4] View My Profile\n";
    cout << "  [5] Change Password\n";
    cout << "  [0] Logout\n";
    ReportGenerator::printSeparator('-');
    cout << "  Choice: ";
}

void Instructor::assignCourse(const string& cid) {
    if (!isTeaching(cid)) assignedCourseIDs.push_back(cid);
}

void Instructor::unassignCourse(const string& cid) {
    vector<string> updated;
    for (int i = 0; i < (int)assignedCourseIDs.size(); i++)
        if (assignedCourseIDs[i] != cid)
            updated.push_back(assignedCourseIDs[i]);
    assignedCourseIDs = updated;
}

bool Instructor::isTeaching(const string& cid) const {
    for (int i = 0; i < (int)assignedCourseIDs.size(); i++)
        if (assignedCourseIDs[i] == cid) return true;
    return false;
}

void Instructor::displayAssignedCourses(const vector<Course>& all) const {
    ReportGenerator::printTitle("MY ASSIGNED COURSES");
    if (assignedCourseIDs.empty()) {
        cout << "  No courses assigned.\n"; return;
    }
    vector<int> w = {12, 32, 8, 10};
    Utils::tableHeader({"Course ID","Name","Credits","Enrolled"}, w);
    for (int i = 0; i < (int)assignedCourseIDs.size(); i++) {
        for (int j = 0; j < (int)all.size(); j++) {
            if (all[j].getCourseID() == assignedCourseIDs[i]) {
                string seats = to_string(all[j].getCurrentEnrolled())
                             + "/" + to_string(all[j].getMaxCapacity());
                Utils::tableRow({all[j].getCourseID(),
                                 all[j].getCourseName().substr(0,30),
                                 to_string(all[j].getCredits()),
                                 seats}, w);
                break;
            }
        }
    }
    Utils::tableSep(w);
}

void Instructor::displayRoster(const string& cid,
                                const vector<Student>& all) const {
    ReportGenerator::printTitle("ROSTER: " + cid);
    vector<int> w = {14, 28, 10, 4};
    Utils::tableHeader({"Roll No","Name","Program","Sem"}, w);
    int count = 0;
    for (int i = 0; i < (int)all.size(); i++) {
        if (all[i].isEnrolledIn(cid)) {
            Utils::tableRow({all[i].getRollNumber(),
                             all[i].getName().substr(0,26),
                             all[i].getProgram(),
                             to_string(all[i].getSemester())}, w);
            count++;
        }
    }
    Utils::tableSep(w);
    cout << "  Total: " << count << " student(s) enrolled.\n";
}

ostream& operator<<(ostream& os, const Instructor& i) {
    os << i.employeeID << " | " << i.name
       << " | " << i.designation << ", " << i.department;
    return os;
}

// ============================================================
//  Admin
// ============================================================
Admin::Admin() : User(), adminLevel("Staff") {}

Admin::Admin(const string& uid, const string& nm, const string& em,
             const string& pw, const string& ph,
             const string& lvl, const string& dept)
    : User(uid, nm, em, pw, ph, ADMIN),
      adminLevel(lvl), department(dept) {}

void Admin::displayInfo() const {
    ReportGenerator::printSeparator('=');
    cout << "  ADMIN PROFILE\n";
    ReportGenerator::printSeparator('-');
    cout << "  ID         : " << userID     << "\n";
    cout << "  Name       : " << name       << "\n";
    cout << "  Level      : " << adminLevel << "\n";
    cout << "  Department : " << department << "\n";
    cout << "  Email      : " << email      << "\n";
    cout << "  Phone      : " << phone      << "\n";
    ReportGenerator::printSeparator('=');
}

void Admin::displayMenu() const {
    ReportGenerator::printSeparator('=');
    cout << Utils::centerStr("ADMIN CONTROL PANEL", 60) << "\n";
    cout << Utils::centerStr("Welcome, " + name + " [" + adminLevel + "]", 60) << "\n";
    ReportGenerator::printSeparator('=');
    cout << "  COURSE MANAGEMENT\n";
    cout << "  [1]  Add New Course\n";
    cout << "  [2]  Remove Course\n";
    cout << "  [3]  View All Courses\n";
    cout << "  [4]  Assign Instructor to Course\n";
    cout << "\n  STUDENT MANAGEMENT\n";
    cout << "  [5]  Add New Student\n";
    cout << "  [6]  View All Students\n";
    cout << "  [7]  Manage Fee Status\n";
    cout << "\n  INSTRUCTOR MANAGEMENT\n";
    cout << "  [8]  Add New Instructor\n";
    cout << "\n  TOOLS\n";
    cout << "  [9]  Generate Reports\n";
    cout << "  [10] Broadcast Notification (console)\n";
    cout << "  [11] View My Profile\n";
    cout << "  [12] Change Password\n";
    cout << "  [0]  Logout\n";
    ReportGenerator::printSeparator('-');
    cout << "  Choice: ";
}

ostream& operator<<(ostream& os, const Admin& a) {
    os << a.userID << " | " << a.name << " | " << a.adminLevel;
    return os;
}
