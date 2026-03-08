#include "Group.h"

#include <algorithm>
#include <iostream>
#include <ostream>

Group::Group(const std::string &name) : name(name) {
}

void Group::addStudent(Student *student) {
    students.push_back(student);
}

double Group::meanGrade() const {
    double sum = 0;
    for (const auto &student : students) {
        sum += student->recordBook->mean();
    }
    return sum / static_cast<double>(students.size());
}

void Group::printStudents() const {
    std::cout << "Students:" << std::endl;
    for (const auto &student : students) {
        student->print();
    }
    std::cout << "Students mean grade: " << meanGrade() << std::endl;

}

void Group::removeStudent(const std::string &studentName) {
    students.erase(std::remove_if(students.begin(), students.end(), [studentName](const Student *student) -> bool {return student->name == studentName;}), students.end());
}

void Group::sortStudents() {
    std::sort(students.begin(), students.end(), [](const Student *a, const Student *b) -> bool {
        return a->recordBook->mean() > b->recordBook->mean();
    });
}

std::vector<Student *> Group::filterStudents(const double &threshold, bool (*condition)(const Student *, const double &)) const {
    std::vector<Student *> filtredStudents;
    for (const auto &student : students) {
        if (condition(student, threshold)) {
            filtredStudents.push_back(student);
        }
    }
    return filtredStudents;
}

bool Group::filterByMeanGradeThreshold(const Student *student, const double &threshold) {
    return threshold < student->recordBook->mean();
}



