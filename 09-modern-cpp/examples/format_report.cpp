#include <format>
#include <iostream>
#include <string>
#include <vector>

struct Product {
    std::string name;
    double price = 0.0;
    int count = 0;
};

int main() {
    const std::vector<Product> products{
        {"Klawiatura", 149.9, 3},
        {"Mysz", 59.0, 12},
        {"Monitor", 899.5, 1},
    };

    double total = 0.0;
    for (const Product& product : products) {
        std::cout << std::format("{:<10}{:>8.2f}{:>6}\n",
                                 product.name, product.price, product.count);
        total += product.price * product.count;
    }

    const std::string summary = std::format("Razem: {:.2f} zl", total);
    std::cout << summary << '\n';
    std::cout << std::format("Numer faktury: FV-{:04}\n", 7);
    std::cout << std::format("{:.1f} i {}\n", 2.345, 2.345);

    return 0;
}
