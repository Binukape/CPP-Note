/*
 * ======================================================================================
 * THE ULTIMATE C++ STL MASTER GUIDE (4-PART EDITION)
 * ======================================================================================
 * This guide covers the four pillars of the Standard Template Library:
 * 1. CONTAINERS: Where data is stored.
 * 2. ITERATORS:  How we navigate the data (The Bridge).
 * 3. ALGORITHMS: How we manipulate the data (The Logic).
 * 4. FUNCTIONS:  How we customize the logic (Functors & Lambdas).
 *
 * REQUIRED HEADERS:
 */
#include <iostream>
#include <vector>     // Sequence
#include <list>       // Sequence
#include <map>        // Associative
#include <set>        // Associative
#include <stack>      // Adapter
#include <algorithm>  // Algorithms
#include <numeric>    // Numeric Algorithms
#include <iterator>   // Iterator helpers (std::advance, std::distance)
#include <functional> // Built-in Functors

// Helper to print for demonstration
template <typename T>
void print(const T &container, std::string label)
{
    std::cout << label << ": { ";
    for (const auto &val : container)
        std::cout << val << " ";
    std::cout << "}\n";
}

int main()
{
    // ==================================================================================
    // PART 1: CONTAINERS (The Buckets)
    // ==================================================================================
    /*
     * Containers manage memory allocation and storage for you.
     * They are split into three main types based on how they organize data.
     */
    std::cout << "=== PART 1: CONTAINERS ===\n";

    // --- A. SEQUENCE CONTAINERS (Ordered by Insertion) ---
    // 1. Vector: Contiguous memory. Fast random access. Slow insert middle.
    std::vector<int> vec = {1, 2, 3};

    // 2. List: Doubly Linked List. Scattered memory. Fast insert middle. Slow access.
    std::list<int> lst = {10, 20, 30};

    // --- B. ASSOCIATIVE CONTAINERS (Sorted by Key) ---
    // 1. Set: Unique keys, sorted automatically. Tree-based structure (Red-Black Tree).
    std::set<int> s;
    s.insert(5);
    s.insert(1);
    s.insert(5); // Duplicate 5 is ignored.
    // s[0] = 5; // ERROR: No random access [] in sets.

    // 2. Map: Key-Value pairs. Sorted by Key.
    std::map<int, std::string> m;
    m[1] = "One";
    m[50] = "Fifty";

    // --- C. CONTAINER ADAPTERS (Restricted Access) ---
    // These wrap around other containers to enforce rules (LIFO/FIFO).
    // They DO NOT support Iterators. You cannot loop through a stack.
    std::stack<int> stk;
    stk.push(100);
    // stk.begin(); // ERROR: Stacks have no iterators.

    // ==================================================================================
    // PART 2: ITERATORS (The Bridge)
    // ==================================================================================
    /*
     * Iterators are "Smart Pointers" that connect Containers to Algorithms.
     * They allow algorithms to process data without knowing the container type.
     *
     * HIERARCHY OF POWER (Important!):
     * 1. Random Access Iterator (Strongest): Can jump (+5, -2). Used by Vector, Array.
     * 2. Bidirectional Iterator: Can move ++ and --. Used by List, Map, Set.
     * 3. Forward Iterator: Can only move ++. Used by forward_list.
     */
    std::cout << "\n=== PART 2: ITERATORS ===\n";

    // 1. Getting Iterators
    std::vector<int>::iterator itBegin = vec.begin(); // Points to first element
    std::vector<int>::iterator itEnd = vec.end();     // Points AFTER last element (Guard)

    // 2. Dereferencing (*it)
    // Access the value the iterator is pointing to.
    std::cout << "First Element: " << *itBegin << "\n";

    // 3. Advancing Iterators
    // Vector (Random Access) allows Math:
    auto itVec = vec.begin() + 2; // Jump 2 spots instantly.
    std::cout << "Vector Jump: " << *itVec << "\n";

    // List (Bidirectional) DOES NOT allow Math:
    auto itList = lst.begin();
    // itList = itList + 2; // ERROR! Cannot jump in a linked list.

    // We must use std::advance() helper for non-random containers.
    // It manually steps forward (++) 2 times.
    std::advance(itList, 2);
    std::cout << "List Advance: " << *itList << "\n";

    // 4. Calculating Distance
    // std::distance(start, end) counts how many steps between two iterators.
    int dist = std::distance(vec.begin(), vec.end());
    std::cout << "Distance (Size): " << dist << "\n";

    // 5. Const Iterators (Read-Only)
    // Use cbegin() / cend() when you promise not to modify data.
    std::vector<int>::const_iterator cit = vec.cbegin();
    // *cit = 999; // ERROR: Read-only iterator.

    // ==================================================================================
    // PART 3: ALGORITHMS (The Logic)
    // ==================================================================================
    /*
     * Algorithms are global functions in <algorithm> and <numeric>.
     * They process ranges defined by [begin, end).
     */
    std::cout << "\n=== PART 3: ALGORITHMS ===\n";
    std::vector<int> data = {50, 10, 40, 30, 20};

    // A. NON-MODIFYING ALGORITHMS (Just looking)

    // 1. std::count (Counts occurrences)
    int count30 = std::count(data.begin(), data.end(), 30);

    // 2. std::find (Linear Search)
    // Returns iterator to item, or .end() if missing.
    auto result = std::find(data.begin(), data.end(), 40);
    if (result != data.end())
    {
        std::cout << "Found 40!\n";
    }

    // B. MODIFYING ALGORITHMS (Changing content)

    // 1. std::sort (Ordering)
    // REQUIRES: Random Access Iterators.
    // Works on Vector/Deque. CRASHES/FAILS on List (List has its own .sort()).
    std::sort(data.begin(), data.end());
    print(data, "Sorted Vector");

    // 2. std::reverse (Flipping)
    std::reverse(data.begin(), data.end());
    print(data, "Reversed");

    // 3. std::transform (Mapping)
    // Applies an operation to every element.
    // Arguments: InputStart, InputEnd, OutputStart, Operation
    std::transform(data.begin(), data.end(), data.begin(), [](int n)
                   {
                       return n * 2; // Double every number
                   });
    print(data, "Doubled");

    // C. NUMERIC ALGORITHMS (<numeric>)

    // 1. std::accumulate (Summing)
    // Start with 0, add every item.
    int sum = std::accumulate(data.begin(), data.end(), 0);
    std::cout << "Sum: " << sum << "\n";

    // ==================================================================================
    // PART 4: FUNCTIONS & FUNCTORS (The Customizers)
    // ==================================================================================
    /*
     * Many algorithms (like sort, transform, count_if) accept a "Strategy".
     * You can provide this strategy in 3 ways:
     * 1. Function Pointer (Old C style)
     * 2. Functor (Function Object - C++ Class)
     * 3. Lambda (Modern Inline Function)
     */
    std::cout << "\n=== PART 4: FUNCTIONS & FUNCTORS ===\n";

    std::vector<int> nums = {1, 2, 3, 4, 5, 6};

    // 1. BUILT-IN FUNCTORS (<functional>)
    // std::greater<int> is a pre-made class that does (a > b).
    // We pass it to sort to change behavior from Ascending to Descending.
    std::sort(nums.begin(), nums.end(), std::greater<int>());
    print(nums, "Sorted Descending");

    // 2. CUSTOM FUNCTORS (Class with State)
    // Let's create a functor that checks if a number is divisible by X.
    class IsDivisibleBy
    {
        int divisor; // STATE: The memory
    public:
        IsDivisibleBy(int d) : divisor(d) {}
        bool operator()(int n) const
        { // The Logic
            return n % divisor == 0;
        }
    };

    // We create an instance that remembers "3"
    int countDiv3 = std::count_if(nums.begin(), nums.end(), IsDivisibleBy(3));
    std::cout << "Divisible by 3: " << countDiv3 << "\n";

    // 3. LAMBDAS (Anonymous Functions)
    // [capture](arguments) { body }
    // Used for quick, throwaway logic.
    int limit = 4;

    // We "Capture" the local variable 'limit' so the lambda can see it.
    auto itBig = std::find_if(nums.begin(), nums.end(), [limit](int n)
                              { return n > limit; });

    if (itBig != nums.end())
    {
        std::cout << "First number > " << limit << " is " << *itBig << "\n";
    }

    return 0;
}