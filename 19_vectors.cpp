/*
 * ======================================================================================
 * MASTER GUIDE: C++ STD::VECTOR (COMPLETE REFERENCE)
 * ======================================================================================
 * * WHAT IS A VECTOR?
 * A std::vector is a dynamic array. Unlike a standard array (int arr[10]),
 * a vector can resize itself automatically when elements are added or removed.
 *
 * MEMORY STRUCTURE:
 * - Contiguous: Elements are stored next to each other in memory (like blocks).
 * - Heap: Vectors store their data on the Heap (dynamic memory).
 *
 * ======================================================================================
 */

#include <iostream>
#include <vector> // <--- REQUIRED HEADER
#include <string> // For printing labels

// Helper function to print vector details
void printStatus(const std::vector<int> &v, std::string label)
{
    std::cout << "[" << label << "] ";
    std::cout << "Elements: { ";
    for (int n : v)
        std::cout << n << " ";
    std::cout << "} ";

    // Size: Number of elements currently holding values
    // Capacity: Number of slots allocated in memory before it needs to grow
    std::cout << "| Size: " << v.size() << " | Capacity: " << v.capacity() << std::endl;
}

int main()
{
    std::cout << "==========================================================\n";
    std::cout << "PART 1: CONSTRUCTORS (Initialization)\n";
    std::cout << "==========================================================\n";

    // 1. Default Constructor (Empty)
    std::vector<int> v1;

    // 2. Fill Constructor (Size, Value) -> Creates 5 elements, all 100
    std::vector<int> v2(5, 100);

    // 3. Initializer List (Most Common)
    std::vector<int> vec = {10, 20, 30, 40, 50};
    printStatus(vec, "Initial vec");

    // 4. Copy Constructor (Cloning)
    std::vector<int> vCopy(vec);
    printStatus(vCopy, "vCopy (Cloned from vec)");

    // 5. Range Constructor (Copying a slice from another container)
    // Copies from begin() up to (but not including) begin() + 3
    std::vector<int> vSlice(vec.begin(), vec.begin() + 3);

    std::cout << "\n==========================================================\n";
    std::cout << "PART 2: ITERATORS (Navigating the Vector)\n";
    std::cout << "==========================================================\n";
    /*
     * Iterators are like pointers that point to specific elements.
     * They allow you to traverse the container.
     */

    std::cout << "Forward Iteration (begin/end): ";
    // begin(): Points to the FIRST element
    // end():   Points to the imaginary slot AFTER the last element

    std::cout << &(*vec.begin()) << std::endl; // address of first element
    std::cout << &(*vec.end()) << std::endl;   // address of imaginary slot after last element
    // The begin and end returns a pointer to the element, so we dereference it with * to get the value.
    for (auto it = vec.begin(); it != vec.end(); ++it)
    {
        std::cout << *it << " "; // *it gets the value
    }
    std::cout << "\n";

    std::cout << "Reverse Iteration (rbegin/rend): ";
    // rbegin(): Points to the LAST element
    // rend():   Points to the imaginary slot BEFORE the first element
    for (auto rit = vec.rbegin(); rit != vec.rend(); ++rit)
    {
        std::cout << *rit << " ";
    }
    std::cout << "\n";

    // Constant Iterators (cbegin/cend)
    // Use these when you want to read-only (safety).
    auto cit = vec.cbegin();
    std::cout << "Const Iterator First Element: " << *cit << "\n";
    // *cit = 99; // ERROR! Cannot modify via const iterator.

    std::cout << "\n==========================================================\n";
    std::cout << "PART 3: CAPACITY FUNCTIONS (Memory Management)\n";
    std::cout << "==========================================================\n";

    // 1. size() - How many elements are actually there?
    std::cout << "size(): " << vec.size() << "\n";

    // 2. max_size() - Theoretical limit of elements this computer can hold
    std::cout << "max_size(): " << vec.max_size() << " (Huge number)\n";

    // 3. capacity() - How many slots are currently allocated?
    std::cout << "capacity(): " << vec.capacity() << "\n";

    // 4. empty() - Boolean check (true if size is 0)
    if (!vec.empty())
        std::cout << "empty(): False (Vector has data)\n";

    // 5. reserve(n) - CRITICAL FOR PERFORMANCE
    // Tells vector to allocate memory for 'n' items NOW.
    // Prevents expensive re-allocations later. Does NOT change size.
    vec.reserve(100);
    printStatus(vec, "After reserve(100)");

    // 6. shrink_to_fit() - Saves Memory
    // Asks the vector to reduce capacity to match the current size.
    // Useful after deleting many items to free up unused RAM.
    vec.shrink_to_fit();
    printStatus(vec, "After shrink_to_fit()");

    // 7. resize(n) - Changes ACTUAL size
    // If n > size, fills new spots with 0 (or default).
    // If n < size, deletes the extra elements.
    vec.resize(3);
    printStatus(vec, "After resize(3) (Cut off end)");

    vec.resize(6, 30);
    printStatus(vec, "After resize(6) (Added 30s)");

    std::cout << "\n==========================================================\n";
    std::cout << "PART 4: ELEMENT ACCESS (Reading/Writing)\n";
    std::cout << "==========================================================\n";

    // 1. operator[] - Fast but Unsafe
    // Does NO bounds checking. vec[999] causes undefined behavior (crash/garbage).
    std::cout << "operator[0]: " << vec[0] << "\n";

    // 2. at() - Slower but Safe
    // Checks if index exists. Throws std::out_of_range if invalid.
    try
    {
        std::cout << "at(0): " << vec.at(0) << "\n";
        // vec.at(100); // This would crash cleanly with an exception
    }
    catch (...)
    {
        std::cout << "Error caught!\n";
    }

    printStatus(vec, "Current vec for reference");
    std::cout << "\n";
    // 3. front() - Reference to First element
    std::cout << "front(): " << vec.front() << "\n";

    // 4. back() - Reference to Last element
    std::cout << "back(): " << vec.back() << "\n";

    // 5. data() - Raw Pointer Access
    // Returns int* to the underlying array. Needed for C-style APIs.
    int *rawPtr = vec.data();
    std::cout << "data(): Value at raw pointer is " << *rawPtr << "\n";

    std::cout << "\n==========================================================\n";
    std::cout << "PART 5: MODIFIERS (Changing Content)\n";
    std::cout << "==========================================================\n";
    // Resetting vector for clean examples
    vec = {1, 2, 3};

    // 1. push_back(val) - Adds to the END
    // Copies the value into the vector.
    vec.push_back(4);
    printStatus(vec, "After push_back(4)");

    // 2. pop_back() - Removes from the END
    // Destroys the last element.
    vec.pop_back();
    printStatus(vec, "After pop_back()");

    // 3. insert(iterator, val) - Adds ANYWHERE
    // WARNING: Slow (O(N)). Shifts all subsequent elements to the right.
    // Inserts 99 at the beginning.
    vec.insert(vec.begin(), 99);
    printStatus(vec, "After insert(begin, 99)");

    // 4. insert(iterator, count, val) - Insert multiple
    // Inserts two 5s at index 1.
    vec.insert(vec.begin() + 1, 2, 5);
    printStatus(vec, "After insert(pos, 2, 5)");

    // 5. emplace_back(args...) - Efficient push_back
    // Constructs the element IN PLACE inside the vector.
    // Avoids creating a temporary copy. Preferred for complex objects.
    vec.emplace_back(100);
    printStatus(vec, "After emplace_back(100)");

    // 6. emplace(iterator, args...) - Efficient insert
    vec.emplace(vec.begin(), 777);
    printStatus(vec, "After emplace(begin, 777)");

    // 7. erase(iterator) - Remove single element
    // Removes the first element.
    vec.erase(vec.begin());
    printStatus(vec, "After erase(begin)");

    // 8. erase(start_it, end_it) - Remove range
    // Removes everything from begin to end (clears vector).
    // Equivalent to clear(), but for specific ranges.
    vec.erase(vec.begin(), vec.end());
    printStatus(vec, "After erase(all)");

    // 9. assign(count, value) - Overwrite Everything
    // Throws away current data, replaces it with 3 elements of value 8.
    vec.assign(3, 8);
    printStatus(vec, "After assign(3, 8)");

    // 10. swap(vector) - Exchange contents
    // Very fast (swaps internal pointers, doesn't copy data).
    std::vector<int> otherVec = {99, 99};
    vec.swap(otherVec);
    printStatus(vec, "After swap(otherVec)");

    // 11. clear() - Nuke everything
    // Size becomes 0. Capacity usually remains high (memory not freed immediately).
    vec.clear();
    printStatus(vec, "After clear()");

    return 0;
}