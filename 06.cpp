#include <iostream>
using namespace std;

int fibonacci(int n)
{
    // Base Cases: position 0 is 0, position 1 is 1
    if (n == 0)
        return 0;
    if (n == 1)
        return 1;

    // Recursive Step
    return fibonacci(n - 1) + fibonacci(n - 2);
}

int main()
{
    int pos = 6;
    cout << "Fibonacci number at position " << pos << " is: " << fibonacci(pos) << endl;
    return 0;
}