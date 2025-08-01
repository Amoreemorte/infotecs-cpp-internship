# Name
Lib for testing

# Definition 

Simple lib for testing your code with using only **STL** methods.
**PASS** - test passed, **FAIL** - test failed. 
Expression - bool type, result of code to test.
Default output stream is ***std::cout***.

# Usage

You can run only one test\many test individually

```C++
Test test1 = Test("test1 ", 2 + 2 == 4);
test1.run();

Test test2 = Test("test2 ", 2 + 2 == 5);
test2.run();
```

You can run test group

```C++
TestGroup test_group_1 = TestGroup("First test group", {
    Test("test1 ", 2 + 2 == 4),
    Test("test2 ", 2 + 2 == 5),
});
test_group_1.runTests();
```

You can run many test groups

```C++
TestGroup test_group_1 = TestGroup("Passed tests", {
    Test("test1 ", 2 + 2 == 4),
    Test("test2 ", 2 + 2 == 6 - 2),
});

TestGroup test_group_2 = TestGroup("Failed tests", {
    Test("test1 ", 2 + 2 == 4),
    Test("test2 ", 2 + 2 == 6 - 2),
});
std::vector<TestGroup> test_groups = {test_group_1, test_group_2};

runTestGroups(test_groups);
```

# Installation 
```C++
//in your file
#include test.hpp
```
test.cpp in your build command/makefile.

# Dependencies

C++17 or newer