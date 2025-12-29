#include <iostream>
using namespace std;

int main()
{
    int n;
    cin >> n;
    if (n % 2 == 0)
    {
        cout << "Even" << endl;
    }
    else
    {
        cout << "Odd" << endl;
    }

    for (int i = 0; i < n; i++)
    {
        cout << i << " ";
    }

    int m = 1;
    while (m <= n)
    {
        cout << m << " ";
        m++;
    }
    cout << m << endl;

    do
    {
        cout << "This will print at least once." << endl;
        m--;
    } while (m > 1);
    cout << "Final value of m: " << m << endl;

    {
        m++;
        cout << "Value of m inside block: " << m << endl;
    }
    cout << "Value of m outside block: " << m << endl;

    {
        m = 100;
        cout << "Value of m inside block: " << m << endl;
    }
    cout << "Value of m outside block: " << m << endl;

    {
        int m = 200;
        cout << "Value of m inside block: " << m << endl;
    }
    cout << "Value of m outside block: " << m << endl;

    int number = 10;
    while (true)
    {
        if (number < 0)
        {
            break;
        }
        cout << number << " ";
        number--;
    }
    return 0;
}