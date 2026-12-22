#include "student.h"
#include "sll.h"
#include "bst.h"
#include "avl.h"

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <vector>


namespace {
using Clock = std::chrono::steady_clock;

double msBetween(Clock::time_point a, Clock::time_point b) {
    return std::chrono::duration<double, std::milli>(b - a).count();
}

template <typename Structure>
void benchmarkStructure(const std::string& name,
                        Structure& ds,
                        const std::vector<Student>& data,
                        std::ofstream& csv) {
    const int n = static_cast<int>(data.size());
    const int queries = std::min(1000, n);
    const int sampleMarks[SUBJECT_COUNT] = {90, 88, 85, 87, 91, 86, 89, 92};

    auto t0 = Clock::now();
    for (const auto& s : data) ds.insert(s);
    auto t1 = Clock::now();
    double insertMs = msBetween(t0, t1);

    t0 = Clock::now();
    for (int i = 0; i < queries; ++i) {
        volatile const Student* found = ds.search(data[i].rollNo);
        (void)found;
    }
    t1 = Clock::now();
    double searchMs = msBetween(t0, t1);

    t0 = Clock::now();
    for (int i = 0; i < queries; ++i) {
        ds.updateMarks(data[i].rollNo, sampleMarks);
    }
    t1 = Clock::now();
    double updateMs = msBetween(t0, t1);

    t0 = Clock::now();
    std::vector<Student> merit;
    ds.collectAll(merit);
    std::sort(merit.begin(), merit.end(), [](const Student& a, const Student& b) {
        if (a.percentage != b.percentage) return a.percentage > b.percentage;
        return a.rollNo < b.rollNo;
    });
    t1 = Clock::now();
    double meritMs = msBetween(t0, t1);

    t0 = Clock::now();
    for (int i = 0; i < queries; ++i) {
        ds.remove(data[i].rollNo);
    }
    t1 = Clock::now();
    double deleteMs = msBetween(t0, t1);

    ds.clear();

    std::cout << name << " (N=" << n << ") -> "
              << "Ins: " << insertMs << " ms | "
              << "Srch: " << searchMs << " ms | "
              << "Upd: " << updateMs << " ms | "
              << "Merit: " << meritMs << " ms | "
              << "Del: " << deleteMs << " ms\n";

    csv << name << "," << n << ","
        << insertMs << "," << searchMs << ","
        << updateMs << "," << meritMs << "," << deleteMs << "\n";
}
} // namespace

int main() {
    std::vector<Student> allStudents;
    const std::string csvPath = "../data folder/Students_Examination_Records_100000.csv";

    auto loadStart = Clock::now();
    if (!loadStudentsFromCSV(csvPath, allStudents)) {
        return 1;
    }
    auto loadEnd = Clock::now();

    std::cout << "Loaded records: " << allStudents.size()
              << " in " << (msBetween(loadStart, loadEnd) / 1000.0) << " s\n\n";

    std::ofstream benchFile("../benchmarks/results.csv");
    benchFile << "Structure,N,Insert_ms,Search_1k_ms,Update_1k_ms,Merit_ms,Delete_1k_ms\n";

    const std::vector<int> sizes = {10000, 25000, 50000, 100000};
    for (int n : sizes) {
        if (n > static_cast<int>(allStudents.size())) break;
        std::vector<Student> slice(allStudents.begin(), allStudents.begin() + n);

        // SLL 100k insert/search/delete can take noticeable time; keep it in the benchmark
        SinglyLinkedList sll;
        benchmarkStructure("SLL", sll, slice, benchFile);

        BSTree bst;
        benchmarkStructure("BST", bst, slice, benchFile);

        AVLTree avl;
        benchmarkStructure("AVL", avl, slice, benchFile);

        std::cout << "--------------------------------------------------\n";
    }

    std::cout << "Saved benchmark log to ../benchmarks/results.csv\n";
   benchFile.flush();
benchFile.close();
return 0;
  
   
}
