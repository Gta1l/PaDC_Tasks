#ifndef PADC_TASKS_1_TEACHER_H
#define PADC_TASKS_1_TEACHER_H
#include <vector>

#include "Person.h"
#include "Subject.h"

class Teacher : public Person {
public:
    std::vector<Subject> subjects;

    explicit Teacher(const std::string &);

    void print() const override;

    void addSubject(const Subject &subject);

    ~Teacher() override = default;
};


#endif
