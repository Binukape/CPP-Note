/**
 * =================================================================================================
 * THE ULTIMATE GUIDE TO C++ OOP (COMPLETE EDITION)
 * =================================================================================================
 * * * LEARNING PATH / TABLE OF CONTENTS:
 * * 1. STRUCTS (The Basics)
 * - Passive Data Containers
 * - Public by default
 * * 2. THE CLASS BLUEPRINT (Encapsulation & Lifecycle)
 * - Private vs Public vs Protected
 * - The 'this' Pointer
 * - Constructor Overloading (Multiple ways to create objects)
 * - Getters & Setters (Safe Access)
 * - Destructors
 * * 3. INHERITANCE (Advanced Relations)
 * - Parent -> Child relationship
 * - Accessing Protected members
 * * 4. MEMORY MANAGEMENT (Stack vs Heap)
 * - Automatic vs Manual memory
 * - Pointers and Arrows (->)
 * * 5. POLYMORPHISM (Parent Pointers & Arrays)
 * * =================================================================================================
 */

#include <iostream>
#include <string>

using namespace std;

// =================================================================================================
// 1. STRUCTS (Passive Data)
// =================================================================================================
// A Struct is a "Passive Data Container".
// KEY RULE: In a struct, everything is PUBLIC by default.
// Use structs for simple things like coordinates, vectors, or settings where privacy isn't needed.

struct Coordinate
{
    int x; // Public: Anyone can change this
    int y; // Public: Anyone can change this
};

// =================================================================================================
// 2. THE PARENT CLASS (Base Class)
// =================================================================================================
// A Class is a "Smart Object".
// KEY RULE: In a class, everything is PRIVATE by default.

class Character
{
    // ---------------------------------------------------------------------------------------------
    // CONCEPT: ENCAPSULATION
    // ---------------------------------------------------------------------------------------------
    // Encapsulation is the bundling of data (variables) and methods (functions) into a single unit.
    // It involves "Data Hiding" — restricting direct access to internal components.

    // ---------------------------------------------------------------------------------------------
    // ACCESS MODIFIER: PRIVATE
    // ---------------------------------------------------------------------------------------------
    // 'private' members are ONLY visible inside THIS class.
    // Even Child classes (Inheritance) cannot see them.
private:
    string id; // Unique ID that nobody should ever change (Totally Hidden)
    // But we can access it and modify it through getter/setter methods if needed.

    // =============================================================================================
    // CONCEPT: STATIC DATA MEMBERS (Shared Memory)
    // =============================================================================================
    // A 'static' variable is NOT stored inside each object.
    // It is stored in a separate global spot, and ALL objects share this ONE variable.
    // We use this to count how many Characters exist in the entire game.
    // This is in private because we don't want outside code changing it directly.
    static int population;

    // ---------------------------------------------------------------------------------------------
    // ACCESS MODIFIER: PROTECTED
    // ---------------------------------------------------------------------------------------------
    // 'protected' members are visible inside THIS class AND inside Child classes.
    // 'main()' still cannot see them.
    // This is for "Family Secrets" shared with children.
protected:
    int health;
    string name;

    // ---------------------------------------------------------------------------------------------
    // ACCESS MODIFIER: PUBLIC
    // ---------------------------------------------------------------------------------------------
    // 'public' members are visible EVERYWHERE.
    // This is the "Interface" of the object.
public:
    // =============================================================================================
    // CONCEPT: CONSTRUCTOR RULES (Public vs Private)
    // =============================================================================================
    // QUESTION: Must the constructor be Public?
    // ANSWER: YES, usually. If you make it Private, 'main()' cannot create objects of this class.
    // (Private constructors are only used in advanced patterns like "Singletons").

    // =============================================================================================
    // CONCEPT: CONSTRUCTOR OVERLOADING
    // =============================================================================================
    // You can have multiple constructors as long as they take different parameters.
    // This allows you to create objects in different ways.
    // RULE 1: Constructor Name == Class Name.
    // RULE 2: No return type.

    // OPTION A: Default Constructor (No arguments)
    // Runs when you type: Character myChar;
    Character()
    {
        name = "Unknown NPC";
        health = 100;
        id = "NPC_DEFAULT";

        // STATIC LOGIC: Increment population when a character is born
        population++;

        cout << "[Character Constructor] Default Entity created." << endl;
    }

    // OPTION B: Parameterized Constructor (With arguments)
    // Runs when you type: Character myChar("Name", 100);
    Character(string name, int health)
    {
        // -----------------------------------------------------------------------------------------
        // CONCEPT: THE 'this' POINTER
        // -----------------------------------------------------------------------------------------
        // 'this' is a pointer that refers to the CURRENT object.
        // We use it here to distinguish between the 'name' variable of the class
        // and the 'name' parameter passed into the function.

        this->name = name; // "Put the parameter 'name' into THIS object's 'name'"
        this->health = health;

        // Or you can just use different names for parameters and members to avoid confusion:
        // Character(string n, int h) { name = n; health = h; }

        // Internal logic hidden from user
        id = "NPC_CUSTOM";

        // STATIC LOGIC: Increment population when a character is born
        population++;

        cout << "[Character Constructor] Custom Entity '" << this->name
             << "' created with HP: " << this->health << endl;
    }

    // =============================================================================================
    // CONCEPT: THE DESTRUCTOR
    // =============================================================================================
    // RULE 1: Name is ~ClassName.
    // RULE 2: Runs automatically when object dies (Stack scope ends or delete called).
    // 'virtual' ensures the Child class destructor runs if we delete a Parent pointer.
    // If there are no derived classes, 'virtual' is optional.
    virtual ~Character()
    {
        population--;
        cout << "[Character Destructor] " << name << " has been removed." << endl;
    }
    // When a child is destroyed, first the Child destructor runs, then the Parent destructor runs. It doesn't need "virtual" to do this.
    // But if we delete a Child object via a Parent pointer (child object saved in the Heap), "virtual" ensures the Child destructor runs first.

    // =============================================================================================
    // CONCEPT: GETTERS & SETTERS (Safe Access)
    // =============================================================================================
    // Instead of making variables public, we provide functions to read/write them.

    // GETTER: Read-Only access
    string getName()
    {
        return name;
    }

    // SETTER: Write access with VALIDATION
    void setHealth(int h)
    {
        if (h < 0)
        {
            cout << ">>> ERROR: Cannot set negative health! Setting to 0." << endl;
            health = 0;
        }
        else
        {
            health = h; // Valid update
        }
    }

    // A standard public method
    void greet()
    {
        cout << "Hello, I am " << name << "!" << endl;
    }

    // VIRTUAL FUNCTION (Optional but recommended for Polymorphism)
    // Added 'virtual' here so the Wizard can override it properly.
    // If a child class has its own version of this function, use that one instead.
    // This also is for working with Parent pointers to Child objects. Otherwise virtual will not be needed. If we correctly call child methods through child objects, virtual is not needed.
    virtual void info()
    {
        cout << "Name: " << name << " | Health: " << health << " | ID: [HIDDEN]" << endl;
    }

    // =============================================================================================
    // CONCEPT: STATIC MEMBER FUNCTIONS
    // =============================================================================================
    // A static function can be called WITHOUT creating an object.
    // Usage: Character::getPopulation();
    // It can ONLY access static variables (like 'population').
    static int getPopulation()
    {
        return population;
    }
};

// =================================================================================================
// STATIC MEMBER INITIALIZATION
// =================================================================================================
// Static variables must be initialized OUTSIDE the class.
// This tells the compiler to reserve memory for it.
int Character::population = 0;

// =================================================================================================
// 3. INHERITANCE (Derived Class)
// =================================================================================================
// We create a 'Wizard' class that is based on 'Character'.
// Syntax: class Child : access_specifier Parent
// 'public Character' means we keep Parent's public/protected permissions intact.

class Wizard : public Character
{
private:
    int mana; // Wizards have mana, normal Characters don't.

public:
    // --- CHILD CONSTRUCTOR ---
    // We must call the Parent's constructor first to set up the base parts.
    // Syntax: Child(...) : Parent(...) { }
    Wizard(string n, int h, int m) : Character(n, h)
    {
        mana = m;
        cout << "[Wizard Constructor] Mana pool initialized to " << mana << endl;
    }

    // --- CHILD DESTRUCTOR ---
    ~Wizard()
    {
        cout << "[Wizard Destructor] " << name << "'s magic fades away..." << endl;
    }

    // New Behavior specific to Wizard
    void castSpell()
    {
        // We can use 'this->' to be explicit, but it's optional here.
        if (mana > 10)
        {
            mana -= 10;
            cout << name << " casts Fireball! (Mana left: " << mana << ")" << endl;
        }
        else
        {
            cout << name << " is out of mana!" << endl;
        }
    }

    // ACCESSING PROTECTED DATA
    void healSelf()
    {
        // We can access 'health' because it is PROTECTED in the Parent.
        // If 'health' was PRIVATE, this line would be an error.
        health += 20;
        cout << name << " healed self. HP is now " << health << endl;
    }

    // 'Override' the parent's info.
    void info() override
    {
        cout << "Name: " << name << " | Health: " << health << " | MANA: " << mana << endl;
    }
};

// =================================================================================================
// 4. EXECUTION (Main Function)
// =================================================================================================

int main()
{
    // ---------------------------------------------------------
    // SCENARIO 1: STRUCTS (Stack)
    // ---------------------------------------------------------
    cout << "=== 1. STRUCT EXAMPLE ===" << endl;
    Coordinate pos;
    pos.x = 10; // Public by default
    pos.y = 50;
    cout << "Coordinate: " << pos.x << ", " << pos.y << endl
         << endl;

    // ---------------------------------------------------------
    // SCENARIO 2: CLASSES & OVERLOADING (Stack)
    // ---------------------------------------------------------
    cout << "=== 2. CLASS BASIC & OVERLOADING ===" << endl;

    // Uses Default Constructor (Option A)
    Character npc1;

    // Uses Parameterized Constructor (Option B)
    Character npc2("Guard", 100);

    cout << endl; // Just spacing

    // ---------------------------------------------------------
    // SCENARIO 3: ENCAPSULATION (Getters & Setters)
    // ---------------------------------------------------------
    cout << "=== 3. GETTERS & SETTERS ===" << endl;

    // npc2.health = -50; // ERROR! Protected member.

    cout << "Attempting to set negative health..." << endl;
    npc2.setHealth(-50); // The Setter catches the error!

    cout << "Reading name via Getter: " << npc2.getName() << endl
         << endl;

    // ---------------------------------------------------------
    // SCENARIO 4: INHERITANCE (Stack Scope)
    // ---------------------------------------------------------
    cout << "=== 4. INHERITANCE ON STACK ===" << endl;
    {
        // 1. Character Constructor runs
        // 2. Wizard Constructor runs
        Wizard merlin("Merlin", 100, 50);

        merlin.info();      // Parent method
        merlin.castSpell(); // Child method
        merlin.healSelf();  // Method using Protected data

    } // <--- MERLIN DIES HERE AUTOMATICALLY (Stack Cleanup)
      // 1. Wizard Destructor runs
      // 2. Character Destructor runs
    cout << "--- Merlin has left the stack ---" << endl
         << endl;

    // ---------------------------------------------------------
    // SCENARIO 5: HEAP MEMORY (Dynamic Allocation)
    // ---------------------------------------------------------
    cout << "=== 5. CLASS ON HEAP (Dynamic Memory) ===" << endl;

    // Creating a Wizard on the Heap using 'new'.
    // 'gandalf' is a POINTER (*) to the object.
    Wizard *gandalf = new Wizard("Gandalf", 200, 100);

    // KEY SYNTAX: Arrow Operator (->)
    // Because 'gandalf' is a pointer, we use -> to access methods.
    // gandalf.info(); // ERROR: Dot operator is for Stack objects.
    gandalf->info();
    gandalf->castSpell();

    // MEMORY MANAGEMENT
    // Heap objects do not die automatically. We must kill them manually.
    cout << "Deleting Gandalf manually..." << endl;
    delete gandalf;    // <--- Destructor runs here
    gandalf = nullptr; // Safety: Avoid dangling pointer

    cout << endl
         << "--------------------------------------------------------" << endl;

    // =============================================================================================
    // SCENARIO 6: POLYMORPHISM (PARENT POINTERS)
    // =============================================================================================
    // Polymorphism in OOP (Object-Oriented Programming) means "many forms,"
    // allowing objects of different classes to respond to the same method call in their own unique ways, using a single interface.
    // Parent pointers are a one way to achieve polymorphism.
    // You can also do this without parent pointers and virtual methods, just by having the same method names in child and parent classes.

    // QUESTION: Why define a Parent Pointer to a Child object?
    // ANSWER: To group DIFFERENT types of objects into ONE list (Array/Vector).

    cout << "=== 6. POLYMORPHISM (The Power of Parent Pointers) ===" << endl;

    // 1. Create an array of 'Character' pointers.
    // This array can hold Characters, Wizards, or ANY future class that inherits from Character.
    Character *party[3];

    // 2. Fill the array with mixed types (Polymorphism)
    party[0] = new Character("Villager", 50); // Regular Character
    party[1] = new Wizard("Harry", 120, 200); // Wizard (Child)
    party[2] = new Character("Merchant", 80); // Regular Character

    cout << endl
         << ">>> Iterating through the Mixed Party:" << endl;

    // 3. Loop through the array
    // Because of 'virtual void info()', the program is smart enough to call
    // the Wizard's version of info() for Harry, and the normal version for others.
    for (int i = 0; i < 3; i++)
    {
        // We are calling info() on a "Character Pointer",
        // but it behaves differently depending on what it's pointing to.
        party[i]->info();
    }

    // 4. Cleanup
    // Because we used 'virtual ~Character()', deleting these pointers
    // will correctly run the Wizard destructor for Harry!
    cout << endl
         << ">>> Deleting Party:" << endl;
    for (int i = 0; i < 3; i++)
    {
        delete party[i]; // Safe because destructor is virtual
    }

    cout << endl;
    cout << "=== PROGRAM END ===" << endl;
    cout << "Final Population: " << Character::getPopulation() << endl;
    return 0;
}