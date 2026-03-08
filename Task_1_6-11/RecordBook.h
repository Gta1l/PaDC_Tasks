#ifndef PADC_TASKS_1_RECORDBOOK_H
#define PADC_TASKS_1_RECORDBOOK_H
#include <vector>
#include "Subject.h"

class RecordBook {
public:
    unsigned id;
    std::vector<std::pair<Subject, unsigned short> > grades;

    explicit RecordBook(const unsigned &);

    void addGrade(const Subject &, const unsigned short &);

    [[nodiscard]] double mean() const;

    void print() const;
};

#endif
