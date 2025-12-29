#include <iostream>
#include <string>

using namespace std;

// Function declaration syntax
// return_type function_name(parameter_list);

// Function Prototypes (Telling the compiler about the functions before their actual definitions)
int add(int, int);
void great();

// Main function has to return int. (return 0; indicates successful completion)
int main()
{
    great();
    int a = 5;
    int b = 10;
    int sum = add(a, b);
    cout << "Sum of " << a << " and " << b << " is: " << sum << endl;
    return 0;
}

int add(int x, int y)
{
    return x + y;
}

void great()
{
    cout << "Hello! Welcome to the function demonstration in C++." << endl;
}