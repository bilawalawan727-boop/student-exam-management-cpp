
#include "Student.h"
#include <iostream>
#include <iomanip>
#include <fstream>
 #include <sstream>
 #include <algorithm>
using namespace std;

// Calculate total marks and percentage
void calculateResults(Student& s) {
    s.total = 0;
    for (int i = 0; i < SUBJECT_COUNT; ++i) {
        s.total += s.marks[i];
    }
    s.percentage = (s.total / 800.0) * 100.0;
}

// Display student information
void displayStudent(const Student &s)
{
    cout << "\n----- Student Examination Record -----\n";

    cout << "Roll Number: " << s.rollNo << endl;

    cout << "Student Name: " << s.name << endl;

    cout << "\nSubject Marks:\n";

    cout << "Mathematics: " << s.marks[0] << endl;
    cout << "Programming: " << s.marks[1] << endl;
    cout << "Physics: " << s.marks[2] << endl;
    cout << "English: " << s.marks[3] << endl;
    cout << "Statistics: " << s.marks[4] << endl;
    cout << "Data Structures: " << s.marks[5] << endl;
    cout << "Computer Networks: " << s.marks[6] << endl;
    cout << "Information Security: " << s.marks[7] << endl;

    cout << "\nTotal Marks: " << s.total << "/800";

    cout << "\nPercentage: "
         << fixed << setprecision(2)
         << s.percentage << "%\n";
}
bool loadStudentsFromCSV(const std::string& filePath, std::vector<Student>& students) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open CSV file: " << filePath << "\n";
        return false;
    }

    students.clear();
    students.reserve(100000);

    std::string line;
    bool isHeader = true;

    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) continue;

        if (isHeader) {
            isHeader = false;
            continue;
        }

        std::stringstream ss(line);
        std::string token;
        Student s;

        if (!std::getline(ss, token, ',')) continue;
        try { s.rollNo = std::stoll(token); } catch (...) { continue; }

        if (!std::getline(ss, s.name, ',')) continue;

        bool validMarks = true;
        for (int i = 0; i < 8; ++i) {
            if (!std::getline(ss, token, ',')) {
                validMarks = false;
                break;
            }
            try {
                s.marks[i] = std::stoi(token);
            } catch (...) {
                validMarks = false;
                break;
            }
        }
        if (!validMarks) continue;

        // Optional: read CSV Total_Marks and Percentage if present
        std::string csvTotalStr, csvPctStr;
        std::getline(ss, csvTotalStr, ',');
        std::getline(ss, csvPctStr, ',');

        calculateResults(s);
        students.push_back(s);
    }

    return true;
}
void sortByPercentageDesc(std::vector<Student>& students) {
    std::sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
        if (a.percentage != b.percentage) return a.percentage > b.percentage;
        return a.rollNo < b.rollNo;
    });
}

void printTopN(const std::vector<Student>& students, int n) {
    int limit = std::min(n, static_cast<int>(students.size()));
    std::cout << "\n----- Top " << limit << " Students -----\n";
    for (int i = 0; i < limit; ++i) {
        std::cout << (i + 1) << ". " << students[i].rollNo
                  << " | " << students[i].name
                  << " | " << students[i].total << "/800"
                  << " | " << students[i].percentage << "%\n";
    }
}
std::unordered_map<long long, size_t> buildRollIndex(const std::vector<Student>& students) {
    std::unordered_map<long long, size_t> index;
    index.reserve(students.size());
    for (size_t i = 0; i < students.size(); ++i) {
        index[students[i].rollNo] = i;
    }
    return index;
}

const Student* findByRollNo(const std::vector<Student>& students,
                            const std::unordered_map<long long, size_t>& index,
                            long long rollNo) {
    auto it = index.find(rollNo);
    if (it == index.end()) return nullptr;
    return &students[it->second];
}