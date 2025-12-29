/*
 * ======================================================================================
 * MASTER GUIDE: C++ OPERATOR OVERLOADING (NO VECTORS VERSION)
 * ======================================================================================
 * * CORE CONCEPT:
 * Operator overloading allows you to redefine how standard operators (+, -, <<, ==)
 * behave when used with your custom classes.
 *
 * THE "MAGIC" TRICK (Syntactic Sugar):
 * Operators are just function calls in disguise.
 * - You write:   ObjectA + ObjectB
 * - C++ sees:    ObjectA.operator+(ObjectB)
 *
 * RULES AND RESTRICTIONS:
 * 1. Cannot create new operators (no 'operator**' for power).
 * 2. Cannot change precedence (PEMDAS stays the same; * is always before +).
 * 3. Cannot change arity (you cannot make '+' take 3 arguments).
 * 4. FORBIDDEN OPERATORS (The "Untouchables"):
 * - .   (Member access)
 * - .* (Pointer-to-member access - STRICTLY FORBIDDEN)
 * - ::  (Scope resolution)
 * - ?:  (Ternary conditional)
 * - sizeof
 * - typeid
 *
 * ======================================================================================
 */

#include <iostream>

// We will use the "Wallet" analogy.
// A Wallet holds cash (int) and a simple list of transactions (array).
class Wallet
{

private:
    /* * THE NIGHTCLUB ANALOGY: PRIVATE MEMBERS
     * These variables are the VIPs inside the nightclub.
     * They are hidden behind the "private" wall.
     * Only "Member Functions" (Staff) can access them directly.
     */
    int cash;

    // A simple fixed-size array
    int transactions[100]; // Can hold up to 100 transaction records
    int txCount;           // Keeps track of how many slots we used

public:
    // Constructor: Sets up the initial state of the object
    Wallet(int amount) : cash(amount), txCount(0)
    {
        // Record the initial amount as the first transaction
        transactions[txCount] = amount;
        txCount++;
    }

    // ==================================================================================
    // *** THEORY: BINARY OPERATORS ***
    // ==================================================================================
    /* * WHAT IS A BINARY OPERATOR?
     * "Binary" means "Two". These operators require TWO participants.
     * Examples: + (Plus), - (Minus), * (Multiply), / (Divide), == (Equals).
     * * STRUCTURE:
     * LeftOperand + RightOperand
     * (Caller)      (Argument)
     *
     * HOW IT WORKS (Member Function):
     * The object on the LEFT calls the function. The object on the RIGHT is passed as an argument.
     * - Logic:  w1 + w2
     * - C++ sees: w1.operator+(w2)
     */

    // ==================================================================================
    // 1. ARITHMETIC OPERATOR (+) - MEMBER FUNCTION (BINARY)
    // ==================================================================================
    /*
     * LOGIC:
     * We want: Wallet C = Wallet A + Wallet B;
     * * THE "LEFT SIDE" RULE:
     * When defined inside the class, the object on the LEFT (Wallet A) calls the function.
     * - 'this' pointer refers to Wallet A.
     * - The argument 'other' refers to Wallet B.
     *
     * RETURN TYPE (Wallet):
     * We return by VALUE (not reference).
     * Why? Because we are calculating a NEW sum. We cannot return a reference to a
     * result that doesn't exist yet. We must create a fresh Wallet and hand it over.
     * If instead we were adding to ourselves (like +=), we would return by REFERENCE.
     *
     * CONST CORRECTNESS:
     * - const Wallet& other: We promise not to rob (modify) Wallet B.
     * - const (at end): We promise Wallet A (this) won't change just by looking at B.
     */
    Wallet operator+(const Wallet &other) const
    {
        // 'cash' is this->cash (Left Side)
        // 'other.cash' is the Right Side
        int newTotal = this->cash + other.cash;
        return Wallet(newTotal);
    }

    // ==================================================================================
    // 2. EQUALITY OPERATOR (==) - (BINARY)
    // ==================================================================================
    /*
     * Simply compares the contents and returns true or false.
     * Note: In C++20, this can often be replaced by the Spaceship Operator (<=>).
     */
    bool operator==(const Wallet &other) const
    {
        return this->cash == other.cash;
    }

    // ==================================================================================
    // *** THEORY: UNARY OPERATORS ***
    // ==================================================================================
    /* * WHAT IS A UNARY OPERATOR?
     * "Unary" means "One". These operators require only ONE participant.
     * Examples: ++ (Increment), -- (Decrement), - (Negative sign like -5), ! (Not).
     * * STRUCTURE:
     * ++Operand   (Prefix)
     * Operand++   (Postfix)
     * * HOW IT WORKS (Member Function):
     * There is NO "other" object. The object operates on ITSELF.
     * - Logic:    ++w1
     * - C++ sees: w1.operator++()
     * - 'this' refers to w1. The argument list is empty.
     */

    // ==================================================================================
    // 3. INCREMENT OPERATORS (++) - (UNARY)
    // ==================================================================================
    /*
     * PREFIX (++w): Increment, then return the object.
     * Returns Wallet& (Reference) because we want to return the ACTUAL object
     * that was just changed, allowing for things like: ++++w;
     */
    Wallet &operator++()
    {
        this->cash++;

        // Add record to our array if we have space
        if (txCount < 100)
        {
            transactions[txCount] = 1; // Record the $1 increase
            txCount++;
        }

        return *this; // Return reference to myself
    }

    /*
     * POSTFIX (w++): Return old value, then increment.
     * C++ distinguishes Postfix from Prefix by looking for a dummy 'int' argument.
     * * LOGIC:
     * 1. Save the current state (temp).
     * 2. Increment the real object.
     * 3. Return the saved old state.
     */
    Wallet operator++(int)
    {
        Wallet temp = *this; // Save old state (Snapshot)

        this->cash++; // Increment actual object
        if (txCount < 100)
        {
            transactions[txCount] = 1;
            txCount++;
        }

        return temp; // Return the snapshot (Old Value)
    }

    // ==================================================================================
    // 4. SUBSCRIPT OPERATOR ([])
    // ==================================================================================
    /*
     * Allows the object to behave like an array.
     * Usage: myWallet[0] to access the first transaction.
     * * We usually provide TWO versions:
     * 1. Non-Const: Allows writing (myWallet[0] = 50).
     * 2. Const: Allows reading only (int x = myWallet[0]).
     */

    // Version 1: Write access
    int &operator[](int index)
    {
        // Basic C++ safety check
        if (index < 0 || index >= txCount)
        {
            // In a real app, you might throw an exception here.
            // For now, we return the first valid item just to prevent a crash.
            return transactions[0];
        }
        return transactions[index]; // Returns a reference to the actual int in memory so that they can change it.
    }

    // Version 2: Read-only access
    const int &operator[](int index) const // Used & for make it lighter by not making a copy. But the const protects it from changing.
    // The first const means the returned int reference is const (cannot be modified).
    // The const at the end means this function does not modify the Wallet object.
    {
        if (index < 0 || index >= txCount)
        {
            return transactions[0];
        }
        return transactions[index];
    }

    // ==================================================================================
    // 5. FUNCTION CALL OPERATOR () - FUNCTORS
    // ==================================================================================
    /*
     * Allows the object to be used like a function.
     * Usage: myWallet(50);
     * Scenario: Let's say calling the wallet like a function adds money to it.
     */
    void operator()(int moneyToAdd)
    {
        this->cash += moneyToAdd;
        if (txCount < 100)
        {
            transactions[txCount] = moneyToAdd;
            txCount++;
        }
        std::cout << "[Functor Called] Added " << moneyToAdd << " to wallet." << std::endl;
    }

    // ==================================================================================
    // 6. THE FRIEND DECLARATION (For Output Stream)
    // ==================================================================================
    /*
     * THE NIGHTCLUB ANALOGY: THE PERMISSION SLIP
     * We want to implement: std::cout << myWallet
     * * PROBLEM:
     * - The Left Side is 'std::cout'.
     * - 'cout' belongs to the System (std::ostream), not us.
     * - We cannot add member functions to the System's class.
     * * SOLUTION:
     * - We must write a GLOBAL function (outside the class).
     * - But a global function cannot see 'private' variables (VIPs).
     * * THE FIX:
     * - We list the function here with the 'friend' keyword.
     * - This tells the class security: "Let this specific function see my private data."
     */
    friend std::ostream &operator<<(std::ostream &os, const Wallet &w);
    // & is there to show we are returning the stream by reference to allow chaining. We are not copying the whole stream.
};

// ==================================================================================
// 7. OUTPUT OPERATOR (<<) - IMPLEMENTATION (GLOBAL)
// ==================================================================================
/*
 * This function is OUTSIDE the class. It is a "Non-Member".
 * * WHY RETURN std::ostream&?
 * - To allow CHAINING.
 * - Logic: cout << w1 << w2;
 * - (cout << w1) runs first. It prints w1.
 * - It MUST return the 'cout' object back so it can be used for (<< w2).
 * - If it returned void, the line would break.
 */
std::ostream &operator<<(std::ostream &os, const Wallet &w)
{
    // Because of the 'friend' line above, we can access w.cash directly!
    os << "Wallet[Cash: $" << w.cash << " | Transactions: " << w.txCount << "]";
    return os;
}
// Apart from =,[],(),-> all the other operators can be overloaded as member functions or as non-member functions (In the global).

// ==================================================================================
// MAIN EXECUTION
// ==================================================================================

int main()
{
    std::cout << "--- CREATION ---" << std::endl;
    Wallet w1(100);
    Wallet w2(50);
    std::cout << "w1: " << w1 << std::endl; // Uses operator<<
    std::cout << "w2: " << w2 << std::endl;

    std::cout << "\n--- ARITHMETIC (+) ---" << std::endl;
    // Uses operator+
    // w1 is 'this', w2 is 'other'
    Wallet w3 = w1 + w2;
    std::cout << "w3 (w1 + w2): " << w3 << std::endl;

    std::cout << "\n--- EQUALITY (==) ---" << std::endl;
    if (w1 == w2)
    {
        std::cout << "Wallets are equal." << std::endl;
    }
    else
    {
        std::cout << "Wallets are NOT equal." << std::endl;
    }

    std::cout << "\n--- INCREMENT (++) ---" << std::endl;
    std::cout << "Original w1: " << w1 << std::endl;

    // Prefix (++w1): Increments, then returns NEW value
    std::cout << "Prefix (++w1): " << ++w1 << " (Value changed immediately)" << std::endl;

    // Postfix (w1++): Returns OLD value, then increments
    std::cout << "Postfix (w1++): " << w1++ << " (Printed OLD value)" << std::endl;
    std::cout << "After Postfix:  " << w1 << " (Now it shows the incremented value)" << std::endl;

    std::cout << "\n--- SUBSCRIPT ([]) ---" << std::endl;
    // We access the transaction history inside the wallet
    // w1 has had a few changes now (creation, prefix ++, postfix ++), so it has history.
    // This uses the non const operator[]
    std::cout << "Transaction 0 (Initial): " << w1[0] << std::endl;
    std::cout << "Transaction 1 (Prefix):  " << w1[1] << std::endl;

    // Modify history using [] (Non-const version)
    w1[0] = 999;
    std::cout << "Modified Transaction 0:  " << w1[0] << std::endl;

    // Const version demonstration
    std::cout << "\n--- TEST: CONST VERSION ---" << std::endl;

    // Create a "Const Reference" (A read-only alias for w1)
    const Wallet &readOnlyRef = w1;

    // This line NOW uses the 'const int& operator[]'
    // Because 'readOnlyRef' is locked, C++ is forced to use the read-only function.
    std::cout << "Reading from Const Wallet: " << readOnlyRef[0] << std::endl;

    // UNCOMMENTING THE NEXT LINE WILL FAIL:
    // readOnlyRef[0] = 500; // Error: assignment of read-only location

    std::cout << "\n--- FUNCTOR / FUNCTION CALL () ---" << std::endl;
    // Using the object like a function
    w1(500); // Adds 500 to cash
    std::cout << "After w1(500): " << w1 << std::endl;

    return 0;
}