#ifndef PADC_TASKS_1_PERSON_H
#define PADC_TASKS_1_PERSON_H
#include <string>

class Person {
public:
    std::string name;

    explicit Person(const std::string &);

    virtual void print() const;

    virtual ~Person() = default;
};

#endif
