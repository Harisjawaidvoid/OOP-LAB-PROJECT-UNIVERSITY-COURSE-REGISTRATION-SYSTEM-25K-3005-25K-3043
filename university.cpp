// ============================================================
//  university.cpp UniversitySystem controller
// ============================================================
#include "system.h"

// ============================================================
//  Constructor / Destructor
// ============================================================
UniversitySystem::UniversitySystem()
    : currentUser(nullptr), running(true),
      semester("Spring-2025") {}

UniversitySystem::~UniversitySystem() {
    saveAll();
    delete currentUser;  // free dynamic memory
    currentUser = nullptr;
}

// ============================================================
//  Data helpers
// ============================================================
void UniversitySystem::loadAll() {
    try {
        bool ok = FileManager::loadStudents(students)
               && FileManager::loadInstructors(instructors)
               && FileManager::loadAdmins(admins)
               && FileManager::loadCourses(courses);
        if (ok) {
            FileManager::loadEnrollments(students, courses);
            FileManager::loadGrades(students);
            cout << "  Data loaded from files.\n";
        } else {
            cout << "  No saved data found. Initialising fresh database...\n";
            seedData();
        }
    } catch (const FileException& e) {
        cout << "  [!] File error: " << e.what() << "\n";
        cout << "  Starting fresh...\n";
        seedData();
    }
}

void UniversitySystem::saveAll() {
    FileManager::saveStudents(students);
    FileManager::saveInstructors(instructors);
    FileManager::saveAdmins(admins);
    FileManager::saveCourses(courses);
    FileManager::saveEnrollments(students);
    FileManager::saveGrades(students);
}

// ============================================================
//  Find helpers
// ============================================================
Student* UniversitySystem::findStudent(const string& id) {
    for (int i = 0; i < (int)students.size(); i++)
        if (students[i].getUserID()   == id ||
            students[i].getRollNumber()== id)
            return &students[i];
    return nullptr;
}

Instructor* UniversitySystem::findInstructor(const string& id) {
    for (int i = 0; i < (int)instructors.size(); i++)
        if (instructors[i].getUserID()    == id ||
            instructors[i].getEmployeeID()== id)
            return &instructors[i];
    return nullptr;
}

Admin* UniversitySystem::findAdmin(const string& id) {
    for (int i = 0; i < (int)admins.size(); i++)
        if (admins[i].getUserID() == id)
            return &admins[i];
    return nullptr;
}

Course* UniversitySystem::findCourse(const string& id) {
    for (int i = 0; i < (int)courses.size(); i++)
        if (courses[i].getCourseID() == id)
            return &courses[i];
    return nullptr;
}

// ============================================================
//  seedData — 100 students, 10 instructors, 1 admin, 12 courses
// ============================================================
void UniversitySystem::seedData() {
    // ---- Admin ----
    admins.push_back(Admin("ADM001","Dr. Imran Siddiqui",
        "imran@nu.edu.pk","admin123","0300-1111111","SuperAdmin","CS"));

    // ---- Instructors ----
    instructors.push_back(Instructor("INS001","E001","Dr. Ayesha Khan",
        "ayesha@nu.edu.pk","pass123","0301-2222222","CS","Assistant Professor","PhD CS",8));
    instructors.push_back(Instructor("INS002","E002","Dr. Bilal Ahmed",
        "bilal@nu.edu.pk","pass123","0302-3333333","CS","Associate Professor","PhD AI",12));
    instructors.push_back(Instructor("INS003","E003","Dr. Sana Malik",
        "sana@nu.edu.pk","pass123","0303-4444444","SE","Assistant Professor","PhD SE",5));
    instructors.push_back(Instructor("INS004","E004","Prof. Tariq Hussain",
        "tariq@nu.edu.pk","pass123","0304-5555555","CS","Lecturer","MS DS",3));
    instructors.push_back(Instructor("INS005","E005","Dr. Zara Fatima",
        "zara@nu.edu.pk","pass123","0305-6666666","CS","Assistant Professor","PhD Networks",7));
    instructors.push_back(Instructor("INS006","E006","Prof. Usman Raza",
        "usman@nu.edu.pk","pass123","0306-7777777","SE","Lecturer","MS SE",4));
    instructors.push_back(Instructor("INS007","E007","Dr. Hira Baig",
        "hira@nu.edu.pk","pass123","0307-8888888","CS","Associate Professor","PhD DB",10));
    instructors.push_back(Instructor("INS008","E008","Prof. Asad Mehmood",
        "asad@nu.edu.pk","pass123","0308-9999999","CS","Lecturer","MS Algorithms",2));
    instructors.push_back(Instructor("INS009","E009","Dr. Nadia Qureshi",
        "nadia@nu.edu.pk","pass123","0309-1234567","SE","Assistant Professor","PhD HCI",6));
    instructors.push_back(Instructor("INS010","E010","Prof. Kamran Shah",
        "kamran@nu.edu.pk","pass123","0310-2345678","CS","Lecturer","MS Networks",3));

    // ---- Courses ----
    Course c1("CS101","Programming Fundamentals",3,40,"CS",
              "Introduction to C++ programming",semester);
    c1.setInstructor("INS001","Dr. Ayesha Khan");
    c1.addTimeSlot(TimeSlot(MON, 8,10,"CR-101"));
    c1.addTimeSlot(TimeSlot(WED, 8,10,"CR-101"));

    Course c2("CS201","Object Oriented Programming",3,40,"CS",
              "OOP in C++",semester);
    c2.addPrerequisite("CS101");
    c2.setInstructor("INS001","Dr. Ayesha Khan");
    c2.addTimeSlot(TimeSlot(TUE,10,12,"CR-102"));
    c2.addTimeSlot(TimeSlot(THU,10,12,"CR-102"));

    Course c3("CS301","Data Structures",3,35,"CS",
              "Arrays, Linked Lists, Trees, Graphs",semester);
    c3.addPrerequisite("CS201");
    c3.setInstructor("INS002","Dr. Bilal Ahmed");
    c3.addTimeSlot(TimeSlot(MON,12,14,"CR-201"));
    c3.addTimeSlot(TimeSlot(WED,12,14,"CR-201"));

    Course c4("CS401","Design & Analysis of Algorithms",3,35,"CS",
              "Sorting, Searching, Complexity",semester);
    c4.addPrerequisite("CS301");
    c4.setInstructor("INS008","Prof. Asad Mehmood");
    c4.addTimeSlot(TimeSlot(TUE,14,16,"CR-202"));
    c4.addTimeSlot(TimeSlot(THU,14,16,"CR-202"));

    Course c5("CS501","Database Systems",3,40,"CS",
              "SQL and Relational Database Design",semester);
    c5.addPrerequisite("CS201");
    c5.setInstructor("INS007","Dr. Hira Baig");
    c5.addTimeSlot(TimeSlot(MON,10,12,"CR-301"));
    c5.addTimeSlot(TimeSlot(WED,10,12,"CR-301"));

    Course c6("CS601","Operating Systems",3,35,"CS",
              "Processes, Memory, I/O Management",semester);
    c6.addPrerequisite("CS301");
    c6.setInstructor("INS002","Dr. Bilal Ahmed");
    c6.addTimeSlot(TimeSlot(TUE, 8,10,"CR-302"));
    c6.addTimeSlot(TimeSlot(THU, 8,10,"CR-302"));

    Course c7("CS701","Computer Networks",3,35,"CS",
              "TCP/IP, Routing and Network Security",semester);
    c7.addPrerequisite("CS601");
    c7.setInstructor("INS005","Dr. Zara Fatima");
    c7.addTimeSlot(TimeSlot(MON,14,16,"CR-401"));
    c7.addTimeSlot(TimeSlot(WED,14,16,"CR-401"));

    Course c8("CS801","Artificial Intelligence",3,30,"CS",
              "Search Algorithms, ML Basics",semester);
    c8.addPrerequisite("CS401");
    c8.setInstructor("INS002","Dr. Bilal Ahmed");
    c8.addTimeSlot(TimeSlot(TUE,12,14,"CR-402"));
    c8.addTimeSlot(TimeSlot(THU,12,14,"CR-402"));

    Course c9("SE201","Software Engineering",3,40,"SE",
              "SDLC, Agile, UML Diagrams",semester);
    c9.addPrerequisite("CS201");
    c9.setInstructor("INS003","Dr. Sana Malik");
    c9.addTimeSlot(TimeSlot(MON, 8,10,"CR-501"));
    c9.addTimeSlot(TimeSlot(FRI, 8,10,"CR-501"));

    Course c10("SE301","Software Design & Architecture",3,35,"SE",
               "Design Patterns, Architecture Styles",semester);
    c10.addPrerequisite("SE201");
    c10.setInstructor("INS006","Prof. Usman Raza");
    c10.addTimeSlot(TimeSlot(TUE, 8,10,"CR-502"));
    c10.addTimeSlot(TimeSlot(FRI,10,12,"CR-502"));

    Course c11("GE101","Calculus & Analytical Geometry",3,50,"Math",
               "Limits, Derivatives, Integrals",semester);
    c11.setInstructor("INS004","Prof. Tariq Hussain");
    c11.addTimeSlot(TimeSlot(MON,16,18,"LH-001"));
    c11.addTimeSlot(TimeSlot(WED,16,18,"LH-001"));

    Course c12("GE201","Linear Algebra",3,50,"Math",
               "Matrices, Vectors, Eigenvalues",semester);
    c12.addPrerequisite("GE101");
    c12.setInstructor("INS004","Prof. Tariq Hussain");
    c12.addTimeSlot(TimeSlot(TUE,16,18,"LH-002"));
    c12.addTimeSlot(TimeSlot(THU,16,18,"LH-002"));

    courses.push_back(c1);  courses.push_back(c2);
    courses.push_back(c3);  courses.push_back(c4);
    courses.push_back(c5);  courses.push_back(c6);
    courses.push_back(c7);  courses.push_back(c8);
    courses.push_back(c9);  courses.push_back(c10);
    courses.push_back(c11); courses.push_back(c12);

    // Assign courses to instructors
    findInstructor("INS001")->assignCourse("CS101");
    findInstructor("INS001")->assignCourse("CS201");
    findInstructor("INS002")->assignCourse("CS301");
    findInstructor("INS002")->assignCourse("CS601");
    findInstructor("INS002")->assignCourse("CS801");
    findInstructor("INS003")->assignCourse("SE201");
    findInstructor("INS004")->assignCourse("GE101");
    findInstructor("INS004")->assignCourse("GE201");
    findInstructor("INS005")->assignCourse("CS701");
    findInstructor("INS006")->assignCourse("SE301");
    findInstructor("INS007")->assignCourse("CS501");
    findInstructor("INS008")->assignCourse("CS401");

    // ---- 100 Students ----
    struct SeedS {
        const char* uid; const char* rn; const char* name;
        const char* prog; int sem; const char* sec;
        double cgpa; bool fee;
    };

    SeedS sd[] = {
        // Sem 1 BS-CS A (001-015)
        {"STU001","25K-0001","Ali Hassan",        "BS-CS",1,"A",3.8,true},
        {"STU002","25K-0002","Sara Zafar",         "BS-CS",1,"A",3.5,true},
        {"STU003","25K-0003","Hamza Tariq",        "BS-CS",1,"A",3.2,true},
        {"STU004","25K-0004","Zainab Noor",        "BS-CS",1,"A",2.9,true},
        {"STU005","25K-0005","Umar Farooq",        "BS-CS",1,"A",3.7,true},
        {"STU006","25K-0006","Maryam Riaz",        "BS-CS",1,"A",3.4,true},
        {"STU007","25K-0007","Bilal Akhtar",       "BS-CS",1,"A",3.1,true},
        {"STU008","25K-0008","Hina Shahid",        "BS-CS",1,"A",2.8,false},
        {"STU009","25K-0009","Faraz Qureshi",      "BS-CS",1,"A",3.6,true},
        {"STU010","25K-0010","Nida Asif",          "BS-CS",1,"A",3.3,true},
        {"STU011","25K-0011","Sohail Ahmed",       "BS-CS",1,"A",3.0,true},
        {"STU012","25K-0012","Laiba Waseem",       "BS-CS",1,"A",2.7,true},
        {"STU013","25K-0013","Danish Mehmood",     "BS-CS",1,"A",3.9,true},
        {"STU014","25K-0014","Areeba Karim",       "BS-CS",1,"A",3.6,true},
        {"STU015","25K-0015","Talha Butt",         "BS-CS",1,"A",3.3,true},
        // Sem 1 BS-CS B (016-030)
        {"STU016","25K-0016","Iqra Mahmood",       "BS-CS",1,"B",3.0,true},
        {"STU017","25K-0017","Waleed Siddiqui",    "BS-CS",1,"B",2.7,true},
        {"STU018","25K-0018","Sadia Pervez",       "BS-CS",1,"B",3.5,true},
        {"STU019","25K-0019","Junaid Malik",       "BS-CS",1,"B",3.2,true},
        {"STU020","25K-0020","Kiran Yousaf",       "BS-CS",1,"B",2.9,false},
        {"STU021","25K-0021","Muneeb Iqbal",       "BS-CS",1,"B",3.8,true},
        {"STU022","25K-0022","Rabia Imran",        "BS-CS",1,"B",3.5,true},
        {"STU023","25K-0023","Shahzaib Rauf",      "BS-CS",1,"B",3.2,true},
        {"STU024","25K-0024","Aimen Zahid",        "BS-CS",1,"B",2.9,true},
        {"STU025","25K-0025","Nabeel Shah",        "BS-CS",1,"B",3.7,true},
        {"STU026","25K-0026","Tooba Nasir",        "BS-CS",1,"B",3.4,true},
        {"STU027","25K-0027","Osama Baig",         "BS-CS",1,"B",3.1,true},
        {"STU028","25K-0028","Fatima Hafeez",      "BS-CS",1,"B",2.8,true},
        {"STU029","25K-0029","Taha Mirza",         "BS-CS",1,"B",3.6,false},
        {"STU030","25K-0030","Mehwish Rehman",     "BS-CS",1,"B",3.3,true},
        // Sem 2 BS-CS (031-050)
        {"STU031","25K-0031","Arslan Cheema",      "BS-CS",2,"A",3.8,true},
        {"STU032","25K-0032","Mariam Saeed",       "BS-CS",2,"A",3.5,true},
        {"STU033","25K-0033","Zohaib Ullah",       "BS-CS",2,"A",3.2,true},
        {"STU034","25K-0034","Noor ul Ain",        "BS-CS",2,"A",2.9,true},
        {"STU035","25K-0035","Adnan Raza",         "BS-CS",2,"A",3.7,true},
        {"STU036","25K-0036","Samra Javaid",       "BS-CS",2,"A",3.4,true},
        {"STU037","25K-0037","Faizan Latif",       "BS-CS",2,"A",3.1,false},
        {"STU038","25K-0038","Nimra Anwar",        "BS-CS",2,"B",2.8,true},
        {"STU039","25K-0039","Kamran Javed",       "BS-CS",2,"B",3.6,true},
        {"STU040","25K-0040","Tayyaba Aziz",       "BS-CS",2,"B",3.3,true},
        {"STU041","25K-0041","Asad Ullah",         "BS-CS",2,"B",3.0,true},
        {"STU042","25K-0042","Mahnoor Zia",        "BS-CS",2,"B",2.7,true},
        {"STU043","25K-0043","Qasim Ali",          "BS-CS",2,"B",3.9,true},
        {"STU044","25K-0044","Eman Shafiq",        "BS-CS",2,"A",3.6,true},
        {"STU045","25K-0045","Jawad Anwar",        "BS-CS",2,"A",3.3,true},
        {"STU046","25K-0046","Rida Imtiaz",        "BS-CS",2,"A",3.0,true},
        {"STU047","25K-0047","Mohsin Kamal",       "BS-CS",2,"B",2.7,false},
        {"STU048","25K-0048","Bisma Zafar",        "BS-CS",2,"B",3.5,true},
        {"STU049","25K-0049","Abubakar Khalid",    "BS-CS",2,"A",3.2,true},
        {"STU050","25K-0050","Sumbul Arif",        "BS-CS",2,"B",2.9,true},
        // Sem 3-4 BS-CS (051-070)
        {"STU051","25K-0051","Hassan Nawaz",       "BS-CS",3,"A",3.8,true},
        {"STU052","25K-0052","Amna Sajid",         "BS-CS",3,"A",3.5,true},
        {"STU053","25K-0053","Yasir Mehmood",      "BS-CS",3,"A",3.2,true},
        {"STU054","25K-0054","Uzma Tariq",         "BS-CS",3,"A",2.9,true},
        {"STU055","25K-0055","Saad Iqbal",         "BS-CS",3,"B",3.7,true},
        {"STU056","25K-0056","Sana Ilyas",         "BS-CS",3,"B",3.4,false},
        {"STU057","25K-0057","Basit Rehman",       "BS-CS",3,"B",3.1,true},
        {"STU058","25K-0058","Hafsa Iqbal",        "BS-CS",3,"A",2.8,true},
        {"STU059","25K-0059","Khurram Shehzad",    "BS-CS",4,"A",3.6,true},
        {"STU060","25K-0060","Zara Naseem",        "BS-CS",4,"B",3.3,true},
        {"STU061","25K-0061","Usman Tariq",        "BS-CS",4,"A",3.0,true},
        {"STU062","25K-0062","Huma Zaheer",        "BS-CS",4,"B",2.7,true},
        {"STU063","25K-0063","Waqas Gulzar",       "BS-CS",4,"A",3.9,true},
        {"STU064","25K-0064","Madiha Javed",       "BS-CS",4,"B",3.6,true},
        {"STU065","25K-0065","Siraj Ul Haq",       "BS-CS",3,"A",3.3,true},
        {"STU066","25K-0066","Anum Chaudhry",      "BS-CS",3,"B",3.0,false},
        {"STU067","25K-0067","Imran Bashir",       "BS-CS",4,"A",2.7,true},
        {"STU068","25K-0068","Sadia Noor",         "BS-CS",4,"B",3.5,true},
        {"STU069","25K-0069","Nadeem Akhtar",      "BS-CS",3,"A",3.2,true},
        {"STU070","25K-0070","Aroha Saleem",       "BS-CS",3,"B",2.9,true},
        // BS-SE (071-085)
        {"STU071","25K-0071","Farheen Gul",        "BS-SE",1,"A",3.8,true},
        {"STU072","25K-0072","Shaheer Ahmad",      "BS-SE",1,"A",3.5,true},
        {"STU073","25K-0073","Nazia Perveen",      "BS-SE",1,"A",3.2,true},
        {"STU074","25K-0074","Hamid Raza",         "BS-SE",1,"B",2.9,true},
        {"STU075","25K-0075","Irum Sattar",        "BS-SE",1,"B",3.7,true},
        {"STU076","25K-0076","Farrukh Baig",       "BS-SE",2,"A",3.4,false},
        {"STU077","25K-0077","Lubna Hussain",      "BS-SE",2,"A",3.1,true},
        {"STU078","25K-0078","Owais Siddiqui",     "BS-SE",2,"B",2.8,true},
        {"STU079","25K-0079","Zunaira Malik",      "BS-SE",2,"B",3.6,true},
        {"STU080","25K-0080","Rehan Pervaiz",      "BS-SE",3,"A",3.3,true},
        {"STU081","25K-0081","Amina Shabbir",      "BS-SE",3,"A",3.0,true},
        {"STU082","25K-0082","Zeeshan Iqbal",      "BS-SE",3,"B",2.7,true},
        {"STU083","25K-0083","Haleema Tahir",      "BS-SE",3,"B",3.9,true},
        {"STU084","25K-0084","Shahbaz Arshad",     "BS-SE",4,"A",3.6,false},
        {"STU085","25K-0085","Noor Fatima",        "BS-SE",4,"B",3.3,true},
        // Senior BS-CS (086-100)
        {"STU086","25K-0086","Waqar Hussain",      "BS-CS",5,"A",3.0,true},
        {"STU087","25K-0087","Iqra Shehzadi",      "BS-CS",5,"B",2.7,true},
        {"STU088","25K-0088","Azeem Khan",         "BS-CS",5,"A",3.5,true},
        {"STU089","25K-0089","Palwasha Aman",      "BS-CS",5,"B",3.2,true},
        {"STU090","25K-0090","Sarfraz Ahmad",      "BS-CS",6,"A",2.9,true},
        {"STU091","25K-0091","Sundas Riaz",        "BS-CS",6,"B",3.8,true},
        {"STU092","25K-0092","Rizwan Alam",        "BS-CS",6,"A",3.5,false},
        {"STU093","25K-0093","Tasmia Latif",       "BS-CS",6,"B",3.2,true},
        {"STU094","25K-0094","Noman Ahsan",        "BS-CS",7,"A",2.9,true},
        {"STU095","25K-0095","Sobia Wasif",        "BS-CS",7,"B",3.7,true},
        {"STU096","25K-0096","Mansoor Elahi",      "BS-CS",7,"A",3.4,true},
        {"STU097","25K-0097","Rukhsana Bibi",      "BS-CS",7,"B",3.1,true},
        {"STU098","25K-0098","Awais Zubair",       "BS-CS",8,"A",2.8,true},
        {"STU099","25K-0099","Kinza Waheed",       "BS-CS",8,"B",3.6,false},
        {"STU100","25K-0100","Shahzad Anwar",      "BS-CS",8,"A",3.3,true}
    };
    int count = sizeof(sd)/sizeof(sd[0]);

    // Grade pools for seeding historical records
    Grade gPool[] = {GRADE_A, GRADE_B_PLUS, GRADE_B, GRADE_B_PLUS,
                     GRADE_A, GRADE_C_PLUS, GRADE_B, GRADE_A};
    int gi = 0;

    for (int i = 0; i < count; i++) {
        Student s(sd[i].uid, sd[i].rn, sd[i].name,
                  string(sd[i].name) + "@nu.edu.pk",
                  "pass123","0300-0000000",
                  sd[i].prog, sd[i].sem, sd[i].sec);
        s.setCGPA(sd[i].cgpa);
        s.setFeeCleared(sd[i].fee);

        // Seed completed courses based on semester
        if (sd[i].sem >= 2)
            s.addGradeRecord(GradeRecord("CS101","Programming Fundamentals",
                                          3, gPool[gi++%8],"Fall-2024"));
        if (sd[i].sem >= 3)
            s.addGradeRecord(GradeRecord("CS201","Object Oriented Programming",
                                          3, gPool[gi++%8],"Spring-2024"));
        if (sd[i].sem >= 4)
            s.addGradeRecord(GradeRecord("CS301","Data Structures",
                                          3, gPool[gi++%8],"Fall-2023"));
        if (sd[i].sem >= 5)
            s.addGradeRecord(GradeRecord("CS401","Design & Analysis of Algorithms",
                                          3, gPool[gi++%8],"Spring-2023"));
        if (sd[i].sem >= 5)
            s.addGradeRecord(GradeRecord("CS501","Database Systems",
                                          3, gPool[gi++%8],"Spring-2023"));
        if (sd[i].sem >= 6)
            s.addGradeRecord(GradeRecord("CS601","Operating Systems",
                                          3, gPool[gi++%8],"Fall-2022"));
        if (sd[i].sem >= 6 && string(sd[i].prog) == "BS-SE")
            s.addGradeRecord(GradeRecord("SE201","Software Engineering",
                                          3, gPool[gi++%8],"Spring-2024"));
        s.recalcCGPA();
        students.push_back(s);
    }

    saveAll();
    cout << "  Seeded: " << students.size()    << " students, "
                         << instructors.size()  << " instructors, "
                         << courses.size()      << " courses.\n";
}

// ============================================================
//  Login
// ============================================================
User* UniversitySystem::tryLogin(int role, const string& id,
                                  const string& pw) {
    // Dynamic memory allocation (new) — freed with delete after logout
    if (role == 1) {
        Student* s = findStudent(id);
        if (s && s->authenticate(pw)) {
            Student* dynUser = new Student(*s);  // allocate on heap
            return dynUser;
        }
    } else if (role == 2) {
        Instructor* i = findInstructor(id);
        if (i && i->authenticate(pw)) {
            Instructor* dynUser = new Instructor(*i);  // allocate on heap
            return dynUser;
        }
    } else if (role == 3) {
        Admin* a = findAdmin(id);
        if (a && a->authenticate(pw)) {
            Admin* dynUser = new Admin(*a);  // allocate on heap
            return dynUser;
        }
    }
    return nullptr;
}

// ============================================================
//  Main run loop
// ============================================================
void UniversitySystem::run() {
    // Create data directory
#ifdef _WIN32
    system("mkdir data 2>nul");
#else
    system("mkdir -p data");
#endif
    loadAll();

    while (running) {
        Utils::clearScreen();
        ReportGenerator::printSeparator('=');
        cout << Utils::centerStr("FAST NUCES KARACHI",62)              << "\n";
        cout << Utils::centerStr("University Course Registration System",62) << "\n";
        cout << Utils::centerStr("Spring 2025",62)                     << "\n";
        ReportGenerator::printSeparator('=');
        cout << "\n  [1] Student Login\n";
        cout << "  [2] Instructor Login\n";
        cout << "  [3] Admin Login\n";
        cout << "  [0] Exit\n";
        ReportGenerator::printSeparator('-');

        int choice = Utils::getInt("Choice: ", 0, 3);
        if (choice == 0) { running = false; break; }

        string id = Utils::getLine("Enter ID / Roll Number : ");
        string pw = Utils::getLine("Enter Password         : ");

        currentUser = tryLogin(choice, id, pw);
        if (!currentUser) {
            cout << "\n  [!] Invalid credentials. Please try again.\n";
            Utils::pause();
            continue;
        }

        cout << "\n  Login successful! Welcome, "
             << currentUser->getName() << ".\n";
        Utils::pause();

        if (choice == 1) studentMenu(dynamic_cast<Student*>(currentUser));
        else if (choice == 2) instructorMenu(dynamic_cast<Instructor*>(currentUser));
        else adminMenu(dynamic_cast<Admin*>(currentUser));

        delete currentUser;   // free heap memory (dynamic memory management)
        currentUser = nullptr;
    }

    cout << "\n  Thank you for using FAST NUCES Registration System.\n\n";
}

// ============================================================
//  Student menu
// ============================================================
void UniversitySystem::studentMenu(Student* s) {
    int ch;
    do {
        Utils::clearScreen();
        s->displayMenu();
        ch = Utils::getInt("", 0, 7);
        Utils::clearScreen();
        switch(ch) {
            case 1: doEnroll(s);                          break;
            case 2: doDrop(s);                            break;
            case 3: doViewSchedule(s);                    break;
            case 4: doViewTranscript(s);                  break;
            case 5: showOpenCourses();                    break;
            case 6: s->displayInfo();                     break;
            case 7: doChangePw(s);                        break;
            case 0: saveAll();
                    cout << "  Logged out.\n"; break;
        }
        if (ch != 0) Utils::pause();
    } while (ch != 0);
}

void UniversitySystem::doEnroll(Student* s) {
    showOpenCourses();
    string cid = Utils::getLine("\nCourse ID to enroll (0 = cancel): ");
    if (cid == "0") return;
    Course* c = findCourse(cid);
    if (!c) { cout << "  [!] Course not found.\n"; return; }
    try {
        if (Registration::enrollStudent(*s, *c, courses))
            saveAll();
    } catch (const PrerequisiteException& e) {
        cout << "\n  [!] " << e.what() << "\n";
    } catch (const CreditLimitException& e) {
        cout << "\n  [!] " << e.what() << "\n";
    } catch (const TimetableClashException& e) {
        cout << "\n  [!] " << e.what() << "\n";
    } catch (const FeeException& e) {
        cout << "\n  [!] " << e.what() << "\n";
    } catch (const RegistrationException& e) {
        cout << "\n  [!] " << e.what() << "\n";
    }
}

void UniversitySystem::doDrop(Student* s) {
    s->displayEnrolledCourses(courses);
    string cid = Utils::getLine("\nCourse ID to drop (0 = cancel): ");
    if (cid == "0") return;
    Course* c = findCourse(cid);
    if (!c) { cout << "  [!] Course not found.\n"; return; }
    try {
        if (Registration::dropCourse(*s, *c))
            saveAll();
    } catch (const RegistrationException& e) {
        cout << "\n  [!] " << e.what() << "\n";
    }
}

void UniversitySystem::doViewSchedule(Student* s) {
    ReportGenerator::printTitle("MY TIMETABLE");
    s->displayEnrolledCourses(courses);
    cout << "\n";
    ReportGenerator::printSeparator('-');
    cout << "  WEEKLY SCHEDULE:\n";
    s->getTimetable().display();
}

void UniversitySystem::doViewTranscript(Student* s) {
    s->displayTranscript();
}

void UniversitySystem::doChangePw(User* u) {
    string op = Utils::getLine("Current password : ");
    string np = Utils::getLine("New password     : ");
    string cp = Utils::getLine("Confirm password : ");
    if (np != cp) { cout << "  [!] Passwords do not match.\n"; return; }
    if (u->changePassword(op, np)) {
        cout << "  [+] Password changed successfully.\n";
        saveAll();
    }
}

// ============================================================
//  Instructor menu
// ============================================================
void UniversitySystem::instructorMenu(Instructor* ins) {
    int ch;
    do {
        Utils::clearScreen();
        ins->displayMenu();
        ch = Utils::getInt("", 0, 5);
        Utils::clearScreen();
        switch(ch) {
            case 1: doViewMyCourses(ins);   break;
            case 2: doViewRoster(ins);      break;
            case 3: doGradeStudents(ins);   break;
            case 4: ins->displayInfo();     break;
            case 5: doChangePw(ins);        break;
            case 0: saveAll();
                    cout << "  Logged out.\n"; break;
        }
        if (ch != 0) Utils::pause();
    } while (ch != 0);
}

void UniversitySystem::doViewMyCourses(Instructor* ins) {
    ins->displayAssignedCourses(courses);
}

void UniversitySystem::doViewRoster(Instructor* ins) {
    ins->displayAssignedCourses(courses);
    string cid = Utils::getLine("\nCourse ID to view roster: ");
    if (!ins->isTeaching(cid)) {
        cout << "  [!] You are not assigned to this course.\n"; return;
    }
    ins->displayRoster(cid, students);
}

void UniversitySystem::doGradeStudents(Instructor* ins) {
    ReportGenerator::printTitle("GRADE A STUDENT");
    ins->displayAssignedCourses(courses);
    string cid = Utils::getLine("\nCourse ID: ");
    if (!ins->isTeaching(cid)) {
        cout << "  [!] You do not teach this course.\n"; return;
    }
    string rn = Utils::getLine("Student Roll Number: ");
    Student* s = findStudent(rn);
    if (!s) { cout << "  [!] Student not found.\n"; return; }
    if (!s->isEnrolledIn(cid)) {
        cout << "  [!] Student not enrolled in " << cid << ".\n"; return;
    }
    cout << "\n  [1] A    [2] B+   [3] B\n";
    cout << "  [4] C+   [5] C    [6] D    [7] F\n";
    int gc = Utils::getInt("Select grade: ", 1, 7);
    Grade g = static_cast<Grade>(gc - 1);
    if (Registration::gradeStudent(*s, cid, g, semester, courses)) {
        cout << "  [+] Grade saved for " << s->getName() << ".\n";
        saveAll();
    }
}

// ============================================================
//  Admin menu
// ============================================================
void UniversitySystem::adminMenu(Admin* a) {
    int ch;
    do {
        Utils::clearScreen();
        a->displayMenu();
        ch = Utils::getInt("", 0, 12);
        Utils::clearScreen();
        switch(ch) {
            case 1:  doAddCourse();         break;
            case 2:  doRemoveCourse();      break;
            case 3:  doViewAllCourses();    break;
            case 4:  doAssignInstructor();  break;
            case 5:  doAddStudent();        break;
            case 6:  doViewAllStudents();   break;
            case 7:  doManageFees();        break;
            case 8:  doAddInstructor();     break;
            case 9:  doReports();           break;
            case 10: doBroadcast();         break;
            case 11: a->displayInfo();      break;
            case 12: doChangePw(a);         break;
            case 0:  saveAll();
                     cout << "  Logged out.\n"; break;
        }
        if (ch != 0) Utils::pause();
    } while (ch != 0);
}

void UniversitySystem::doAddCourse() {
    ReportGenerator::printTitle("ADD NEW COURSE");
    string cid  = Utils::getLine("Course ID      : ");
    if (findCourse(cid)) { cout << "  [!] Course ID already exists.\n"; return; }
    string cnm  = Utils::getLine("Course Name    : ");
    int    cr   = Utils::getInt("Credits (1-4)  : ", 1, 4);
    int    cap  = Utils::getInt("Capacity       : ", 1, 100);
    string dept = Utils::getLine("Department     : ");
    string desc = Utils::getLine("Description    : ");
    courses.push_back(Course(cid, cnm, cr, cap, dept, desc, semester));
    cout << "  [+] Course '" << cnm << "' added.\n";
    saveAll();
}

void UniversitySystem::doRemoveCourse() {
    showAllCourses();
    string cid = Utils::getLine("\nCourse ID to remove (0 = cancel): ");
    if (cid == "0") return;
    vector<Course> updated;
    bool found = false;
    for (int i = 0; i < (int)courses.size(); i++) {
        if (courses[i].getCourseID() == cid) { found = true; continue; }
        updated.push_back(courses[i]);
    }
    if (found) { courses = updated; cout << "  [-] Course removed.\n"; saveAll(); }
    else cout << "  [!] Course not found.\n";
}

void UniversitySystem::doViewAllCourses() {
    showAllCourses();
}

void UniversitySystem::doAssignInstructor() {
    showAllCourses();
    string cid = Utils::getLine("\nCourse ID: ");
    Course* c = findCourse(cid);
    if (!c) { cout << "  [!] Course not found.\n"; return; }

    ReportGenerator::printTitle("INSTRUCTORS");
    vector<int> w = {8,28,18};
    Utils::tableHeader({"Emp ID","Name","Designation"}, w);
    for (int i = 0; i < (int)instructors.size(); i++)
        Utils::tableRow({instructors[i].getEmployeeID(),
                         instructors[i].getName().substr(0,26),
                         instructors[i].getDesignation()}, w);
    Utils::tableSep(w);

    string eid = Utils::getLine("\nInstructor Employee ID: ");
    Instructor* ins = findInstructor(eid);
    if (!ins) { cout << "  [!] Instructor not found.\n"; return; }
    c->setInstructor(ins->getUserID(), ins->getName());
    ins->assignCourse(cid);
    cout << "  [+] " << ins->getName() << " assigned to " << cid << ".\n";
    saveAll();
}

void UniversitySystem::doAddStudent() {
    ReportGenerator::printTitle("ADD NEW STUDENT");
    string rn = Utils::getLine("Roll Number (25K-XXXX): ");
    if (!Registration::validateRollNumber(rn)) {
        cout << "  [!] Invalid roll number format. Must be 25K-XXXX.\n"; return;
    }
    if (findStudent(rn)) {
        cout << "  [!] Roll number already exists.\n"; return;
    }
    string nm   = Utils::getLine("Full Name   : ");
    string em   = Utils::getLine("Email       : ");
    string ph   = Utils::getLine("Phone       : ");
    string prog = Utils::getLine("Program (BS-CS/BS-SE): ");
    int    sem  = Utils::getInt("Semester    : ", 1, 8);
    string sec  = Utils::getLine("Section (A/B): ");

    string uid = "STU" + to_string((int)students.size() + 1);
    students.push_back(Student(uid, rn, nm, em, "pass123", ph, prog, sem, sec));
    cout << "  [+] Student " << nm << " added. Default password: pass123\n";
    saveAll();
}

void UniversitySystem::doViewAllStudents() {
    ReportGenerator::printTitle("ALL STUDENTS (" + to_string(students.size()) + ")");
    vector<int> w = {14,26,8,4,4,6,8};
    Utils::tableHeader({"Roll No","Name","Program","Sem","Sec","CGPA","Fee"}, w);
    for (int i = 0; i < (int)students.size(); i++) {
        ostringstream cgpaS;
        cgpaS << fixed << setprecision(2) << students[i].getCGPA();
        Utils::tableRow({students[i].getRollNumber(),
                         students[i].getName().substr(0,24),
                         students[i].getProgram(),
                         to_string(students[i].getSemester()),
                         students[i].getSection(),
                         cgpaS.str(),
                         students[i].getFeeCleared() ? "OK" : "PEND"}, w);
    }
    Utils::tableSep(w);
}

void UniversitySystem::doManageFees() {
    ReportGenerator::printTitle("PENDING FEE STATUS");
    vector<int> w = {14,26,8};
    Utils::tableHeader({"Roll No","Name","Program"}, w);
    int cnt = 0;
    for (int i = 0; i < (int)students.size(); i++) {
        if (!students[i].getFeeCleared()) {
            Utils::tableRow({students[i].getRollNumber(),
                             students[i].getName().substr(0,24),
                             students[i].getProgram()}, w);
            cnt++;
        }
    }
    Utils::tableSep(w);
    if (cnt == 0) { cout << "  All fees are cleared!\n"; return; }
    string rn = Utils::getLine("\nRoll number to mark cleared (0 = cancel): ");
    if (rn == "0") return;
    Student* s = findStudent(rn);
    if (s) { s->setFeeCleared(true);
             cout << "  [+] Fee cleared for " << s->getName() << ".\n";
             saveAll(); }
    else cout << "  [!] Student not found.\n";
}

void UniversitySystem::doAddInstructor() {
    ReportGenerator::printTitle("ADD NEW INSTRUCTOR");
    string nm    = Utils::getLine("Full Name       : ");
    string em    = Utils::getLine("Email           : ");
    string ph    = Utils::getLine("Phone           : ");
    string dept  = Utils::getLine("Department      : ");
    string desig = Utils::getLine("Designation     : ");
    string qual  = Utils::getLine("Qualification   : ");
    int    yoe   = Utils::getInt("Years of Exp    : ", 0, 40);

    string uid = "INS" + to_string((int)instructors.size() + 1);
    string eid = "E"   + to_string(100 + (int)instructors.size() + 1);
    instructors.push_back(
        Instructor(uid,eid,nm,em,"pass123",ph,dept,desig,qual,yoe));
    cout << "  [+] Instructor added. Emp ID: " << eid
         << "  Default password: pass123\n";
    saveAll();
}

void UniversitySystem::doReports() {
    ReportGenerator::printTitle("REPORTS MENU");
    cout << "  [1] Course Enrollment Report\n";
    cout << "  [2] Top 10 Students by CGPA\n";
    cout << "  [3] Instructor Workload Report\n";
    cout << "  [4] Department Report\n";
    int ch = Utils::getInt("Select: ", 1, 4);
    cout << "\n";
    switch(ch) {
        case 1: ReportGenerator::courseEnrollmentReport(courses, students); break;
        case 2: ReportGenerator::topStudentsReport(students, 10);           break;
        case 3: ReportGenerator::instructorReport(instructors, courses);    break;
        case 4: ReportGenerator::departmentReport(courses);                 break;
    }
}

void UniversitySystem::doBroadcast() {
    ReportGenerator::printTitle("BROADCAST MESSAGE");
    string msg = Utils::getLine("Message to display for all students:\n  > ");
    cout << "\n  [Broadcast] \"" << msg << "\"\n";
    cout << "  This message has been logged. ("
         << students.size() << " students notified in a real email system.)\n";
}

void UniversitySystem::showAllCourses() const {
    ReportGenerator::printTitle("ALL COURSES");
    cout << "  " << left << setw(10) << "ID"
         << setw(34) << "Name"
         << setw(4)  << "Cr"
         << setw(10) << "Seats"
         << "Status\n";
    ReportGenerator::printSeparator('-');
    for (int i = 0; i < (int)courses.size(); i++)
        courses[i].displayCompact();
    ReportGenerator::printSeparator('-');
}

void UniversitySystem::showOpenCourses() const {
    ReportGenerator::printTitle("OPEN COURSES");
    cout << "  " << left << setw(10) << "ID"
         << setw(34) << "Name"
         << setw(4)  << "Cr"
         << setw(10) << "Seats"
         << "Status\n";
    ReportGenerator::printSeparator('-');
    for (int i = 0; i < (int)courses.size(); i++)
        if (courses[i].getIsActive() && !courses[i].isFull())
            courses[i].displayCompact();
    ReportGenerator::printSeparator('-');
}
