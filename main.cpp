// ============================================================
//  main.cpp
//  FAST NUCES — University Course Registration System
//  OOP Lab Project | 2nd Semester | Spring 2025
//
//  Compile (Linux / Mac):
//    g++ -std=c++11 -Wall -o crs main.cpp core.cpp actors.cpp \
//        services.cpp university.cpp
//
//  Compile (Windows / MinGW):
//    g++ -std=c++11 -Wall -o crs.exe main.cpp core.cpp actors.cpp ^
//        services.cpp university.cpp
//
//  Run:
//    ./crs          (Linux/Mac)
//    crs.exe        (Windows)
//
//  Sample Login Credentials:
//    Student    : Roll No  = 25K-0001   Password = pass123
//    Instructor : Emp ID   = E001       Password = pass123
//    Admin      : User ID  = ADM001     Password = admin123
// ============================================================

#include "system.h"

int main() {
    UniversitySystem sys;
    sys.run();
    return 0;
}
