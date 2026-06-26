#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

int main() {
    int numCourses;
    
    cout << "====================================\n";
    cout << "           CGPA CALCULATOR          \n";
    cout << "====================================\n";
    
    cout << "Enter the number of courses this semester: ";
    cin >> numCourses;

    // Vectors to store individual course data
    vector<double> grades(numCourses);
    vector<int> credits(numCourses);
    
    double totalGradePoints = 0.0;
    int currentSemesterCredits = 0;

    // 1. Input loop for courses
    for(int i = 0; i < numCourses; ++i) {
        cout << "\n--- Course " << i + 1 << " ---" << endl;
        cout << "Enter Grade (e.g., 4.0, 3.5): ";
        cin >> grades[i];
        cout << "Enter Credit Hours: ";
        cin >> credits[i];
        
        // Calculate total credits and total grade points
        totalGradePoints += (grades[i] * credits[i]);
        currentSemesterCredits += credits[i];
    }

    // 2. Compute the GPA for the semester
    double semesterGPA = 0.0;
    if(currentSemesterCredits > 0) {
        semesterGPA = totalGradePoints / currentSemesterCredits;
    }

    // 3. Compute the overall CGPA
    char hasPastData;
    cout << "\nDo you have past semester data to calculate overall CGPA? (y/n): ";
    cin >> hasPastData;

    double finalCGPA = semesterGPA; // Defaults to semester GPA if no past data

    if (hasPastData == 'y' || hasPastData == 'Y') {
        double pastCGPA;
        int pastCredits;
        
        cout << "Enter your previous CGPA: ";
        cin >> pastCGPA;
        cout << "Enter your total past credit hours: ";
        cin >> pastCredits;

        // Merge past points with current points
        double totalOverallPoints = (pastCGPA * pastCredits) + totalGradePoints;
        int totalOverallCredits = pastCredits + currentSemesterCredits;
        
        if (totalOverallCredits > 0) {
            finalCGPA = totalOverallPoints / totalOverallCredits;
        }
    }

    // 4. Display individual course grades and final CGPA
    cout << "\n====================================\n";
    cout << "         SEMESTER SUMMARY           \n";
    cout << "====================================\n";
    cout << "Course\tCredits\t\tGrade\n";
    cout << "------------------------------------\n";
    
    for(int i = 0; i < numCourses; ++i) {
        cout << i + 1 << "\t" << credits[i] << "\t\t" << grades[i] << "\n";
    }
    
    cout << "------------------------------------\n";
    
    // Formatting output to 2 decimal places for cleaner display
    cout << fixed << setprecision(2);
    cout << "Total Semester Credits : " << currentSemesterCredits << "\n";
    cout << "Total Grade Points     : " << totalGradePoints << "\n";
    cout << "Semester GPA           : " << semesterGPA << "\n";
    cout << "** Overall CGPA        : " << finalCGPA << " **\n";
    cout << "====================================\n";

    return 0;
}