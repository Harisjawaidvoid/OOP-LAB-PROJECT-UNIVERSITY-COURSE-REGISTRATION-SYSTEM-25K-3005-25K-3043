// ============================================================
//  services.cpp  —  Registration, FileManager,
//                   ReportGenerator, Utils
// ============================================================
#include "system.h"

// ============================================================
//  Registration
// ============================================================
bool Registration::checkFee(const Student& s) {
    if (!s.getFeeCleared()) {
        cout << "  [!] Your fee is not cleared. Contact the Finance office.\n";
        return false;
    }
    return true;
}

bool Registration::checkAlreadyEnrolled(const Student& s, const string& cid) {
    if (s.isEnrolledIn(cid)) {
        cout << "  [!] You are already enrolled in " << cid << ".\n";
        return false;
    }
    return true;
}

bool Registration::checkCapacity(const Course& c) {
    if (c.isFull()) {
        cout << "  [!] " << c.getCourseID() << " is full ("
             << c.getCurrentEnrolled() << "/" << c.getMaxCapacity() << ").\n";
        return false;
    }
    return true;
}

bool Registration::checkPrerequisites(const Student& s, const Course& c) {
    const vector<string>& prereqs = c.getPrerequisites();
    for (int i = 0; i < (int)prereqs.size(); i++) {
        if (!s.hasCompleted(prereqs[i])) {
            cout << "  [!] Prerequisite not met: you must complete "
                 << prereqs[i] << " before enrolling in "
                 << c.getCourseID() << ".\n";
            return false;
        }
    }
    return true;
}

bool Registration::checkCreditLimit(const Student& s, const Course& c,
                                     const vector<Course>& allCourses) {
    // Sum credits of currently enrolled courses
    int current = 0;
    const vector<string>& enrolled = s.getEnrolledCourseIDs();
    for (int i = 0; i < (int)enrolled.size(); i++) {
        for (int j = 0; j < (int)allCourses.size(); j++) {
            if (allCourses[j].getCourseID() == enrolled[i]) {
                current += allCourses[j].getCredits();
                break;
            }
        }
    }
    if (current + c.getCredits() > s.getMaxCredits()) {
        cout << "  [!] Credit limit exceeded. Current: " << current
             << ", Trying to add: " << c.getCredits()
             << ", Limit: " << s.getMaxCredits() << ".\n";
        return false;
    }
    return true;
}

bool Registration::checkClash(Student& s, const Course& c) {
    if (s.getTimetable().hasClash(c)) {
        cout << "  [!] Timetable clash detected with " << c.getCourseID()
             << ". Check your schedule.\n";
        return false;
    }
    return true;
}

bool Registration::enrollStudent(Student& s, Course& c,
                                  const vector<Course>& allCourses) {
    if (!checkFee(s))                          return false;
    if (!checkAlreadyEnrolled(s,c.getCourseID())) return false;
    if (!checkCapacity(c))                     return false;
    if (!checkPrerequisites(s, c))             return false;
    if (!checkCreditLimit(s, c, allCourses))   return false;
    if (!checkClash(s, c))                     return false;

    c.addSeat();
    s.addEnrolledCourse(c.getCourseID(), c.getTimeSlots());
    cout << "  [+] Successfully enrolled in "
         << c.getCourseID() << " - " << c.getCourseName() << ".\n";
    return true;
}

bool Registration::dropCourse(Student& s, Course& c) {
    if (!s.isEnrolledIn(c.getCourseID())) {
        cout << "  [!] You are not enrolled in " << c.getCourseID() << ".\n";
        return false;
    }
    c.removeSeat();
    s.removeEnrolledCourse(c.getCourseID());
    cout << "  [-] Dropped " << c.getCourseID()
         << " - " << c.getCourseName() << ".\n";
    return true;
}

bool Registration::gradeStudent(Student& s, const string& courseID,
                                 Grade g, const string& sem,
                                 const vector<Course>& allCourses) {
    for (int i = 0; i < (int)allCourses.size(); i++) {
        if (allCourses[i].getCourseID() == courseID) {
            GradeRecord gr(courseID, allCourses[i].getCourseName(),
                           allCourses[i].getCredits(), g, sem);
            s.addGradeRecord(gr);
            return true;
        }
    }
    cout << "  [!] Course not found.\n";
    return false;
}

bool Registration::validateRollNumber(const string& rn) {
    // Format: 25K-XXXX  (2 digits + K + dash + 4 digits)
    if ((int)rn.size() != 7)               return false;
    if (!isdigit(rn[0]))                   return false;
    if (!isdigit(rn[1]))                   return false;
    if (rn[2] != 'K')                      return false;
    if (rn[3] != '-')                      return false;
    if (!isdigit(rn[4]))                   return false;
    if (!isdigit(rn[5]))                   return false;
    if (!isdigit(rn[6]))                   return false;
    return true;
}

// ============================================================
//  FileManager — static constants
// ============================================================
const string FileManager::DIR = "data/";

string FileManager::gradeStr(Grade g) {
    switch(g) {
        case GRADE_A:      return "A";
        case GRADE_B_PLUS: return "B+";
        case GRADE_B:      return "B";
        case GRADE_C_PLUS: return "C+";
        case GRADE_C:      return "C";
        case GRADE_D:      return "D";
        case GRADE_F:      return "F";
        default:           return "NA";
    }
}

Grade FileManager::gradeVal(const string& s) {
    if (s == "A")  return GRADE_A;
    if (s == "B+") return GRADE_B_PLUS;
    if (s == "B")  return GRADE_B;
    if (s == "C+") return GRADE_C_PLUS;
    if (s == "C")  return GRADE_C;
    if (s == "D")  return GRADE_D;
    if (s == "F")  return GRADE_F;
    return NOT_GRADED;
}

string FileManager::dayStr(Day d) {
    switch(d) {
        case MON: return "MON";
        case TUE: return "TUE";
        case WED: return "WED";
        case THU: return "THU";
        case FRI: return "FRI";
        default:  return "MON";
    }
}

Day FileManager::dayVal(const string& s) {
    if (s == "TUE") return TUE;
    if (s == "WED") return WED;
    if (s == "THU") return THU;
    if (s == "FRI") return FRI;
    return MON;
}

bool FileManager::fileExists(const string& fn) {
    ifstream f(fn);
    return f.good();
}

string FileManager::timestamp() {
    time_t now = time(0);
    char buf[20];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return string(buf);
}

// ---- SAVE ----
bool FileManager::saveStudents(const vector<Student>& v) {
    ofstream f(DIR + "students.csv");
    if (!f.is_open()) return false;
    f << "userID,rollNumber,name,email,password,phone,program,semester,section,cgpa,feeCleared,maxCredits\n";
    for (int i = 0; i < (int)v.size(); i++) {
        f << v[i].getUserID()   << ","
          << v[i].getRollNumber()<< ","
          << v[i].getName()     << ","
          << v[i].getEmail()    << ","
          << "pass123"          << ","
          << v[i].getPhone()    << ","
          << v[i].getProgram()  << ","
          << v[i].getSemester() << ","
          << v[i].getSection()  << ","
          << fixed << setprecision(2) << v[i].getCGPA() << ","
          << v[i].getFeeCleared()<< ","
          << v[i].getMaxCredits()<< "\n";
    }
    return true;
}

bool FileManager::saveInstructors(const vector<Instructor>& v) {
    ofstream f(DIR + "instructors.csv");
    if (!f.is_open()) return false;
    f << "userID,employeeID,name,email,password,phone,department,designation,qualification,yearsOfExp\n";
    for (int i = 0; i < (int)v.size(); i++) {
        f << v[i].getUserID()       << ","
          << v[i].getEmployeeID()   << ","
          << v[i].getName()         << ","
          << v[i].getEmail()        << ","
          << "pass123"              << ","
          << v[i].getPhone()        << ","
          << v[i].getDepartment()   << ","
          << v[i].getDesignation()  << ","
          << v[i].getQualification()<< ","
          << v[i].getYearsOfExp()   << "\n";
    }
    return true;
}

bool FileManager::saveAdmins(const vector<Admin>& v) {
    ofstream f(DIR + "admins.csv");
    if (!f.is_open()) return false;
    f << "userID,name,email,password,phone,adminLevel,department\n";
    for (int i = 0; i < (int)v.size(); i++) {
        f << v[i].getUserID()     << ","
          << v[i].getName()       << ","
          << v[i].getEmail()      << ","
          << "admin123"           << ","
          << v[i].getPhone()      << ","
          << v[i].getAdminLevel() << ","
          << v[i].getDepartment() << "\n";
    }
    return true;
}

bool FileManager::saveCourses(const vector<Course>& v) {
    ofstream f(DIR + "courses.csv");
    if (!f.is_open()) return false;
    f << "courseID,courseName,credits,maxCapacity,currentEnrolled,"
         "department,description,semester,instructorID,instructorName,isActive\n";
    for (int i = 0; i < (int)v.size(); i++) {
        f << v[i].getCourseID()        << ","
          << v[i].getCourseName()      << ","
          << v[i].getCredits()         << ","
          << v[i].getMaxCapacity()     << ","
          << v[i].getCurrentEnrolled() << ","
          << v[i].getDepartment()      << ","
          << v[i].getDescription()     << ","
          << v[i].getSemester()        << ","
          << v[i].getInstructorID()    << ","
          << v[i].getInstructorName()  << ","
          << v[i].getIsActive()        << "\n";
    }
    return true;
}

bool FileManager::saveEnrollments(const vector<Student>& v) {
    ofstream f(DIR + "enrollments.csv");
    if (!f.is_open()) return false;
    f << "studentID,courseID\n";
    for (int i = 0; i < (int)v.size(); i++) {
        const vector<string>& ec = v[i].getEnrolledCourseIDs();
        for (int j = 0; j < (int)ec.size(); j++)
            f << v[i].getUserID() << "," << ec[j] << "\n";
    }
    return true;
}

bool FileManager::saveGrades(const vector<Student>& v) {
    ofstream f(DIR + "grades.csv");
    if (!f.is_open()) return false;
    f << "studentID,courseID,courseName,credits,grade,semester\n";
    for (int i = 0; i < (int)v.size(); i++) {
        const vector<GradeRecord>& tr = v[i].getTranscript();
        for (int j = 0; j < (int)tr.size(); j++) {
            f << v[i].getUserID()       << ","
              << tr[j].courseID         << ","
              << tr[j].courseName       << ","
              << tr[j].credits          << ","
              << gradeStr(tr[j].grade)  << ","
              << tr[j].semester         << "\n";
        }
    }
    return true;
}

// ---- LOAD ----
bool FileManager::loadStudents(vector<Student>& v) {
    if (!fileExists(DIR + "students.csv")) return false;
    ifstream f(DIR + "students.csv");
    string line;
    getline(f, line); // skip header
    while (getline(f, line)) {
        if (line.empty()) continue;
        istringstream ss(line);
        string uid,rn,nm,em,pw,ph,prog,semS,sec,cgpaS,feeS,mcS;
        getline(ss, uid,  ',');
        getline(ss, rn,   ',');
        getline(ss, nm,   ',');
        getline(ss, em,   ',');
        getline(ss, pw,   ',');
        getline(ss, ph,   ',');
        getline(ss, prog, ',');
        getline(ss, semS, ',');
        getline(ss, sec,  ',');
        getline(ss, cgpaS,',');
        getline(ss, feeS, ',');
        getline(ss, mcS,  ',');
        if (uid.empty()) continue;
        Student s(uid, rn, nm, em, pw, ph, prog, stoi(semS), sec);
        s.setCGPA(stod(cgpaS));
        s.setFeeCleared(feeS == "1");
        s.setMaxCredits(stoi(mcS));
        v.push_back(s);
    }
    return true;
}

bool FileManager::loadInstructors(vector<Instructor>& v) {
    if (!fileExists(DIR + "instructors.csv")) return false;
    ifstream f(DIR + "instructors.csv");
    string line;
    getline(f, line);
    while (getline(f, line)) {
        if (line.empty()) continue;
        istringstream ss(line);
        string uid,eid,nm,em,pw,ph,dept,desig,qual,yoeS;
        getline(ss, uid,   ',');
        getline(ss, eid,   ',');
        getline(ss, nm,    ',');
        getline(ss, em,    ',');
        getline(ss, pw,    ',');
        getline(ss, ph,    ',');
        getline(ss, dept,  ',');
        getline(ss, desig, ',');
        getline(ss, qual,  ',');
        getline(ss, yoeS,  ',');
        if (uid.empty()) continue;
        v.push_back(Instructor(uid,eid,nm,em,pw,ph,dept,desig,qual,stoi(yoeS)));
    }
    return true;
}

bool FileManager::loadAdmins(vector<Admin>& v) {
    if (!fileExists(DIR + "admins.csv")) return false;
    ifstream f(DIR + "admins.csv");
    string line;
    getline(f, line);
    while (getline(f, line)) {
        if (line.empty()) continue;
        istringstream ss(line);
        string uid,nm,em,pw,ph,lvl,dept;
        getline(ss, uid,  ',');
        getline(ss, nm,   ',');
        getline(ss, em,   ',');
        getline(ss, pw,   ',');
        getline(ss, ph,   ',');
        getline(ss, lvl,  ',');
        getline(ss, dept, ',');
        if (uid.empty()) continue;
        v.push_back(Admin(uid,nm,em,pw,ph,lvl,dept));
    }
    return true;
}

bool FileManager::loadCourses(vector<Course>& v) {
    if (!fileExists(DIR + "courses.csv")) return false;
    ifstream f(DIR + "courses.csv");
    string line;
    getline(f, line);
    while (getline(f, line)) {
        if (line.empty()) continue;
        istringstream ss(line);
        string cid,cnm,crS,capS,enrollS,dept,desc,sem,iid,inm,actS;
        getline(ss, cid,    ',');
        getline(ss, cnm,    ',');
        getline(ss, crS,    ',');
        getline(ss, capS,   ',');
        getline(ss, enrollS,',');
        getline(ss, dept,   ',');
        getline(ss, desc,   ',');
        getline(ss, sem,    ',');
        getline(ss, iid,    ',');
        getline(ss, inm,    ',');
        getline(ss, actS,   ',');
        if (cid.empty()) continue;
        Course c(cid, cnm, stoi(crS), stoi(capS), dept, desc, sem);
        c.setInstructor(iid, inm);
        c.setIsActive(actS == "1");
        c.setEnrolled(stoi(enrollS));
        v.push_back(c);
    }
    return true;
}

bool FileManager::loadEnrollments(vector<Student>& students,
                                   vector<Course>& courses) {
    if (!fileExists(DIR + "enrollments.csv")) return false;
    ifstream f(DIR + "enrollments.csv");
    string line;
    getline(f, line);
    while (getline(f, line)) {
        if (line.empty()) continue;
        istringstream ss(line);
        string sid, cid;
        getline(ss, sid, ',');
        getline(ss, cid, ',');
        // find student
        Student* sp = nullptr;
        for (int i = 0; i < (int)students.size(); i++)
            if (students[i].getUserID() == sid) { sp = &students[i]; break; }
        // find course
        Course* cp = nullptr;
        for (int i = 0; i < (int)courses.size(); i++)
            if (courses[i].getCourseID() == cid) { cp = &courses[i]; break; }
        if (sp && cp && !sp->isEnrolledIn(cid))
            sp->addEnrolledCourse(cid, cp->getTimeSlots());
    }
    return true;
}

bool FileManager::loadGrades(vector<Student>& students) {
    if (!fileExists(DIR + "grades.csv")) return false;
    ifstream f(DIR + "grades.csv");
    string line;
    getline(f, line);
    while (getline(f, line)) {
        if (line.empty()) continue;
        istringstream ss(line);
        string sid,cid,cnm,crS,grS,sem;
        getline(ss, sid, ',');
        getline(ss, cid, ',');
        getline(ss, cnm, ',');
        getline(ss, crS, ',');
        getline(ss, grS, ',');
        getline(ss, sem, ',');
        for (int i = 0; i < (int)students.size(); i++) {
            if (students[i].getUserID() == sid) {
                GradeRecord gr(cid, cnm, stoi(crS), gradeVal(grS), sem);
                students[i].addGradeRecord(gr);
                break;
            }
        }
    }
    return true;
}

// ============================================================
//  ReportGenerator
// ============================================================
void ReportGenerator::printSeparator(char ch, int w) {
    cout << "  " << string(w, ch) << "\n";
}

void ReportGenerator::printTitle(const string& title) {
    printSeparator('=');
    cout << Utils::centerStr(title, 62) << "\n";
    printSeparator('=');
}

void ReportGenerator::courseEnrollmentReport(const vector<Course>& courses,
                                              const vector<Student>&) {
    printTitle("COURSE ENROLLMENT REPORT");
    vector<int> w = {12, 28, 8, 10, 8};
    Utils::tableHeader({"Course ID","Name","Credits","Seats","Status"}, w);
    for (int i = 0; i < (int)courses.size(); i++) {
        string seats = to_string(courses[i].getCurrentEnrolled())
                     + "/" + to_string(courses[i].getMaxCapacity());
        string status = courses[i].isFull() ? "FULL"
                      : (courses[i].getIsActive() ? "Open" : "Closed");
        Utils::tableRow({courses[i].getCourseID(),
                         courses[i].getCourseName().substr(0,26),
                         to_string(courses[i].getCredits()),
                         seats, status}, w);
    }
    Utils::tableSep(w);
}

void ReportGenerator::topStudentsReport(const vector<Student>& students, int n) {
    printTitle("TOP " + to_string(n) + " STUDENTS BY CGPA");
    // Simple selection sort on pointers (no algorithm header needed)
    vector<const Student*> ptrs;
    for (int i = 0; i < (int)students.size(); i++)
        ptrs.push_back(&students[i]);
    // Bubble sort descending by CGPA
    for (int i = 0; i < (int)ptrs.size()-1; i++)
        for (int j = 0; j < (int)ptrs.size()-1-i; j++)
            if (ptrs[j]->getCGPA() < ptrs[j+1]->getCGPA())
                swap(ptrs[j], ptrs[j+1]);
    int limit = n < (int)ptrs.size() ? n : (int)ptrs.size();
    vector<int> w = {5,14,26,10,6};
    Utils::tableHeader({"Rank","Roll No","Name","Program","CGPA"}, w);
    for (int i = 0; i < limit; i++) {
        ostringstream cgpaS;
        cgpaS << fixed << setprecision(2) << ptrs[i]->getCGPA();
        Utils::tableRow({to_string(i+1),
                         ptrs[i]->getRollNumber(),
                         ptrs[i]->getName().substr(0,24),
                         ptrs[i]->getProgram(),
                         cgpaS.str()}, w);
    }
    Utils::tableSep(w);
}

void ReportGenerator::instructorReport(const vector<Instructor>& instructors,
                                        const vector<Course>&) {
    printTitle("INSTRUCTOR WORKLOAD REPORT");
    vector<int> w = {10,26,20,8};
    Utils::tableHeader({"Emp ID","Name","Designation","Courses"}, w);
    for (int i = 0; i < (int)instructors.size(); i++) {
        Utils::tableRow({instructors[i].getEmployeeID(),
                         instructors[i].getName().substr(0,24),
                         instructors[i].getDesignation(),
                         to_string(instructors[i].getAssignedCourseIDs().size())}, w);
    }
    Utils::tableSep(w);
}

void ReportGenerator::departmentReport(const vector<Course>& courses) {
    printTitle("DEPARTMENT REPORT");
    // Collect unique departments
    vector<string> depts;
    for (int i = 0; i < (int)courses.size(); i++) {
        bool found = false;
        for (int j = 0; j < (int)depts.size(); j++)
            if (depts[j] == courses[i].getDepartment()) { found=true; break; }
        if (!found) depts.push_back(courses[i].getDepartment());
    }
    for (int d = 0; d < (int)depts.size(); d++) {
        int total = 0;
        for (int i = 0; i < (int)courses.size(); i++)
            if (courses[i].getDepartment() == depts[d])
                total += courses[i].getCurrentEnrolled();
        cout << "  " << left << setw(20) << depts[d]
             << " : " << total << " total enrollment(s)\n";
    }
}

// ============================================================
//  Utils
// ============================================================
string Utils::centerStr(const string& s, int w) {
    int pad = (w - (int)s.size()) / 2;
    if (pad < 0) pad = 0;
    return string(pad, ' ') + s;
}

void Utils::clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void Utils::pause() {
    cout << "\n  Press Enter to continue...";
    cin.ignore(10000, '\n');
}

int Utils::getInt(const string& prompt, int lo, int hi) {
    int val;
    while (true) {
        cout << "  " << prompt;
        if (cin >> val && val >= lo && val <= hi) {
            cin.ignore(10000, '\n');
            return val;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "  [!] Please enter a number between "
             << lo << " and " << hi << ".\n";
    }
}

string Utils::getLine(const string& prompt) {
    string val;
    cout << "  " << prompt;
    getline(cin, val);
    return val;
}

void Utils::tableHeader(const vector<string>& cols,
                         const vector<int>& widths) {
    cout << "  ";
    for (int i = 0; i < (int)cols.size(); i++)
        cout << left << setw(widths[i]) << cols[i];
    cout << "\n";
    tableSep(widths);
}

void Utils::tableRow(const vector<string>& cols,
                      const vector<int>& widths) {
    cout << "  ";
    for (int i = 0; i < (int)cols.size(); i++) {
        string cell = cols[i];
        if ((int)cell.size() > widths[i])
            cell = cell.substr(0, widths[i]);
        cout << left << setw(widths[i]) << cell;
    }
    cout << "\n";
}

void Utils::tableSep(const vector<int>& widths) {
    int total = 0;
    for (int i = 0; i < (int)widths.size(); i++) total += widths[i];
    cout << "  " << string(total, '-') << "\n";
}
