#include <cassert>
#include <iostream>

void reassignCopy(int *pointer, int &anotherValue)
{
    pointer = &anotherValue;
    std::cout << "Inside reassignCopy: p = " << pointer << ", *p = " << *pointer << '\n';
}

void writeThroughPointer(int *pointer, int value)
{
    *pointer = value;
}

int main()
{
    int value = 25;
    int anotherValue = 10;
    int *pointer = nullptr;
    std::cout << "Initially p == nullptr: " << std::boolalpha << (pointer == nullptr) << '\n';

    pointer = &value;
    std::cout << "&value = " << &value << ", p = " << pointer << ", *p = " << *pointer << '\n';

    reassignCopy(pointer, anotherValue);
    assert(pointer == &value);
    std::cout << "After reassigning the copy: p = " << pointer << ", *p = " << *pointer << '\n';

    writeThroughPointer(pointer, anotherValue);
    assert(pointer == &value);
    std::cout << "After writing through the pointer: *p = " << *pointer
              << ", value = " << value << '\n';
}
