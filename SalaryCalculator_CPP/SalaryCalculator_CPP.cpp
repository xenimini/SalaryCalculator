#include <iostream>
#include <iomanip>
#include <limits>

// 1-й обязательный метод: чистая зарплата из грязной
double net(double gross, double tax) {
    if (tax < 0 || tax > 100) {
        std::cerr << "Error: tax must be 0-100%\n";
        return -1;
    }
    return gross * (1.0 - tax / 100.0);
}

// 2-й обязательный метод: грязная зарплата из чистой
double gross_from_net(double net, double tax) {
    if (tax < 0 || tax > 100) {
        std::cerr << "Error: tax must be 0-100%\n";
        return -1;
    }
    if (tax == 100.0) {
        // Граничный случай: при 100% налога чистая может быть только 0
        if (net == 0.0) return 0.0;
        std::cerr << "Impossible: with 100% tax net can only be 0\n";
        return -1;
    }
    return net / (1.0 - tax / 100.0);
}

// Дополнительный собственный метод
void print_salary_info(double gross, double tax) {
    double n = net(gross, tax);
    if (n < 0) return;

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Gross: " << gross << "\n";
    std::cout << "Tax: " << tax << "%\n";
    std::cout << "Net: " << n << "\n";
    std::cout << "Tax amount: " << (gross - n) << "\n";
}

int main() {
    std::cout << "=== Salary Calculator ===\n";
    std::cout << "1. Net from gross\n";
    std::cout << "2. Gross from net\n";
    std::cout << "3. Full info (extra method)\n";
    std::cout << "Choice (1-3): ";

    int choice;
    std::cin >> choice;

    double value, tax;
    std::cout << "Enter amount: ";
    std::cin >> value;
    std::cout << "Enter tax (%): ";
    std::cin >> tax;

    std::cout << std::fixed << std::setprecision(2);

    switch (choice) {
    case 1:
        std::cout << "Net: " << net(value, tax) << "\n";
        break;
    case 2:
        std::cout << "Gross: " << gross_from_net(value, tax) << "\n";
        break;
    case 3:
        print_salary_info(value, tax);
        break;
    default:
        std::cout << "Wrong choice\n";
    }

    std::cout << "\nPress Enter to exit...";
    std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
    std::cin.get();

    return 0;
}