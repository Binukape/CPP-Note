/*
 * ======================================================================================
 * MASTER GUIDE: C++ ENUMERATIONS (ENUMS)
 * ======================================================================================
 * * CONCEPT:
 * Enums let you replace "Magic Numbers" (0, 1, 2) with readable labels (RED, GREEN, BLUE).
 *
 * * TYPES:
 * 1. UNSCOPED ENUM (Legacy/C-Style): enum Name { A, B };
 * - Dangerous: Names leak into global scope.
 * 2. SCOPED ENUM (Modern/Recommended): enum class Name { A, B };
 * - Safe: Names are hidden inside the class. No implicit conversion to int.
 *
 * ======================================================================================
 */

#include <iostream>

// ==================================================================================
// 1. LEGACY ENUM (The Old Way)
// ==================================================================================
// By default, the first item is 0, the next is 1, etc.
enum TrafficLight
{
    RED,    // 0
    YELLOW, // 1
    GREEN   // 2
};
// PROBLEM: I cannot define another enum with 'RED' because 'RED' is already taken globally.

// Custom Values: You can manually assign numbers.
enum ServerStatus
{
    IDLE = 10,
    RUNNING = 20,
    ERROR = 404
};

// ==================================================================================
// 2. MODERN ENUM CLASS (The Safe Way)
// ==================================================================================
// The names 'Brown', 'Blue', 'Green' are locked INSIDE 'EyeColor'.
enum class EyeColor
{
    Brown,
    Blue, // This 'Blue' does NOT clash with ScreenColor::Blue
    Green
};

// We can specify the underlying type (e.g., : char) to save memory.
// Default is 'int' (4 bytes). 'char' is 1 byte.
enum class ScreenColor : char
{
    Red,
    Green,
    Blue
};

int main()
{
    std::cout << "--- 1. USING LEGACY ENUMS ---\n";

    TrafficLight light = RED;

    // The RED is like a variable name that points to the integer value.

    // Dangerous Feature: Implicit Conversion
    // Legacy enums act exactly like integers.
    int value = light;
    std::cout << "Light Value: " << value << " (RED is 0)\n";

    if (light == 0)
    {
        std::cout << "Stop! The light is Red.\n";
    }

    std::cout << "\n--- 2. USING ENUM CLASS (Recommended) ---\n";

    EyeColor eye = EyeColor::Brown;
    // ERROR: int x = eye;
    // ^ Enum classes do NOT turn into integers automatically. This prevents bugs.

    // If you REALLY need the integer value, you must cast it explicitly:
    int eyeval = static_cast<int>(eye);
    std::cout << "Eye Color Value: " << eyeval << "\n";

    ScreenColor screen = ScreenColor::Blue;
    int screenVal = static_cast<int>(screen);
    std::cout << "Screen Color Value: " << screenVal << "\n";

    // Standard usage: Comparison
    if (screen == ScreenColor::Blue)
    {
        std::cout << "The screen is Blue.\n";
    }

    std::cout << "\n--- 3. ENUMS IN SWITCH STATEMENTS ---\n";

    // Enums are perfect for Switch cases because they cover a fixed set of options.
    switch (screen)
    {
    case ScreenColor::Red:
        std::cout << "Displaying Red Pixels...\n";
        break;
    case ScreenColor::Green:
        std::cout << "Displaying Green Pixels...\n";
        break;
    case ScreenColor::Blue:
        std::cout << "Displaying Blue Pixels...\n";
        break;
    }

    return 0;
}