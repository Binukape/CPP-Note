#include <iostream>
using namespace std;

// A simple function to point to
void greet(string name)
{
    cout << "Hello, " << name << "!" << endl;
}

int main()
{
    // 1. Declare a function pointer named 'funcPtr'
    // It must match the return type (void) and parameters (string) of greet
    void (*funcPtr)(string);

    // 2. Assign the address of the function to the pointer
    // Here funcPtr points to the location of greet function
    funcPtr = &greet; // You can also just write funcPtr = greet;
    // Note: The '&' is optional when assigning function pointers
    // Similarly, the '*' is optional when calling through the pointer

    // 3. Call the function using the pointer
    funcPtr("Alice");  // Standard call style
    (*funcPtr)("Bob"); // Explicit dereference style (both work)

    return 0;
}