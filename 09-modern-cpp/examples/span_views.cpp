#include <array>
#include <iostream>
#include <span>
#include <vector>

int sum(std::span<const int> values) {
    int result = 0;
    for (const int value : values) {
        result += value;
    }
    return result;
}

void doubleAll(std::span<int> values) {
    for (int& value : values) {
        value *= 2;
    }
}

int main() {
    int array[] = {1, 2, 3};
    const std::array<int, 4> fixed{10, 20, 30, 40};
    std::vector<int> dynamic{5, 6, 7, 8};

    std::cout << "Tablica: " << sum(array) << '\n';
    std::cout << "std::array: " << sum(fixed) << '\n';
    std::cout << "std::vector: " << sum(dynamic) << '\n';

    const std::span<const int> view = dynamic;
    std::cout << "Dwa pierwsze: " << sum(view.first(2)) << '\n';
    std::cout << "Dwa ostatnie: " << sum(view.last(2)) << '\n';
    std::cout << "Dwa od indeksu 1: " << sum(view.subspan(1, 2)) << '\n';

    doubleAll(array);
    std::cout << "Po podwojeniu: " << sum(array) << '\n';

    return 0;
}
