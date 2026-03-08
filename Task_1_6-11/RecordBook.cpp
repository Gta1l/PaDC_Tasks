#include "RecordBook.h"

#include <iostream>
#include <ostream>

RecordBook::RecordBook(const unsigned &id) : id(id) {
}

void RecordBook::print() const {
    std::cout << "Record book id: " << id << " || Grades:";
    for (const auto &[subject, grade]: grades) {
        std::cout << " | ";
        switch (subject) {
            case Subject::CALCULUS:
                std::cout << "Calculus: " << grade;
                break;
            case Subject::INFORMATICS:
                std::cout << "Informatics: " << grade;
                break;
            case Subject::PROGRAMMING:
                std::cout << "Programming: " << grade;
                break;
            case Subject::PHYSICS:
                std::cout << "Physics: " << grade;
                break;
            case Subject::LINEAR_ALGEBRA:
                std::cout << "Linear Algebra: " << grade;
                break;
        }
    }
    std::cout << " || Mean grade: " << mean() << std::endl;
}

void RecordBook::addGrade(const Subject &subject, const unsigned short &grade) {
    if (grade < 1 || 5 < grade) {
        std::cerr << "Invalid grade entered: " << grade << "! Grade must be in (0;5]!" << std::endl;
    } else {
        grades.emplace_back(subject, grade);
    }
}

double RecordBook::mean() const {
    double sum = 0;
    for (const auto &[subject, grade]: grades) {
        sum += static_cast<double>(grade);
    }
    return sum / static_cast<double>(grades.size());
}
