/*
 * ======================================================================================
 * MASTER GUIDE: ENUM FLAGS (BITMASKS)
 * ======================================================================================
 * * CONCEPT:
 * Storing multiple boolean states in a single variable using bits.
 *
 * * REQUIREMENT:
 * Values must be Powers of 2 (1, 2, 4, 8) or Hex (0x01, 0x02, 0x04).
 *
 * * OPERATORS:
 * - Combine:  |  (OR)
 * - Check:    &  (AND)
 * - Remove:   &= ~ (AND NOT)
 * - Toggle:   ^  (XOR)
 * ======================================================================================
 */

#include <iostream>

enum Color
{
    Red = 1,
    Green = 2,
    Blue = 4
};

// We use 'unsigned int' to ensure safe bitwise operations
enum FilePermission : unsigned int
{
    None = 0,         // 0000
    Read = 1 << 0,    // 0001 (1)
    Write = 1 << 1,   // 0010 (2)
    Execute = 1 << 2, // 0100 (4)
    Delete = 1 << 3   // 1000 (8)
};

int main()
{
    std::cout << "--- BITMASK FLAGS DEMO ---\n";

    // 1. COMBINING FLAGS (|)

    // Red and Blue
    int purple = Red | Blue;
    std::cout << "Purple Value (Red | Blue): " << purple << "\n";

    // We want a file that can be Read AND Written.
    // 0001 | 0010 = 0011 (3)
    unsigned int myPerms = Read | Write;

    std::cout << "Current Permissions Value: " << myPerms << "\n";

    // 2. CHECKING FLAGS (&)
    // Logic: (0011 & 0001) -> Result is 0001 (True)
    // Logic: (0011 & 0100) -> Result is 0000 (False)

    if (myPerms & Read)
    {
        std::cout << "[YES] Read permission is set.\n";
    }

    if (myPerms & Execute)
    {
        std::cout << "[YES] Execute permission is set.\n";
    }
    else
    {
        std::cout << "[NO] Execute permission is MISSING.\n";
    }

    // 3. ADDING A FLAG LATER (|=)
    std::cout << "\n>> Adding 'Execute'...\n";
    myPerms |= Execute; // Now it is 0111 (7)

    if (myPerms & Execute)
        std::cout << "[YES] Now executable.\n";

    // 4. REMOVING A FLAG (&= ~)
    // Logic: "Keep everything that is NOT Write"
    // Write is 0010. ~Write is 1101.
    // 0111 & 1101 = 0101 (Read + Execute)
    std::cout << "\n>> Removing 'Write'...\n";
    myPerms &= ~Write;

    if (myPerms & Write)
        std::cout << "Can write.\n";
    else
        std::cout << "[NO] Cannot write anymore.\n";

    // 5. TOGGLING A FLAG (^)
    // If it's on, turn it off. If it's off, turn it on.
    std::cout << "\n>> Toggling 'Read'...\n";
    myPerms ^= Read; // Read was ON, now it's OFF.

    std::cout << "Final Value: " << myPerms << "\n";

    return 0;
}