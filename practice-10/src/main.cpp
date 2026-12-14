#include <iostream>
#include <string_view>

int square(int value = 2)
{
    return value * value;
}

double getPiValue()
{
    return 3.14;
}

void showName(std::string_view name)
{
    std::cout << "Hello, " << name << "!\n";
}

void squareInPlace(int &value)
{
    value = square(value);
}

class Calculator
{
public:
    int sum(int first, int second = 10) const
    {
        return first + second;
    }

    void sumAndDifference(int first, int second, int &sumResult, int &differenceResult) const
    {
        sumResult = sum(first, second);
        differenceResult = first - second;
    }
};

int main()
{
    int value = 10;
    std::cout << "square() = " << square() << '\n';
    std::cout << "square(10) = " << square(value) << ", value = " << value << '\n';
    std::cout << "getPiValue() = " << getPiValue() << '\n';

    for (const std::string_view name : {"John", "James", "Jack", "Ivan", "Igor", "Boris"}) {
        showName(name);
    }

    squareInPlace(value);
    std::cout << "After squareInPlace: value = " << value << '\n';

    const Calculator calculator;
    std::cout << "calculator.sum(5) = " << calculator.sum(5) << '\n';
    int sum = 0;
    int difference = 0;
    calculator.sumAndDifference(5, 7, sum, difference);
    std::cout << "calculator.sumAndDifference(5, 7): sum = " << sum
              << ", difference = " << difference << '\n';
}
