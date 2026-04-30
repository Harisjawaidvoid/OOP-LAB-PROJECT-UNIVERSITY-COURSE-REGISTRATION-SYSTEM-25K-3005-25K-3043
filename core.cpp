// ============================================================
//  core.cpp  —  TimeSlot, GradeRecord, User, Course, Timetable
// ============================================================
#include "system.h"

// ============================================================
//  TimeSlot
// ============================================================
TimeSlot::TimeSlot() : day(MON), startHour(0), endHour(0) {}
TimeSlot::TimeSlot(Day d, int s, int e, const string& r)
    : day(d), startHour(s), endHour(e), room(r) {}

bool TimeSlot::clashesWith(const TimeSlot& o) const {
    if (day != o.day) return false;
    return !(endHour <= o.startHour || startHour >= o.endHour);
}

string TimeSlot::dayToString() const {
    switch(day) {
        case MON: return "Monday";
        case TUE: return "Tuesday";
        case WED: return "Wednesday";
        case THU: return "Thursday";
        case FRI: return "Friday";
        default:  return "Monday";
    }
}

string TimeSlot::toString() const {
    ostringstream oss;
    oss << dayToString()
        << "  " << setw(2) << setfill('0') << startHour << ":00"
        << " - " << setw(2) << endHour << ":00"
        << setfill(' ')
        << "  Room: " << room;
    return oss.str();
}

// ============================================================
//  GradeRecord
// ============================================================
GradeRecord::GradeRecord()
    : credits(0), grade(NOT_GRADED) {}

GradeRecord::GradeRecord(const string& cid, const string& cname,
                          int cr, Grade g, const string& sem)
    : courseID(cid), courseName(cname), credits(cr), grade(g), semester(sem) {}

double GradeRecord::gradePoints() const {
    switch(grade) {
        case GRADE_A:      return 4.0;
        case GRADE_B_PLUS: return 3.5;
        case GRADE_B:      return 3.0;
        case GRADE_C_PLUS: return 2.5;
        case GRADE_C:      return 2.0;
        case GRADE_D:      return 1.0;
        case GRADE_F:      return 0.0;
        default:           return 0.0;
    }
}

string GradeRecord::gradeString() const {
    switch(grade) {
        case GRADE_A:      return "A";
        case GRADE_B_PLUS: return "B+";
        case GRADE_B:      return "B";
        case GRADE_C_PLUS: return "C+";
        case GRADE_C:      return "C";
        case GRADE_D:      return "D";
        case GRADE_F:      return "F";
        default:           return "N/A";
    }
}

// ============================================================
//  User
// ============================================================
User::User() : role(STUDENT) {}

User::User(const string& id, const string& nm, const string& em,
           const string& pw, const string& ph, UserRole r)
    : userID(id), name(nm), email(em), password(pw), phone(ph), role(r) {}

bool User::changePassword(const string& oldPw, const string& newPw) {
    if (password != oldPw) {
        cout << "  [!] Incorrect current password.\n";
        return false;
    }
    if (newPw.length() < 6) {
        cout << "  [!] New password must be at least 6 characters.\n";
        return false;
    }
    password = newPw;
    return true;
}

ostream& operator<<(ostream& os, const User& u) {
    os << u.userID << " | " << u.name << " | " << u.email;
    return os;
}

// ============================================================
//  Course
// ============================================================
Course::Course()
    : credits(0), maxCapacity(0), currentEnrolled(0), isActive(true) {}

Course::Course(const string& cid, const string& cname, int cr, int cap,
               const string& dept, const string& desc, const string& sem)
    : courseID(cid), courseName(cname), credits(cr), maxCapacity(cap),
      currentEnrolled(0), department(dept), description(desc),
      semester(sem), isActive(true) {}

void Course::setInstructor(const string& iid, const string& iname) {
    instructorID   = iid;
    instructorName = iname;
}

void Course::displayInfo() const {
    ReportGenerator::printSeparator('-');
    cout << "  Course ID   : " << courseID   << "\n";
    cout << "  Name        : " << courseName << "\n";
    cout << "  Credits     : " << credits    << "\n";
    cout << "  Department  : " << department << "\n";
    cout << "  Instructor  : " << (instructorName.empty() ? "TBA" : instructorName) << "\n";
    cout << "  Semester    : " << semester   << "\n";
    cout << "  Enrolled    : " << currentEnrolled << "/" << maxCapacity << "\n";
    cout << "  Status      : " << (isActive ? "Active" : "Inactive") << "\n";
    cout << "  Description : " << description << "\n";
    if (!prerequisites.empty()) {
        cout << "  Prereqs     : ";
        for (int i = 0; i < (int)prerequisites.size(); i++) {
            if (i) cout << ", ";
            cout << prerequisites[i];
        }
        cout << "\n";
    }
    if (!timeSlots.empty()) {
        cout << "  Schedule    :\n";
        for (int i = 0; i < (int)timeSlots.size(); i++)
            cout << "    - " << timeSlots[i].toString() << "\n";
    }
}

void Course::displayCompact() const {
    string seats = to_string(currentEnrolled) + "/" + to_string(maxCapacity);
    string status = isFull() ? "FULL" : (isActive ? "Open" : "Closed");
    cout << "  " << left
         << setw(10) << courseID
         << setw(34) << courseName.substr(0, 32)
         << setw(4)  << credits
         << setw(10) << seats
         << status   << "\n";
}

ostream& operator<<(ostream& os, const Course& c) {
    os << c.courseID << " - " << c.courseName
       << " (" << c.credits << " cr)";
    return os;
}

// ============================================================
//  Timetable
// ============================================================
bool Timetable::hasClash(const Course& newCourse) const {
    for (int i = 0; i < (int)slots.size(); i++) {
        for (int j = 0; j < (int)newCourse.getTimeSlots().size(); j++) {
            if (slots[i].clashesWith(newCourse.getTimeSlots()[j]))
                return true;
        }
    }
    return false;
}

void Timetable::addCourse(const string& courseID,
                           const vector<TimeSlot>& ts) {
    for (int i = 0; i < (int)ts.size(); i++) {
        courseIDs.push_back(courseID);
        slots.push_back(ts[i]);
    }
}

void Timetable::removeCourse(const string& courseID) {
    vector<string>   newIDs;
    vector<TimeSlot> newSlots;
    for (int i = 0; i < (int)courseIDs.size(); i++) {
        if (courseIDs[i] != courseID) {
            newIDs.push_back(courseIDs[i]);
            newSlots.push_back(slots[i]);
        }
    }
    courseIDs = newIDs;
    slots     = newSlots;
}

void Timetable::display() const {
    if (courseIDs.empty()) {
        cout << "  Your timetable is empty.\n";
        return;
    }
    string dayNames[] = {"Monday","Tuesday","Wednesday","Thursday","Friday"};
    Day    dayVals[]  = {MON, TUE, WED, THU, FRI};
    for (int d = 0; d < 5; d++) {
        bool printed = false;
        for (int i = 0; i < (int)slots.size(); i++) {
            if (slots[i].day == dayVals[d]) {
                if (!printed) {
                    cout << "  " << dayNames[d] << ":\n";
                    printed = true;
                }
                cout << "    " << left << setw(10) << courseIDs[i]
                     << "  " << setw(2) << setfill('0') << slots[i].startHour
                     << ":00 - " << setw(2) << slots[i].endHour << ":00"
                     << setfill(' ')
                     << "  Room: " << slots[i].room << "\n";
            }
        }
    }
}

// Operator overloading: merge two timetables
Timetable Timetable::operator+(const Timetable& other) const {
    Timetable result;
    result.courseIDs = courseIDs;
    result.slots     = slots;
    for (int i = 0; i < (int)other.courseIDs.size(); i++) {
        result.courseIDs.push_back(other.courseIDs[i]);
        result.slots.push_back(other.slots[i]);
    }
    return result;
}
