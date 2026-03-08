#include <iostream>
#include <limits>

unsigned number_of_students();
double mean(const double *, const unsigned &);
double min(const double *, const unsigned &);
double max(const double *, const unsigned &);
unsigned grades_threshold_count(const double *, const unsigned &, const double &);
void grades_fill(double *, const unsigned &);

int main() {
    const unsigned N = number_of_students();

    auto *grades = new double[N];

    grades_fill(grades, N);

    std::cout << "Mean grade: " << mean(grades, N) << std::endl;
    std::cout << "Minimum grade: " << min(grades, N) << std::endl;
    std::cout << "Maximum grade: " << max(grades, N) << std::endl;

    std::cout << "Enter grade threshold: " << std::endl;

    double threshold;
    std::cin >> threshold;

    std::cout << "Number of students with grade greater than " << threshold << ": " <<
            grades_threshold_count(grades, N, threshold) << std::endl;

    delete [] grades;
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

double mean(const double *const grades, const unsigned &N) {
    double sum = 0;
    for (unsigned i = 0; i < N; i++) {
        sum += grades[i];
    }
    return sum / N;
}

double min(const double *const grades, const unsigned &N) {
    double min = grades[0];
    for (unsigned i = 0; i < N; i++) {
        if (grades[i] < min) {
            min = grades[i];
        }
    }
    return min;
}

double max(const double *const grades, const unsigned &N) {
    double max = grades[0];
    for (unsigned i = 0; i < N; i++) {
        if (max < grades[i]) {
            max = grades[i];
        }
    }
    return max;
}

unsigned grades_threshold_count(const double *grades, const unsigned &N, const double &threshold) {
    unsigned count = 0;
    for (unsigned i = 0; i < N; i++) {
        if (threshold < grades[i]) {
            count++;
        }
    }
    return count;
}

void grades_fill(double *grades, const unsigned &N) {
    unsigned i = 0;
    while (i < N) {
        std::cout << "Enter grade of student number " << i + 1 << ":" << std::endl;
        std::cin >> grades[i];
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (grades[i] < 0 || 5 < grades[i]) {
            std::cerr << "Invalid grade! It must be in [0, 5]!" << std::endl;
        } else {
            i++;
        }
    }
}
