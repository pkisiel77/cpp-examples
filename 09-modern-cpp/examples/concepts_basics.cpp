#include <concepts>
#include <iostream>
#include <string>
#include <vector>

template <typename T>
concept Number = std::integral<T> || std::floating_point<T>;

template <Number T>
double average(const std::vector<T>& values) {
    if (values.empty()) {
        return 0.0;
    }

    double sum = 0.0;
    for (const T value : values) {
        sum += static_cast<double>(value);
    }
    return sum / static_cast<double>(values.size());
}

double half(Number auto value) {
    return static_cast<double>(value) / 2.0;
}

template <typename T>
concept Describable = requires(const T& object) {
    { object.describe() } -> std::convertible_to<std::string>;
};

struct Book {
    std::string title;

    std::string describe() const {
        return "Ksiazka: " + title;
    }
};

struct Temperature {
    int degrees = 0;

    std::string describe() const {
        return "Temperatura: " + std::to_string(degrees);
    }
};

void print(const Describable auto& object) {
    std::cout << object.describe() << '\n';
}

int main() {
    std::cout << average(std::vector<int>{1, 2, 4, 5}) << '\n';
    std::cout << average(std::vector<double>{0.5, 1.5}) << '\n';
    std::cout << half(5) << '\n';

    print(Book{"Kurs C++"});
    print(Temperature{21});

    // Wymagania można sprawdzić także bez wywoływania funkcji.
    static_assert(Number<int>);
    static_assert(!Number<std::string>);
    static_assert(!Describable<int>);

    return 0;
}
