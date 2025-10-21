#include <iostream>
#include <vector>
#include <random>
#include <omp.h>

void init_vectors(std::vector<double>& a, std::vector<double>& b) {
    std::mt19937 rng(42);
    std::uniform_real_distribution<double> dist(1.0, 100.0);
    for (size_t i = 0; i < a.size(); ++i) {
        a[i] = dist(rng);
        b[i] = dist(rng);
    }
}

void sequential_add(const std::vector<double>& a, const std::vector<double>& b, std::vector<double>& result) {
    for (size_t i = 0; i < a.size(); ++i)
        result[i] = a[i] + b[i];
}

void sequential_sub(const std::vector<double>& a, const std::vector<double>& b, std::vector<double>& result) {
    for (size_t i = 0; i < a.size(); ++i)
        result[i] = a[i] - b[i];
}

void sequential_mul(const std::vector<double>& a, const std::vector<double>& b, std::vector<double>& result) {
    for (size_t i = 0; i < a.size(); ++i)
        result[i] = a[i] * b[i];
}

void sequential_div(const std::vector<double>& a, const std::vector<double>& b, std::vector<double>& result) {
    for (size_t i = 0; i < a.size(); ++i)
        result[i] = (b[i] != 0.0) ? a[i] / b[i] : 0.0;
}

void parallel_add(const std::vector<double>& a, const std::vector<double>& b, std::vector<double>& result) {
    #pragma omp parallel for
    for (size_t i = 0; i < a.size(); ++i)
        result[i] = a[i] + b[i];
}

void parallel_sub(const std::vector<double>& a, const std::vector<double>& b, std::vector<double>& result) {
    #pragma omp parallel for
    for (size_t i = 0; i < a.size(); ++i)
        result[i] = a[i] - b[i];
}

void parallel_mul(const std::vector<double>& a, const std::vector<double>& b, std::vector<double>& result) {
    #pragma omp parallel for
    for (size_t i = 0; i < a.size(); ++i)
        result[i] = a[i] * b[i];
}

void parallel_div(const std::vector<double>& a, const std::vector<double>& b, std::vector<double>& result) {
    #pragma omp parallel for
    for (size_t i = 0; i < a.size(); ++i)
        result[i] = (b[i] != 0.0) ? a[i] / b[i] : 0.0;
}

int main() {
    const size_t N = 1000000;
    std::vector<double> a(N), b(N), result(N);

    init_vectors(a, b);

    double start, end;

    // СЛОЖЕНИЕ
    start = omp_get_wtime();
    sequential_add(a, b, result);
    end = omp_get_wtime();
    std::cout << "Сложение (последовательно): " << (end - start) << " сек\n";

    start = omp_get_wtime();
    parallel_add(a, b, result);
    end = omp_get_wtime();
    std::cout << "Сложение (параллельно):     " << (end - start) << " сек\n\n";

    // ВЫЧИТАНИЕ
    start = omp_get_wtime();
    sequential_sub(a, b, result);
    end = omp_get_wtime();
    std::cout << "Вычитание (последовательно): " << (end - start) << " сек\n";

    start = omp_get_wtime();
    parallel_sub(a, b, result);
    end = omp_get_wtime();
    std::cout << "Вычитание (параллельно):     " << (end - start) << " сек\n\n";

    // УМНОЖЕНИЕ
    start = omp_get_wtime();
    sequential_mul(a, b, result);
    end = omp_get_wtime();
    std::cout << "Умножение (последовательно): " << (end - start) << " сек\n";

    start = omp_get_wtime();
    parallel_mul(a, b, result);
    end = omp_get_wtime();
    std::cout << "Умножение (параллельно):     " << (end - start) << " сек\n\n";

    // ДЕЛЕНИЕ
    start = omp_get_wtime();
    sequential_div(a, b, result);
    end = omp_get_wtime();
    std::cout << "Деление (последовательно): " << (end - start) << " сек\n";

    start = omp_get_wtime();
    parallel_div(a, b, result);
    end = omp_get_wtime();
    std::cout << "Деление (параллельно):     " << (end - start) << " сек\n";

    return 0;
}
