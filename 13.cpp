#include <iostream>
using namespace std;

// Instead of writing: void (*ptr)(int, int)
// We define a type called "MathFunc"
using MathFunc = int (*)(int, int);

int add(int a, int b) { return a + b; }

int main()
{
    MathFunc myCalc = add;
    cout << myCalc(10, 5); // Outputs 15
}