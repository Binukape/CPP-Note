#include <iostream>
#include <string>

using namespace std;

int main()
{
    // 0. Declaration without initialization
    int arr[5];                                             // Elements contain garbage values
    cout << "Garbage value in arr[0]: " << arr[0] << endl;  // Outputs garbage value
    arr[0] = 10;                                            // Assigning value to first element
    cout << "Assigned value in arr[0]: " << arr[0] << endl; // Outputs 10
    // int arr[5]; arr={1,2,3,4,5}; Does not work in C++. You will have to assign values individually or during declaration.
    // int arr[5] = {}; // All elements initialized to 0
    // int arr[5] = {0}; // All elements initialized to 0
    // int arr[5] = {1}; // First element is 1, rest are initialized to 0
    // int arr[5] = {1,2,3}; // Remaining elements will be initialized to 0

    // 1. Declaration and Initialization
    int scores[5] = {90, 85, 70, 95, 80};
    // Alternatively: int scores[] = {90, 85, 70, 95, 80};
    // But int score[]; wont work as size must be known at compile time.

    // 2. Accessing elements (Reading)
    cout << "First score: " << scores[0] << endl;

    // 3. Modifying elements (Writing)
    scores[2] = 75; // Changes 70 to 75

    // 4. Looping through an array
    cout << "All scores: ";
    for (int i = 0; i < 5; i++)
    {
        cout << scores[i] << " ";
    }
    cout << endl;

    // 5. Modern C++ Range-based for loop
    int sum = 0;
    for (int s : scores)
    {
        sum += s;
    }
    cout << "Average: " << sum / 5.0 << endl;

    // Size being a variable in C++
    int n;
    cout << "Enter number of elements: ";
    cin >> n;
    // int numbers[n]; // Variable Length Array (VLA) - Note: VLAs are not part of standard C++, but some compilers support them.
    int *numbers = new int[n];                                                  // Dynamic array allocation
    cout << "Address of first element of the array: " << numbers << endl;       // Address of first element of the array
    cout << "First element of the array (uninitialized): " << *numbers << endl; // First element of the array (uninitialized)
    for (int i = 0; i < n; i++)
    {
        cin >> numbers[i];
    }
    // int *numbers = new int[n] {0}; // All elements initialized to 0
    // int *numbers2 = new int[3] {2,4,6};
    cout << "Address of first element of the array: " << numbers << endl;     // Address of first element of the array
    cout << "First element of the array (initialized): " << *numbers << endl; // First element of the array (initialized)
    // Using numbers will only point to the 1st element of the array. But if we use numbers + i, it will point to the ith element of the array.
    // To get the corresponding value, we can dereference it using *(numbers + i)
    // But when we use numbers[i], it is equivalent to *(numbers + i)
    cout << "You entered: ";
    for (int i = 0; i < n; i++)
    {
        cout << numbers[i] << " ";
    }
    cout << endl;
    delete[] numbers;  // Free dynamically allocated memory
    numbers = nullptr; // Avoid dangling pointer

    // Multi-dimensional array
    //  A 2x3 matrix (2 rows, 3 columns)
    int matrix[2][3] = {
        {1, 2, 3}, // Row 0
        {4, 5, 6}  // Row 1
    };
    cout << "Element at row 1, col 2: " << matrix[1][2] << endl; // Outputs 6
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            cout << matrix[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}