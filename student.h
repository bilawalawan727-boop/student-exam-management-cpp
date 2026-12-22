#pragma once
#include <string>
#include <vector>
#include <unordered_map>

constexpr int SUBJECT_COUNT = 8;

struct Student {
    long long rollNo = 0;
    std::string name;
    int marks[8] = {0};
    int total = 0;
    double percentage = 0.0;
};

std::unordered_map<long long, size_t> buildRollIndex(const std::vector<Student>& students);
const Student* findByRollNo(const std::vector<Student>& students,
                            const std::unordered_map<long long, size_t>& index,
                            long long rollNo);

void calculateResults(Student& s);
void displayStudent(const Student& s);
bool loadStudentsFromCSV(const std::string& filePath, std::vector<Student>& students);

void sortByPercentageDesc(std::vector<Student>& students);
void printTopN(const std::vector<Student>& students, int n);