#include <iostream>

using namespace std;

int main()
{
    // ==========================================================================================
    // 1. STACK ALLOCATION
    // ==========================================================================================
    // Variables created like this are stored on the STACK.
    // The "Stack" is a fast memory area managed automatically by the compiler.
    // The "Stack" is like a physical stack of trays. It is fast because the compiler pre-calculates
    // exactly how much space every variable needs BEFORE the program runs (at compile time).
    // This is why static arrays (e.g., int arr[10]) must have a constant size; the compiler
    // needs to know the "Blueprint" size of the function's memory frame.
    {
        cout << "--- Stack Allocation ---" << endl;

        // stackVar is created on the STACK.
        // The computer knows exactly where it is based on a fixed offset from the start of the block.
        int stackVar = 10;
        cout << "stackVar value: " << stackVar << endl;

    } // <--- SCOPE ENDS HERE: The tray is "popped" off the stack. ( The memory is "popped" off the stack )
    // stackVar is DELETED automatically by the CPU. You don't have to do anything.

    // So outside that block we can't access stackVar anymore.
    // cout << stackVar; // This would cause a compile error!

    // SCOPE PERSISTENCE:
    // If we define a variable outside a block, it stays on the stack until the MAIN ends.
    int persistentVar = 20;
    {
        persistentVar += 5; // We can still see and modify it here.
        cout << "persistentVar inside block: " << persistentVar << endl;
    }
    cout << "persistentVar outside block: " << persistentVar << endl;

    cout << "\n----------------------------\n"
         << endl;

    // ==========================================================================================
    // 2. HEAP ALLOCATION (Single Variable)
    // ==========================================================================================
    // The "Heap" is a huge pool of memory (the "Warehouse").
    // Unlike the Stack, the computer DOES NOT clean this up for you.
    // If you don't delete it, the memory stays "borrowed" until the program closes (Memory Leak).
    cout << "--- Heap Allocation (Single) ---" << endl;

    // IMPORTANT CONCEPT: TWO-PART STORAGE
    // 1. 'heapPtr' is a variable that lives on the STACK (holding a memory address).
    // 2. 'new int' creates the actual data on the HEAP.
    // The pointer on the Stack "points" to the data in the Heap.
    // The new operator returns the address (in the correct pointer type) of the newly created Heap data.
    int *heapPtr = new int;

    // Use the dereference operator (*) to "travel" from the Stack address to the Heap data.
    *heapPtr = 100;

    cout << "Value on Heap: " << *heapPtr << endl;
    cout << "Address stored in the pointer: " << heapPtr << endl;
    cout << "Address of the pointer variable itself (on Stack): " << &heapPtr << endl;

    // THE DELETE RULE:
    // We pass 'heapPtr' to delete. This tells C++: "Go to the address stored in heapPtr
    // and free that memory on the Heap."
    // We NEVER do 'delete &heapPtr' because we cannot delete memory on the Stack!
    delete heapPtr;

    // DANGLING POINTER PREVENTION:
    // After delete, heapPtr still holds the old address, but the "house" at that address is gone.
    // We set it to nullptr so we don't accidentally try to use "garbage" memory.
    heapPtr = nullptr;

    cout << "\n----------------------------\n"
         << endl;

    // ==========================================================================================
    // 3. DYNAMIC ARRAYS (Heap Arrays)
    // ==========================================================================================
    // Dynamic arrays are necessary because Stack arrays require a constant size at compile-time.
    // Since the Heap is a warehouse, we can ask for any amount of space while the program runs.
    cout << "--- Dynamic Array (Heap) ---" << endl;

    int size;
    cout << "Enter how many numbers you want to store (Runtime Size): ";
    size = 3; // This could be user input
    cout << size << endl;

    // 'new int[size]' finds a contiguous (side-by-side) block of memory for 'size' integers.
    // The address of the FIRST element is returned and stored in our Stack-pointer 'dynamicArray'.
    int *dynamicArray = new int[size];

    // Array indexing [i] works by taking the base address and "jumping" i steps forward.
    // Address of index i = BaseAddress + (i * sizeof(int))
    for (int i = 0; i < size; i++)
    {
        dynamicArray[i] = (i + 1) * 5;
        cout << "Array index " << i << " holds: " << dynamicArray[i] << endl;
    }

    // IMPORTANT: For arrays, you MUST use 'delete[]'.
    // If you just used 'delete', only the first integer would be freed, causing a leak
    // for the rest of the array. The [] tells C++ to look at the internal "header"
    // to see how many elements were in that block and free them all.
    delete[] dynamicArray;
    dynamicArray = nullptr;

    cout << "\n----------------------------\n"
         << endl;
    cout << "Summary: Stack variables are automatic. Heap variables are manual." << endl;
    cout << "Memory cleanup complete. Program ending..." << endl;

    return 0;
}