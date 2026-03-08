#include <iostream>

#include "Group.h"
#include "Teacher.h"
#include "FileManager.h"
#include <random>
int main() {
    //Создать несколько студентов
    auto *s1 = new Student("Kirill", 1);
    auto *s2 = new Student("Artem", 2);
    auto *s3 = new Student("Arthur", 3);
    //Создать группу
    Group group("IC1-42B");
    //Добавить студентов в группу
    group.addStudent(s1);
    group.addStudent(s2);
    group.addStudent(s3);
    //Добавить им оценки
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution dist(1, 5);
    for (const auto &student : group.students) {
        student->addGrade(Subject::PHYSICS, dist(gen));
        student->addGrade(Subject::CALCULUS, dist(gen));
        student->addGrade(Subject::INFORMATICS, dist(gen));
        student->addGrade(Subject::LINEAR_ALGEBRA, dist(gen));
        student->addGrade(Subject::PROGRAMMING, dist(gen));
    }
    //Продемонстрировать:
    //вывод группы
    group.printStudents();
    std::cout << std::endl;
    //сортировку
    std::cout << "Sorted: " << std::endl;
    group.sortStudents();
    group.printStudents();
    std::cout << std::endl;
    //фильтрацию
    std::cout << "Filtered (<3): " << std::endl;
    std::vector<Student *> students = group.filterStudents(3);
    for (const Student *student : students) {
        student->print();
    }
    std::cout << std::endl;
    //сохранение в файл
    FileManager::saveToFile("group.grp", group);
    //загрузку из файла
    std::cout << "From file: " << std::endl;
    const Group fileGroup = FileManager::loadFromFile("group.grp");
    fileGroup.printStudents();
    std::cout << std::endl;


    Teacher teacher("Pavel");
    teacher.addSubject(Subject::INFORMATICS);
    teacher.addSubject(Subject::PROGRAMMING);

    std::vector<Person *> persons;
    persons.push_back(&teacher);
    for (Student *student : group.students) {
        persons.push_back(student);
    }
    std::cout << "Print with parent class pointer: " << std::endl;
    for (const Person *person : persons) {
        person->print();
        std::cout << std::endl;
    }

}