#include <algorithm>
#include <functional>
#include <iostream>
#include <iterator>
#include <ranges>
#include <string>
#include <vector>

struct Student {
    std::string name;
    int points = 0;
};

int main() {
    std::vector<Student> students{
        {"Maria", 91},
        {"Jan", 47},
        {"Anna", 82},
        {"Piotr", 65},
    };

    std::ranges::sort(students, std::ranges::greater{}, &Student::points);
    std::cout << "Najlepszy wynik: " << students.front().name << '\n';

    const auto position = std::ranges::find(students, "Anna", &Student::name);
    if (position != students.end()) {
        std::cout << "Anna ma punktow: " << position->points << '\n';
    }

    auto names = students
        | std::views::filter([](const Student& student) { return student.points >= 50; })
        | std::views::transform(&Student::name);

    std::vector<std::string> passed;
    std::ranges::copy(names, std::back_inserter(passed));

    std::cout << "Zaliczyli:";
    for (const std::string& name : passed) {
        std::cout << ' ' << name;
    }
    std::cout << '\n';

    std::cout << "Kwadraty:";
    for (const int square : std::views::iota(1, 6)
             | std::views::transform([](int number) { return number * number; })) {
        std::cout << ' ' << square;
    }
    std::cout << '\n';

    return 0;
}
