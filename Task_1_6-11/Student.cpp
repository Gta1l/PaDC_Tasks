#include "Student.h"

#include <iostream>
#include <ostream>

Student::Student(const std::string &name, const unsigned &id) : Person(name), recordBook(new RecordBook(id)) {
}

void Student::print() const {
    std::cout << "Student name: " << name << " || ";
    recordBook->print();
}

void Student::addGrade(const Subject &subject, const unsigned short &grade) const {
    recordBook->addGrade(subject, grade);
}

Student::~Student() {
    delete recordBook;
}

