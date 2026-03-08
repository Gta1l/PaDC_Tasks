#include <iostream>
#include <limits>
#include <vector>
#define VECTOR_GRADES std::vector<std::vector<double>>

unsigned number_of_students();

unsigned number_of_subjects();

void grades_fill(VECTOR_GRADES &, const unsigned &, const unsigned &);

std::vector<double> mean_grade_by_student(const VECTOR_GRADES &);

std::vector<double> mean_grade_by_subject(const VECTOR_GRADES &);

void print_matrix(const VECTOR_GRADES &);

void print_vector(const std::vector<double> &);

unsigned max_mean_student(const VECTOR_GRADES &);

int main() {
    const unsigned N = number_of_students();
    const unsigned M = number_of_subjects();

    VECTOR_GRADES grades;

    grades_fill(grades, N, M);
    std::cout << "Grades: " << std::endl;
    print_matrix(grades);

    std::cout << "Means by student: " << std::endl;
    print_vector(mean_grade_by_student(grades));

    std::cout << "Means by subject: " << std::endl;
    print_vector(mean_grade_by_subject(grades));

    std::cout << "Student with the highest mean grade: " << max_mean_student(grades) << std::endl;
}

unsigned number_of_students() {
    int N;
    std::cout << "Enter number of students: " << std::endl;
    while (true) {
        std::cin >> N;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (N <= 0) {
            std::cerr << "Invalid number of students! It must be greater then 0!" << std::endl;
        } else {
            break;
        }
    }
    return static_cast<unsigned>(N);
}

unsigned number_of_subjects() {
    int M;
    std::cout << "Enter number of subjects: " << std::endl;
    while (true) {
        std::cin >> M;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (M <= 0) {
            std::cerr << "Invalid number of subjects! It must be greater then 0!" << std::endl;
        } else {
            break;
        }
    }
    return static_cast<unsigned>(M);
}

void grades_fill(VECTOR_GRADES &mat, const unsigned &N, const unsigned &M) {
    unsigned i = 0;
    while (i < N) {
        std::vector<double> grades;
        unsigned j = 0;
        while (j < M) {
            std::cout << "Enter grade of student number " << i << " on subject " << j << ":" << std::endl;
            double grade;
            std::cin >> grade;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (grade < 0 || 5 < grade) {
                std::cerr << "Invalid grade! It must be in [0, 5]!" << std::endl;
            } else {
                grades.push_back(grade);
                j++;
            }
        }
        mat.push_back(grades);
        i++;
    }
}

std::vector<double> mean_grade_by_student(const VECTOR_GRADES &mat) {
    std::vector<double> means;
    const unsigned N = mat.size();
    const unsigned M = mat[0].size();
    for (unsigned i = 0; i < N; ++i) {
        double sum = 0;
        for (unsigned j = 0; j < M; ++j) {
            sum += mat[i][j];
        }
        means.push_back(sum / M);
    }
    return means;
}

std::vector<double> mean_grade_by_subject(const VECTOR_GRADES &mat) {
    std::vector<double> means;
    const unsigned N = mat.size();
    const unsigned M = mat[0].size();
    for (unsigned i = 0; i < M; ++i) {
        double sum = 0;
        for (unsigned j = 0; j < N; ++j) {
            sum += mat[j][i];
        }
        means.push_back(sum / N);
    }
    return means;
}

void print_matrix(const VECTOR_GRADES &mat) {
    for (const auto &vec: mat) {
        for (const auto &elm: vec) {
            std::cout << elm << " ";
        }
        std::cout << std::endl;
    }
}

void print_vector(const std::vector<double> &vec) {
    for (const auto &elm: vec) {
        std::cout << elm << " ";
    }
    std::cout << std::endl;
}

unsigned max_mean_student(const VECTOR_GRADES &mat) {
    const std::vector<double> means = mean_grade_by_student(mat);
    double max = means[0];
    unsigned max_idx = 0;
    for (unsigned i = 0; i < means.size(); ++i) {
        if (max < means[i]) {
            max = means[i];
            max_idx = i;
        }
    }
    return max_idx;
}
