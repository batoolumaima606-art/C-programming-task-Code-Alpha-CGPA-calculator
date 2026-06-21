#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

struct Course {
    std::string name;
    double gradePoints;
    int creditHours;
};

struct Semester {
    int semesterNumber;
    std::vector<Course> courses;
    double semesterGPA;
    int totalSemesterCredits;
};

int main() {
    int numSemesters;
    std::vector<Semester> semesters;

    double totalCumulativePoints = 0.0;
    int totalCumulativeCredits = 0;

    std::cout << "=========================================\n";
    std::cout << "        CodeAlpha CGPA Calculator        \n";
    std::cout << "=========================================\n\n";

    std::cout << "Enter the number of semesters: ";
    while (!(std::cin >> numSemesters) || numSemesters <= 0) {
        std::cout << "Invalid input. Please enter a positive integer: ";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }

    for (int s = 0; s < numSemesters; ++s) {
        Semester sem;
        sem.semesterNumber = s + 1;
        int numCourses;

        std::cout << "\n=========================================\n";
        std::cout << "               SEMESTER " << sem.semesterNumber << "               \n";
        std::cout << "=========================================\n";
        
        std::cout << "Enter the number of courses for this semester: ";
        while (!(std::cin >> numCourses) || numCourses <= 0) {
            std::cout << "Invalid input. Please enter a positive integer: ";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
        }

        double semTotalPoints = 0.0;
        sem.totalSemesterCredits = 0;

        for (int c = 0; c < numCourses; ++c) {
            Course course;
            std::cout << "\n--- Course " << (c + 1) << " ---\n";
            std::cin.ignore();
            
            std::cout << "Enter Course Name/Code: ";
            std::getline(std::cin, course.name);

            std::cout << "Enter Grade Points (0.0 to 4.0): ";
            while (!(std::cin >> course.gradePoints) || course.gradePoints < 0.0 || course.gradePoints > 4.0) {
                std::cout << "Invalid. Enter a value between 0.0 and 4.0: ";
                std::cin.clear();
                std::cin.ignore(10000, '\n');
            }

            std::cout << "Enter Credit Hours: ";
            while (!(std::cin >> course.creditHours) || course.creditHours <= 0) {
                std::cout << "Invalid. Enter a positive integer: ";
                std::cin.clear();
                std::cin.ignore(10000, '\n');
            }

            semTotalPoints += (course.gradePoints * course.creditHours);
            sem.totalSemesterCredits += course.creditHours;
            sem.courses.push_back(course);
        }

        // Calculate individual Semester GPA
        sem.semesterGPA = (sem.totalSemesterCredits > 0) ? (semTotalPoints / sem.totalSemesterCredits) : 0.0;
        
        // Accumulate for overall CGPA
        totalCumulativePoints += semTotalPoints;
        totalCumulativeCredits += sem.totalSemesterCredits;

        semesters.push_back(sem);
    }

    // Compute final CGPA
    double cgpa = (totalCumulativeCredits > 0) ? (totalCumulativePoints / totalCumulativeCredits) : 0.0;

    // Display Detailed Report
    std::cout << "\n\n=========================================\n";
    std::cout << "         FINAL ACADEMIC REPORT           \n";
    std::cout << "=========================================\n";

    for (const auto& sem : semesters) {
        std::cout << "\n>> Semester " << sem.semesterNumber << " <<\n";
        std::cout << "-----------------------------------------\n";
        std::cout << std::left << std::setw(20) << "Course Name" 
                  << std::setw(15) << "Grade Points" 
                  << std::setw(15) << "Credit Hours" << "\n";
        std::cout << "-----------------------------------------\n";

        for (const auto& course : sem.courses) {
            std::cout << std::left << std::setw(20) << course.name 
                      << std::setw(15) << std::fixed << std::setprecision(2) << course.gradePoints 
                      << std::setw(15) << course.creditHours << "\n";
        }
        std::cout << "-----------------------------------------\n";
        std::cout << "Semester GPA: " << std::fixed << std::setprecision(2) << sem.semesterGPA << "\n";
        std::cout << "Semester Credits: " << sem.totalSemesterCredits << "\n";
    }

    std::cout << "\n=========================================\n";
    std::cout << "OVERALL SUMMARY\n";
    std::cout << "-----------------------------------------\n";
    std::cout << "Total Cumulative Credits: " << totalCumulativeCredits << "\n";
    std::cout << "Final Calculated CGPA:    " << std::fixed << std::setprecision(2) << cgpa << "\n";
    std::cout << "=========================================\n";

    return 0;
}