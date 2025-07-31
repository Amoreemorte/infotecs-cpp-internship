#include <iostream>
#include <string>
#include <vector>

class Test{
    private:
    std::string test_name; 
    bool expression;
    public:

    Test(const std::string test_name, const bool expression);

    bool run(std::ostream& out = std::cout) const;
};

class TestGroup{
    private:
    std::string test_group_name;
    std::vector<Test> tests;

    public:

    TestGroup(std::string test_group_name, std::vector<Test> tests);

    bool runTests(std::ostream& out = std::cout) const;
};

void runTestGroups(const std::vector<TestGroup> tests, std::ostream& out = std::cout);