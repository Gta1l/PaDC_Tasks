#ifndef PADC_TASKS_1_GROUP_H
#define PADC_TASKS_1_GROUP_H
#include <string>
#include <vector>

#include "Student.h"

class Group {
public:
    std::string name;
    std::vector<Student *> students;

    explicit Group(const std::string &);

    void addStudent(Student *);

    void removeStudent(const std::string &);

    void printStudents() const;

    [[nodiscard]] double meanGrade() const;

    void sortStudents();

    std::vector<Student *> filterStudents(const double &, bool (*)(const Student *, const double &) = filterByMeanGradeThreshold) const;

    static bool filterByMeanGradeThreshold(const Student *, const double &);
};

#endif
