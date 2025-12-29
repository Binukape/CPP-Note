#include <iostream>
#include <string>

using namespace std;

// Function declaration syntax
// return_type function_name(parameter_list);

// Function Prototypes (Telling the compiler about the functions before their actual definitions)
void callByValue(int num);
void callByReference(int &num);

int main()
{
    int myNumber = 10;

    cout << "Initial Value: " << myNumber << endl;
    cout << "----------------------------" << endl;

    // 1. Testing Call by Value
    cout << "Executing Call by Value..." << endl;
    callByValue(myNumber);
    cout << "Value in main after Call by Value: " << myNumber << " (No change!)" << endl;

    cout << "----------------------------" << endl;

    // 2. Testing Call by Reference
    cout << "Executing Call by Reference..." << endl;
    callByReference(myNumber);
    cout << "Value in main after Call by Reference: " << myNumber << " (Changed!)" << endl;

    return 0;
}

// Function definitions

// Call by Value: num is a local copy
void callByValue(int num)
{
    num = num + 50;
    cout << "Inside callByValue, num is: " << num << endl;
}

// Call by Reference: num is an alias for the original variable
void callByReference(int &num)
{
    num = num + 50;
    cout << "Inside callByReference, num is: " << num << endl;
}