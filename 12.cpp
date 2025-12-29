#include <iostream>
using namespace std;

// Two different logic functions
bool isEven(int n) { return n % 2 == 0; }
bool isPositive(int n) { return n > 0; }

// A generic filter function that takes a function pointer as a "rule"
void filter(int arr[], int size, bool (*rule)(int))
{
    for (int i = 0; i < size; i++)
    {
        if (rule(arr[i]))
        { // Call the pointer passed in
            std::cout << arr[i] << " ";
        }
    }
    std::cout << std::endl;
}

int main()
{
    int nums[] = {-2, -1, 0, 1, 2, 3, 4};

    cout << "Even numbers: ";
    filter(nums, 7, isEven);

    cout << "Positive numbers: ";
    filter(nums, 7, isPositive);

    return 0;
}