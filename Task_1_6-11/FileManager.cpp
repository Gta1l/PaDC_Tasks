#include "FileManager.h"

#include <cstring>
#include <fstream>
#include <iostream>

void FileManager::saveToFile(const std::string &filename, const Group &group) {
    std::ofstream file(filename, std::ios::binary);
    if (!file) {
        std::cerr << "Не удалось открыть файл" << std::endl;
    } else {
        const GroupSignature GS = {
            {'G', 'R', 'P'},
            static_cast<unsigned>(group.name.size()),
            static_cast<unsigned>(group.students.size())
        };

        file.write(reinterpret_cast<const char *>(&GS), sizeof(GS));

        file.write(group.name.data(), GS.groupNameLength);

        for (const auto &student: group.students) {
            StudentSignature SS = {
                student->recordBook->id,
                static_cast<unsigned>(student->name.size()),
                static_cast<unsigned>(student->recordBook->grades.size())
            };

            file.write(reinterpret_cast<const char *>(&SS), sizeof(SS));
            file.write(student->name.data(), SS.studentNameLength);
            for (const auto &[subject, grade]: student->recordBook->grades) {
                file.write(reinterpret_cast<const char *>(&subject), sizeof(subject));
                file.write(reinterpret_cast<const char *>(&grade), sizeof(grade));
            }
        }
    }
    file.close();
}

Group FileManager::loadFromFile(const std::string &filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) {
        std::cerr << "Не удалось открыть файл" << std::endl;
    } else {
        GroupSignature GS{};
        file.read(reinterpret_cast<char *>(&GS), sizeof(GS));
        if (file) {
            constexpr char signature[3] = {'G', 'R', 'P'};

            if (std::memcmp(GS.signature, signature, sizeof(GS.signature)) == 0) {
                std::string groupName;
                groupName.resize(GS.groupNameLength);
                file.read(&groupName[0], GS.groupNameLength);
                Group group(groupName);

                for (int i = 0; i < GS.studentsCount && file; ++i) {

                    StudentSignature SS{};
                    file.read(reinterpret_cast<char *>(&SS), sizeof(SS));
                    std::string studentName;
                    studentName.resize(SS.studentNameLength);
                    file.read(&studentName[0], SS.studentNameLength);
                    auto *student = new Student(studentName, SS.recordBookId);
                    for (int j = 0; j < SS.gradesCount && file; ++j) {
                        unsigned subjectID;
                        unsigned short grade;
                        file.read(reinterpret_cast<char *>(&subjectID), sizeof(subjectID));
                        file.read(reinterpret_cast<char *>(&grade), sizeof(grade));
                        student->addGrade(static_cast<Subject>(subjectID), grade);
                    }
                    group.addStudent(student);
                }
                return group;
            } else {
                std::cerr << "Wrong file signature!" << std::endl;
            }
        }
    }
    file.close();
}

