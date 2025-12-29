#include <iostream>

// Note: We usually pass the size because the function doesn't know how big the array is
void printArray(int arr[], int size)
{
    for (int i = 0; i < size; i++)
    {
        arr[i] *= 2; // This MODIFIES the original array in main!
        std::cout << arr[i] << " ";
    }
}

int main()
{
    int myNumbers[] = {1, 2, 3, 4};
    printArray(myNumbers, 4);
    return 0;
}

// When you pass an array to a function, it behaves like Call by Reference by default.