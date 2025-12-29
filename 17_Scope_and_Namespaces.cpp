/**
 * =================================================================================================
 * THE ULTIMATE GUIDE TO C++ SCOPES & NAMESPACES
 * =================================================================================================
 * * TABLE OF CONTENTS:
 * * 1. GLOBAL SCOPE (Visible Everywhere)
 * * 2. NAMESPACES (Avoiding Name Collisions)
 * * 3. SHADOWING (Local hides Global)
 * * 4. STATIC SCOPE (Memory Persistence)
 * * 5. PASS BY REFERENCE (Modifying 'main' from outside)
 * * 6. BLOCK SCOPE (The Lifetime of Variables)
 * * =================================================================================================
 */

#include <iostream>
using namespace std;

// =================================================================================================
// 1. GLOBAL SCOPE
// =================================================================================================
// This variable is visible to EVERY function in this file.
// It is created when the program starts and dies when the program ends.
int sharedValue = 100;

// =================================================================================================
// 2. NAMESPACES
// =================================================================================================
// Namespaces are like "Last Names" for variables.
// They prevent conflicts when two libraries use the same variable name.

namespace Physics
{
    int gravity = 10; // Physics::gravity

    void calculate()
    {
        cout << "[Physics] Calculating fall speed..." << endl;
    }
}

namespace Math
{
    int gravity = 500; // This does NOT conflict with Physics::gravity

    // NESTED NAMESPACE
    namespace Advanced
    {
        int pi = 314159;
    }
}

// =================================================================================================
// 3. FUNCTIONS & STATIC VARIABLES
// =================================================================================================

// Function A: Modifies the Global Variable
void modifyGlobal()
{
    sharedValue = 999; // Finds the global variable and updates it permanently
    // To access global variables, you can just use their name directly.
    // But if it is in the main() function, that's a different story (see below).
}

// Function B: Using "Pass By Reference" to modify a variable in Main
// The '&' means we are receiving the ACTUAL memory address, not a copy.
void modifyMainVar(int &refVar)
{
    refVar = 5000; // Changes the variable inside main() directly
    // If we didn't use '&', it would only change a local copy.
}

// Function C: Static Variables (The "Memory" Variable)
void counterFunction()
{
    // A 'static' variable inside a function is initialized ONLY ONCE.
    // It does NOT die when the function ends. It "remembers" its value.
    // But still, its SCOPE is limited to this function only.
    // It's just that its value persists between calls.
    static int count = 0;

    count++;
    cout << "Function called " << count << " times." << endl;
}

// =================================================================================================
// 4. MAIN EXECUTION
// =================================================================================================
int main()
{
    cout << "=== 1. GLOBAL SCOPE ===" << endl;
    cout << "Global sharedValue: " << sharedValue << endl;

    modifyGlobal(); // Changes global variable to 999
    cout << "Global sharedValue (After Function): " << sharedValue << endl
         << endl;

    cout << "=== 2. SHADOWING (Global vs Local) ===" << endl;
    // We declare a NEW local variable with the SAME NAME as the global one.
    int sharedValue = 10;

    cout << "Local sharedValue: " << sharedValue << endl; // Prints 10 (Local wins)

    // KEY CONCEPT: The Scope Resolution Operator (::)
    // If we want the GLOBAL variable while shadowed, we put :: in front.
    cout << "Global sharedValue (using ::): " << ::sharedValue << endl
         << endl; // Prints 999

    cout << "=== 3. NAMESPACES ===" << endl;
    // Accessing variables from specific namespaces
    cout << "Physics Gravity: " << Physics::gravity << endl;
    cout << "Math Gravity: " << Math::gravity << endl;
    cout << "Advanced Pi: " << Math::Advanced::pi << endl;

    Physics::calculate();

    // THE 'USING' KEYWORD (Lazy Mode)
    // Be careful! This allows you to drop the prefix, but risks collisions again.
    {
        using namespace Physics;
        cout << "Gravity (inside using block): " << gravity << endl; // Defaults to Physics::gravity
    }
    cout << endl;

    cout << "=== 4. PASS BY REFERENCE ===" << endl;
    int myScore = 50;
    cout << "Score Before: " << myScore << endl;

    modifyMainVar(myScore); // Sending the variable's address to the function

    cout << "Score After: " << myScore << endl
         << endl; // It changed to 5000!

    cout << "=== 5. STATIC VARIABLES (Function Memory) ===" << endl;
    // Watch how 'count' remembers its value between calls
    counterFunction(); // count = 1
    counterFunction(); // count = 2
    counterFunction(); // count = 3
    cout << endl;

    cout << "=== 6. BLOCK SCOPE (Lifetime) ===" << endl;
    // Variables created in a block {...} die instantly at the closing brace.
    {
        int tempVar = 777;
        cout << "Inside Block: " << tempVar << endl;
    }
    // cout << tempVar; // ERROR! 'tempVar' is undefined here. It is dead.

    return 0;
}