#include <iostream>
#include <vector>
#include <omp.h>
#include <iomanip>
#include <cstdlib>

const long N = 100000000; // Размер массива

int main() {
    std::vector<double> array(N, 1.0); // Заполнение массива единицами
    double sum_seq = 0.0, sum_par = 0.0;
    double start_time, end_time;

       // Последовательное суммирование
    start_time = omp_get_wtime();
    for (long i = 0; i < N; ++i) {
        sum_seq += array[i];
    }
    end_time = omp_get_wtime();
    std::cout << "Последовательная сумма: " << std::setprecision(15) << sum_seq
              << ", время: " << (end_time - start_time) << " сек\n";

    // Параллельное суммирование (число потоков задаётся через переменную окружения)
    sum_par = 0.0;
    start_time = omp_get_wtime();

    #pragma omp parallel for reduction(+:sum_par)
    for (long i = 0; i < N; ++i) {
        sum_par += array[i];
    }

    end_time = omp_get_wtime();
    std::cout << "Параллельная сумма: " << std::setprecision(15) << sum_par
              << ", время: " << (end_time - start_time) << " сек\n";

    return 0;
}

