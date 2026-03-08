#include "Teacher.h"
#include <iostream>

Teacher::Teacher(const std::string &name) : Person(name) {
}

void Teacher::addSubject(const Subject &subject) {
    subjects.push_back(subject);
}

void Teacher::print() const {
    std::cout << "Teacher name: " << name  << " || Subjects:";
    for (const Subject &subject: subjects) {
        std::cout << " | ";
        switch (subject) {
            case Subject::CALCULUS:
                std::cout << "Calculus";
                break;
            case Subject::PROGRAMMING:
                std::cout << "Programming";
                break;
            case Subject::INFORMATICS:
                std::cout << "Informatics";
                break;
            case Subject::PHYSICS:
                std::cout << "Physics";
                break;
            case Subject::LINEAR_ALGEBRA:
                std::cout << "Linear Algebra";
                break;
        }
    }
    std::cout << std::endl;
}
