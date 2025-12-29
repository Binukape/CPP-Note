#include <iostream>
#include <string>

using namespace std;

int main()
{
    // --- 1. ARRAY OF POINTERS TO SIMPLE VARIABLES ---
    int a = 10, b = 20, c = 30;
    int *ptrArray[3]; // An array that holds 3 memory addresses

    ptrArray[0] = &a;
    ptrArray[1] = &b;
    ptrArray[2] = &c;

    cout << "--- Basic Pointer Array ---" << endl;
    for (int i = 0; i < 3; i++)
    {
        // We use * to "follow" the address stored in the array to the actual value
        cout << "Address stored at index " << i << ": " << ptrArray[i]
             << " | Value: " << *ptrArray[i] << endl;
    }

    // --- 2. ARRAY OF POINTERS TO STRINGS ---
    // This is efficient because each string can be a different length.
    // Each element is a pointer to the start of a character sequence.
    const char *titles[] = {
        "C++ Basics",
        "Pointers and Memory",
        "Advanced Programming"};

    cout << "\n--- Array of String Pointers ---" << endl;
    for (int i = 0; i < 3; i++)
    {
        cout << "Title " << i << ": " << titles[i] << endl;
    }

    // --- 3. DYNAMIC RAGGED ARRAY (POINTER TO POINTERS) ---
    // Here we use a pointer to pointers (int**) to create a 2D-like structure.
    int rows = 3;
    int **raggedArray = new int *[rows]; // Create an array of pointers on the Heap

    // Give each "row" a different number of "columns"
    int columnSizes[] = {2, 5, 3};

    for (int i = 0; i < rows; i++)
    {
        raggedArray[i] = new int[columnSizes[i]]; // Each pointer gets its own array

        // Fill the ragged array with dummy data
        for (int j = 0; j < columnSizes[i]; j++)
        {
            raggedArray[i][j] = (i + 1) * (j + 1);
        }
    }

    cout << "\n--- Navigating a Ragged Array ---" << endl;
    for (int i = 0; i < rows; i++)
    {
        cout << "Row " << i << " (Size " << columnSizes[i] << "): ";
        for (int j = 0; j < columnSizes[i]; j++)
        {
            cout << raggedArray[i][j] << " ";
        }
        cout << endl;
    }

    // --- 4. CRITICAL CLEANUP ---
    // For every 'new', there must be a 'delete'.
    // For an array of pointers, delete the "children" first, then the "parent".
    for (int i = 0; i < rows; i++)
    {
        delete[] raggedArray[i]; // Delete individual rows
    }
    delete[] raggedArray; // Delete the array of pointers itself
    // If you do this in reverse, you lose the addresses to the "rows" and create a memory leak.

    raggedArray = nullptr;

    cout << "\nMemory successfully deallocated." << endl;

    return 0;
}