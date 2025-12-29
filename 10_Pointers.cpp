#include <iostream>
using namespace std;

int main()
{
     // 1. BASIC POINTER CONCEPT
     int value = 10;
     int *ptr = &value; // ptr stores the address of value
     // The asterisk (*) indicates that ptr is a pointer (You only use * when declaring a pointer. More like int* ptr. After that you can just use ptr to refer to the pointer)
     // You can also do: int *ptr; ptr = &value;
     // The ampersand (&) gets the address of value (In the pointer type that matches the value datatype)
     // You also need to define the correct pointer type (int*, char*, etc.) based on the data type it points to
     // Accessing pointer value: ptr gives the address of value
     // Dereferencing a pointer: *ptr gives the value at that address

     cout << "--- Basic Pointer ---" << endl;
     cout << "Value: " << value << endl;              // 10
     cout << "Address (&value): " << &value << endl;  // Memory address
     cout << "Pointer holds: " << ptr << endl;        // Same memory address
     cout << "Dereferenced (*ptr): " << *ptr << endl; // 10 (the value at that address)
     cout << "value + 5: " << (*ptr) + 5 << endl;     // 15
     cout << "----------------------\n"
          << endl;

     // 2. POINTER ARITHMETIC WITH ARRAYS
     // An array name is essentially a pointer to its first element.
     int arr[3] = {10, 20, 30};
     int *p = arr; // Same as: int* p = &arr[0];
     // Pointer need to be of the same type as the array elements

     cout << "--- Pointer Arithmetic ---" << endl;

     // Incrementing a pointer moves it by the size of the data type (e.g., 4 bytes for int)
     cout << "Position 0: " << *p << " at " << p << endl;

     p++; // Move to next integer
     cout << "Position 1: " << *p << " at " << p << endl;

     p++; // Move to next integer
     cout << "Position 2: " << *p << " at " << p << endl;

     p = p - 2; // Reset pointer back to start. Move back two integers
     cout << "Reset to Position 0: " << *p << " at " << p << endl;

     // Subtraction: Getting the distance between two pointers
     int *start = &arr[0];
     int *end = &arr[2];
     cout << "Distance between pointers: " << (end - start) << " elements" << endl;
     cout << "----------------------\n"
          << endl;

     cout << "arr[1]=" << arr[1] << "  ==  *(arr + 1)=" << *(arr + 1) << endl
          << endl;

     // 3. DYNAMIC MEMORY (The Heap)
     // 'new' allocates memory that stays alive until you manually delete it.
     cout << "--- Dynamic Memory ---" << endl;
     int *dynamicArray = new int[5]; // Allocated on the Heap

     for (int i = 0; i < 5; i++)
     {
          *(dynamicArray + i) = (i + 1) * 10; // Using pointer arithmetic to set values
     }

     cout << "Value at index 3: " << dynamicArray[3] << endl;

     // CRITICAL: Always free heap memory
     delete[] dynamicArray;
     dynamicArray = nullptr; // Reset to null to avoid "dangling pointer" errors

     cout << "Memory freed successfully." << endl;

     return 0;
}