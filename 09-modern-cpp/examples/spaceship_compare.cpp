#include <algorithm>
#include <compare>
#include <iostream>
#include <string>
#include <vector>

struct Version {
    int major = 0;
    int minor = 0;
    int patch = 0;

    auto operator<=>(const Version&) const = default;
};

struct Task {
    std::string name;
    int priority = 0;

    // Najpierw wyższy priorytet, a przy równym kolejność alfabetyczna.
    std::strong_ordering operator<=>(const Task& other) const {
        if (const auto result = other.priority <=> priority; result != 0) {
            return result;
        }
        return name <=> other.name;
    }

    bool operator==(const Task&) const = default;
};

int main() {
    const Version installed{1, 4, 0};
    const Version required{1, 10, 0};

    const auto result = installed <=> required;
    if (result < 0) {
        std::cout << "Za stara wersja\n";
    } else if (result == 0) {
        std::cout << "Ta sama wersja\n";
    } else {
        std::cout << "Nowsza wersja\n";
    }

    std::vector<Task> tasks{
        {"testy", 2},
        {"dokumentacja", 1},
        {"blad w logowaniu", 3},
        {"kopia danych", 2},
    };
    std::ranges::sort(tasks);

    for (const Task& task : tasks) {
        std::cout << task.priority << ' ' << task.name << '\n';
    }

    return 0;
}
