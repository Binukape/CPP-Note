#include <iostream>
#include <string>
using namespace std;

int main()
{
    string s;
    cout << "Enter a string: ";
    getline(cin, s);
    cout << "You entered: " << s << endl;

    s.push_back('!');
    cout << "After push back: " << s << endl;

    s.pop_back();
    cout << "After pop back: " << s << endl;
    return 0;

    int n1;
    cin >> n1;
    cout << "You entered: " << n1 << endl;
}