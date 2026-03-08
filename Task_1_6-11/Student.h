#ifndef PADC_TASKS_1_STUDENT_H
#define PADC_TASKS_1_STUDENT_H
#include "Person.h"
#include "RecordBook.h"

class Student : public Person {
public:
    RecordBook *recordBook;

    explicit Student(const std::string &, const unsigned &);

    void print() const override;

    void addGrade(const Subject &subject, const unsigned short &grade) const;

    ~Student() override;
};

#endif
