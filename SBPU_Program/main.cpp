#include <iostream>
#include <vector>
#include <thread>


template <typename T, typename Compare>
void quick_sort(std::vector<T>& arr, int left, int right, Compare comp) {
    if (left >= right) {
        return; // базовый случай рекурсии
    }

    T pivot = arr[(left + right) / 2]; // выбираем опорный элемент
    int i = left;
    int j = right;

    // разделение массива на элементы меньше и больше опорного
    while (i <= j) {
        while (comp(arr[i], pivot)) i++;
        while (comp(pivot, arr[j])) j--;
        if (i <= j) {
            T tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            i++;
            j--;
        }
    }

    // создаём потоки для параллельной сортировки левой и правой части
    std::thread t1, t2;

    if (left < j) {
        t1 = std::thread(quick_sort<T, Compare>, std::ref(arr), left, j, comp);
    }
    if (i < right) {
        t2 = std::thread(quick_sort<T, Compare>, std::ref(arr), i, right, comp);
    }

    if (t1.joinable()) t1.join();
    if (t2.joinable()) t2.join();
}

int main() {
    // Компаратор для сортировки
    auto comp = [](const int& a, const int& b) -> bool {
        return a < b;
        };

    // Тест 1
    std::vector<int> data1 = { 5, 1, 5, 3, 5, 2 };
    quick_sort<int, decltype(comp)>(data1, 0, (int)data1.size() - 1, comp);
    std::cout << "Test 1: ";
    for (size_t i = 0; i < data1.size(); i++) {
        std::cout << data1[i] << " ";
    }
    std::cout << std::endl;

    // Тест 2
    std::vector<int> data2 = { 1, 2, 3, 4, 5 };
    quick_sort<int, decltype(comp)>(data2, 0, (int)data2.size() - 1, comp);
    std::cout << "Test 2: ";
    for (size_t i = 0; i < data2.size(); i++) {
        std::cout << data2[i] << " ";
    }
    std::cout << std::endl;

    // Тест 3
    std::vector<int> data3 = { 5, 4, 3, 2, 1 };
    quick_sort<int, decltype(comp)>(data3, 0, (int)data3.size() - 1, comp);
    std::cout << "Test 3: ";
    for (size_t i = 0; i < data3.size(); i++) {
        std::cout << data3[i] << " ";
    }
    std::cout << std::endl;

    // Тест 4
    std::vector<int> data4;
    quick_sort<int, decltype(comp)>(data4, 0, (int)data4.size() - 1, comp);
    std::cout << "Test 4: ";
    for (size_t i = 0; i < data4.size(); i++) {
        std::cout << data4[i] << " ";
    }
    std::cout << "(empty)" << std::endl;

    return 0;
}
