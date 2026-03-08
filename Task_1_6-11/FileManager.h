#ifndef PADC_TASKS_1_FILEMANAGER_H
#define PADC_TASKS_1_FILEMANAGER_H
#include "Group.h"

class FileManager {
#pragma pack(push, 1)
    struct GroupSignature {
        char signature[3];
        unsigned groupNameLength;
        unsigned studentsCount;
    };

    struct StudentSignature {
        unsigned recordBookId;
        unsigned studentNameLength;
        unsigned gradesCount;
    };
#pragma pack(pop)
public:
    static void saveToFile(const std::string &, const Group &);

    static Group loadFromFile(const std::string &);
};


#endif
