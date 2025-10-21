#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <omp.h>

void quicksort_par(std::vector<int>& arr, int left, int right) {
    if (left >= right) return;

    int pivot = arr[(left + right) / 2];
    int i = left, j = right;

    while (i <= j) {
        while (arr[i] < pivot) ++i;
        while (arr[j] > pivot) --j;
        if (i <= j) std::swap(arr[i++], arr[j--]);
    }

    #pragma omp task shared(arr)
    quicksort_par(arr, left, j);

    #pragma omp task shared(arr)
    quicksort_par(arr, i, right);
}

void quicksort_parallel_wrapper(std::vector<int>& arr) {
    #pragma omp parallel
    {
        #pragma omp single
        quicksort_par(arr, 0, arr.size() - 1);
    }
}

void quicksort_seq(std::vector<int>& arr, int left, int right) {
    if (left >= right) return;

    int pivot = arr[(left + right) / 2];
    int i = left, j = right;

    while (i <= j) {
        while (arr[i] < pivot) ++i;
        while (arr[j] > pivot) --j;
        if (i <= j) std::swap(arr[i++], arr[j--]);
    }

    quicksort_seq(arr, left, j);
    quicksort_seq(arr, i, right);
}

int main() {
    const int N = 1000000; // 1 миллион элементов
    std::vector<int> data(N);

    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(1, 1000000);
    for (int& x : data) x = dist(rng);

    std::vector<int> arr_seq = data;
    std::vector<int> arr_par = data;

    double t1 = omp_get_wtime();
    quicksort_seq(arr_seq, 0, N - 1);
    double t2 = omp_get_wtime();
    std::cout << "Последовательная сортировка: " << (t2 - t1) << " сек\n";

    t1 = omp_get_wtime();
    quicksort_parallel_wrapper(arr_par);
    t2 = omp_get_wtime();
    std::cout << "Параллельная сортировка: " << (t2 - t1) << " сек\n";

    if (arr_seq == arr_par) {
        std::cout << "Проверка пройдена: массивы совпадают.\n";
    } else {
        std::cout << "Ошибка: массивы не совпадают!\n";
    }

    return 0;
}
