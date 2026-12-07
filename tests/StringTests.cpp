
#include "../include/String.h"
// g++ -std=c++17 -Wall -Wextra -Wpedantic tests/StringTests.cpp src/String.cpp -o StringTests.exe

#include <iostream>
#include <cassert>
#include <cstring>
#include <utility>
#include <stdexcept>
#include <sstream>
#include <limits>

// Test 1 - Default Constructor
void testDefaultConstructor()
{
    String a;

    assert(a.length() == 0);
    assert(a.empty());
    assert(a.c_str() != nullptr);
    assert(a.c_str()[0] == '\0');
}

// Test 2 - Parameterized Constructor
void testParameterizedConstructor()
{
    String a("Hello");

    assert(a.length() == 5);
    assert(!a.empty());
    assert(a.c_str() != nullptr);
    assert(std::strcmp(a.c_str(), "Hello") == 0);
    assert(a.c_str()[5] == '\0');
}

// Test 3 - Length
void testLength()
{
    String a("Hello");
    String b("Developer");
    String c("");

    assert(a.length() == 5);
    assert(b.length() == 9);
    assert(c.length() == 0);

    a.append(b);

    assert(a.length() == 14);

    a.clear();

    assert(a.length() == 0);
}

// Test 4 - Empty
void testEmpty()
{
    String a;
    String b("Hello");
    String c("");

    assert(a.empty());
    assert(!b.empty());
    assert(c.empty());

    b.clear();

    assert(b.empty());
}

// Test 5 - CStr
void testCStr()
{
    String a("Developer");

    const char *p = a.c_str();

    assert(p != nullptr);
    assert(std::strcmp(p, "Developer") == 0);

    assert(p[0] == 'D');
    assert(p[8] == 'r');
    assert(p[9] == '\0');

    assert(p == a.c_str());
}

// Test 6 - Clear
void testClear()
{
    String a("Hello");

    a.clear();

    assert(a.length() == 0);
    assert(a.empty());
    assert(a.c_str() != nullptr);
    assert(a.c_str()[0] == '\0');

    // Clear an already empty object
    a.clear();

    assert(a.empty());

    // Reuse the object
    a.append(String("World"));

    assert(a.length() == 5);
    assert(std::strcmp(a.c_str(), "World") == 0);
}

// Test 7 - Copy Constructor
void testCopyConstructor()
{
    String a("Hello");

    String b = a;

    assert(a.length() == b.length());
    assert(std::strcmp(a.c_str(), b.c_str()) == 0);

    // Verify deep copy
    assert(a.c_str() != b.c_str());

    b[0] = 'Y';

    assert(std::strcmp(a.c_str(), "Hello") == 0);
    assert(std::strcmp(b.c_str(), "Yello") == 0);
}

// Test 8 - Copy Assignment Operator
void testCopyAssignment()
{
    String a("Hello");
    String b("World");

    String &ref = (b = a);

    assert(b.length() == 5);
    assert(std::strcmp(b.c_str(), "Hello") == 0);

    // Verify deep copy
    assert(a.c_str() != b.c_str());

    // Verify return by reference
    assert(&ref == &b);

    b[0] = 'Y';

    assert(std::strcmp(a.c_str(), "Hello") == 0);
    assert(std::strcmp(b.c_str(), "Yello") == 0);

    // Test chaining
    String c("C++");

    c = b = a;

    assert(std::strcmp(c.c_str(), "Hello") == 0);
    assert(std::strcmp(b.c_str(), "Hello") == 0);

    assert(c.c_str() != b.c_str());
    assert(c.c_str() != a.c_str());
}

// Test 9 - Move Constructor
void testMoveConstructor()
{
    String a("Hello");

    const char *oldAddress = a.c_str();

    String b = std::move(a);

    // Verify ownership transfer
    assert(b.c_str() == oldAddress);

    assert(b.length() == 5);
    assert(std::strcmp(b.c_str(), "Hello") == 0);

    // Verify moved-from object
    assert(a.length() == 0);
    assert(a.empty());
    assert(a.c_str() != nullptr);
    assert(a.c_str()[0] == '\0');
}

// Test 10 - Move Assignment Operator
void testMoveAssignment()
{
    String a("Hello");
    String b("World");

    const char *oldAddress = a.c_str();

    String &ref = (b = std::move(a));

    assert(b.c_str() == oldAddress);

    assert(b.length() == 5);
    assert(std::strcmp(b.c_str(), "Hello") == 0);

    assert(a.empty());
    assert(a.length() == 0);
    assert(a.c_str() != nullptr);
    assert(a.c_str()[0] == '\0');

    // Verify return by reference
    assert(&ref == &b);
}

// Test 11 - Self Assignment
void testSelfAssignment()
{
    String a("Developer");

    const char *oldAddress = a.c_str();

    a = a;

    assert(a.length() == 9);
    assert(std::strcmp(a.c_str(), "Developer") == 0);

    assert(a.c_str() == oldAddress);
}

// Test 12 - Self Move Assignment
void testSelfMoveAssignment()
{
    String a("Hello");

    const char *oldAddress = a.c_str();

    a = std::move(a);

    assert(a.length() == 5);
    assert(std::strcmp(a.c_str(), "Hello") == 0);

    assert(a.c_str() == oldAddress);
}

// Test 13 - Subscript Operator
void testSubscript()
{
    String a("Hello");

    assert(a[0] == 'H');
    assert(a[4] == 'o');

    a[0] = 'Y';

    assert(a[0] == 'Y');
    assert(std::strcmp(a.c_str(), "Yello") == 0);

    char &ref = a[1];

    ref = 'A';

    assert(a[1] == 'A');
    assert(std::strcmp(a.c_str(), "YAllo") == 0);

    const String b("World");

    assert(b[0] == 'W');
    assert(b[4] == 'd');
}

void testComparison()
{
    String a("Hello");
    String b("Hello");
    String c("World");
    String d("Hell");
    String e;
    String f("");

    // Same content
    assert(a == b);
    assert(!(a != b));

    // Different content
    assert(a != c);
    assert(!(a == c));

    // Different lengths
    assert(a != d);

    // Empty strings
    assert(e == f);

    // Compare object with itself
    assert(a == a);
}

// Test 15 - Stream Insertion Operator
void testStreamInsertion()
{
    String a("Hello");
    String b("World");

    std::ostringstream oss;

    std::ostream &ref = (oss << a << " " << b);

    assert(oss.str() == "Hello World");

    // Verify return by reference
    assert(&ref == static_cast<std::ostream *>(&oss));
}

// Test 16 - Append
void testAppend()
{
    String a("Hello");
    String b("World");

    String &ref = a.append(b);

    assert(a.length() == 10);
    assert(std::strcmp(a.c_str(), "HelloWorld") == 0);

    // Verify source remains unchanged
    assert(std::strcmp(b.c_str(), "World") == 0);

    // Verify return by reference
    assert(&ref == &a);

    // Append to an empty string
    String c;

    c.append(b);

    assert(c.length() == 5);
    assert(std::strcmp(c.c_str(), "World") == 0);

    // Append an empty string
    a.append(String(""));

    assert(a.length() == 10);
    assert(std::strcmp(a.c_str(), "HelloWorld") == 0);

    // Append two empty strings
    String d;

    d.append(String(""));

    assert(d.empty());
}

// Test 17 - Addition Operator
void testAddition()
{
    String a("Hello");
    String b("World");

    String c = a + b;

    assert(c.length() == 10);
    assert(std::strcmp(c.c_str(), "HelloWorld") == 0);

    // Verify original objects remain unchanged
    assert(std::strcmp(a.c_str(), "Hello") == 0);
    assert(std::strcmp(b.c_str(), "World") == 0);

    // Verify independent memory
    assert(c.c_str() != a.c_str());
    assert(c.c_str() != b.c_str());

    // Test chaining
    String d = a + b + String("C++");

    assert(d.length() == 13);
    assert(std::strcmp(d.c_str(), "HelloWorldC++") == 0);
}

// Test 18 - Addition Assignment Operator
void testAdditionAssignment()
{
    String a("Hello");
    String b("World");

    String &ref = (a += b);

    assert(a.length() == 10);
    assert(std::strcmp(a.c_str(), "HelloWorld") == 0);

    // Verify source remains unchanged
    assert(std::strcmp(b.c_str(), "World") == 0);

    // Verify return by reference
    assert(&ref == &a);

    ref[0] = 'Y';

    assert(std::strcmp(a.c_str(), "YelloWorld") == 0);

    // Test chaining
    (a += String("C++")) += String("!");

    assert(std::strcmp(a.c_str(), "YelloWorldC++!") == 0);
}

// Test 19 - Substring
void testSubstring()
{
    String a("Programming");

    String b = a.substring(3, 4);

    assert(b.length() == 4);
    assert(std::strcmp(b.c_str(), "gram") == 0);

    // Verify original remains unchanged
    assert(std::strcmp(a.c_str(), "Programming") == 0);

    // Verify independent memory
    assert(a.c_str() != b.c_str());

    b[0] = 'G';

    assert(std::strcmp(b.c_str(), "Gram") == 0);
    assert(std::strcmp(a.c_str(), "Programming") == 0);

    // Verify independent lifetime
    a.clear();

    assert(std::strcmp(b.c_str(), "Gram") == 0);
}

// ==================================================
// TASK 07.4 - EDGE CASES & EXCEPTIONS
// ==================================================

// Test 20 - Out Of Range
void testOutOfRange()
{
    String a("Hello");

    bool exceptionThrown = false;

    try
    {
        a[5];
    }
    catch (const std::out_of_range &)
    {
        exceptionThrown = true;
    }

    assert(exceptionThrown);

    // Test const overload
    const String b("World");

    exceptionThrown = false;

    try
    {
        b[100];
    }
    catch (const std::out_of_range &)
    {
        exceptionThrown = true;
    }

    assert(exceptionThrown);

    // Test empty string
    String c;

    exceptionThrown = false;

    try
    {
        c[0];
    }
    catch (const std::out_of_range &)
    {
        exceptionThrown = true;
    }

    assert(exceptionThrown);
}

// Test 21 - Self Append
void testSelfAppend()
{
    String a("Hello");

    a.append(a);

    assert(a.length() == 10);
    assert(std::strcmp(a.c_str(), "HelloHello") == 0);

    a += a;

    assert(a.length() == 20);

    assert(std::strcmp(
               a.c_str(),
               "HelloHelloHelloHello") == 0);

    // Self append an empty string
    String b;

    b.append(b);

    assert(b.empty());
}

// Test 22 - Substring Edge Cases
void testSubstringEdgeCases()
{
    String a("Hello");

    // Count equals zero
    String b = a.substring(0, 0);

    assert(b.empty());

    // Start equals length
    String c = a.substring(5, 10);

    assert(c.empty());

    // Count exceeds remaining characters
    String d = a.substring(2, 100);

    assert(d.length() == 3);
    assert(std::strcmp(d.c_str(), "llo") == 0);

    // Full substring
    String e = a.substring(0, 5);

    assert(std::strcmp(e.c_str(), "Hello") == 0);

    // Last character
    String f = a.substring(4, 1);

    assert(std::strcmp(f.c_str(), "o") == 0);

    // Maximum count
    String g = a.substring(
        2,
        std::numeric_limits<std::size_t>::max());

    assert(std::strcmp(g.c_str(), "llo") == 0);

    // Empty string
    String empty;

    assert(empty.substring(0, 5).empty());

    // Invalid starting position
    bool exceptionThrown = false;

    try
    {
        a.substring(6, 2);
    }
    catch (const std::out_of_range &)
    {
        exceptionThrown = true;
    }

    assert(exceptionThrown);
}

// Test 23 - Moved-from Object
void testMovedFromObject()
{
    String a("Hello");

    String b = std::move(a);

    assert(a.empty());
    assert(a.length() == 0);
    assert(a.c_str() != nullptr);
    assert(a.c_str()[0] == '\0');

    // Copy a moved-from object
    String c = a;

    assert(c.empty());

    // Copy assignment from moved-from object
    String d("World");

    d = a;

    assert(d.empty());

    // Substring of moved-from object
    String e = a.substring(0, 5);

    assert(e.empty());

    // Reuse moved-from object
    a.append(String("Developer"));

    assert(a.length() == 9);
    assert(std::strcmp(a.c_str(), "Developer") == 0);

    // Verify original ownership transfer
    assert(std::strcmp(b.c_str(), "Hello") == 0);

    a.clear();

    assert(a.empty());
}

// Test 24 - Object Lifetime
void testObjectLifetime()
{
    String result;

    {
        String a("Developer");

        result = a.substring(0, 3);

        assert(std::strcmp(result.c_str(), "Dev") == 0);
    }

    // Object a has been destroyed
    assert(std::strcmp(result.c_str(), "Dev") == 0);

    // Test copy assignment lifetime
    String copy;

    {
        String source("Hello");

        copy = source;
    }

    // Object source has been destroyed
    assert(std::strcmp(copy.c_str(), "Hello") == 0);

    // Test move assignment lifetime
    String moved;

    {
        String source("World");

        moved = std::move(source);
    }

    // Object source has been destroyed
    assert(std::strcmp(moved.c_str(), "World") == 0);
}

void runTest(const char *name, void (*test)())
{
    std::cout << "[RUN]  " << name << std::endl;

    test();

    std::cout << "[PASS] " << name << std::endl;
}

int main()
{
#ifdef NDEBUG
    std::cerr << "Error: Assertions are disabled!\n";
    return 1;
#endif

    std::cout << "\n";
    std::cout << "========================================\n";
    std::cout << "       CUSTOM STRING CLASS TESTS        \n";
    std::cout << "========================================\n";

    std::cout << "\n=== BASIC UNIT TESTING ===\n\n";

    runTest("Default Constructor", testDefaultConstructor);
    runTest("Parameterized Constructor", testParameterizedConstructor);
    runTest("Length", testLength);
    runTest("Empty", testEmpty);
    runTest("CStr", testCStr);
    runTest("Clear", testClear);

    std::cout << "\n=== RULE OF FIVE TESTING ===\n\n";

    runTest("Copy Constructor", testCopyConstructor);
    runTest("Copy Assignment", testCopyAssignment);
    runTest("Move Constructor", testMoveConstructor);
    runTest("Move Assignment", testMoveAssignment);
    runTest("Self Assignment", testSelfAssignment);
    runTest("Self Move Assignment", testSelfMoveAssignment);

    std::cout << "\n=== OPERATORS & STRING METHODS ===\n\n";

    runTest("Subscript Operator", testSubscript);
    runTest("Comparison Operators", testComparison);
    runTest("Stream Insertion", testStreamInsertion);
    runTest("Append", testAppend);
    runTest("Addition Operator", testAddition);
    runTest("Addition Assignment", testAdditionAssignment);
    runTest("Substring", testSubstring);

    std::cout << "\n=== EDGE CASES & EXCEPTIONS ===\n\n";

    runTest("Out Of Range", testOutOfRange);
    runTest("Self Append", testSelfAppend);
    runTest("Substring Edge Cases", testSubstringEdgeCases);
    runTest("Moved-from Object", testMovedFromObject);
    runTest("Object Lifetime", testObjectLifetime);

    std::cout << "\n";
    std::cout << "========================================\n";
    std::cout << "          All 24 tests passed!          \n";
    std::cout << "========================================\n";

    return 0;
}
