#include <iostream>
#include <string>
#include <vector>
#include <initializer_list>

#include "../include/test.hpp"

Test::Test(const std::string test_name, const bool expression) : 
    test_name(std::move(test_name)), 
    expression(expression) {};

bool Test::run(std::ostream& out) const {
    if (expression){
        out<<"\tPASS: "<<test_name<<std::endl;
        return true;
    } else {
        out<<"\tFAIL: "<<test_name<<std::endl;
        return false;
    }
}

TestGroup::TestGroup(std::string test_group_name, std::vector<Test> tests) : 
    test_group_name(std::move(test_group_name)),
    tests(std::move(tests))
{};

bool TestGroup::runTests(std::ostream& out) const{
    out<<"Test Group: "<<test_group_name<<std::endl;
    int test_success = 0, test_fail = 0;

    for (int i = 0; i < tests.size(); i++){
        if (tests[i].run()){
            test_success ++;
        } else {
            test_fail ++;
        }
    }

    if (test_fail == 0){
        std::cout<<"All "<<test_success<<(test_success > 1? " tests " : " test ") <<"passed"<<std::endl<<std::endl;
        return true; 
    } else if (test_success == 0){
        std::cout<<"All "<<test_success<<(test_fail > 1? " tests " : " test ") <<"failed"<<std::endl<<std::endl;
        return false;
    } else {
        std::cout<<test_success<<(test_success > 1? " tests " : " test ") << "passed, "
                <<test_fail<<(test_fail > 1? " tests " : " test ") << "failed"<<std::endl<<std::endl;
        return false;
    }
}

void runTestGroups(const std::vector<TestGroup> tests, std::ostream& out){
    int test_success = 0, test_fail = 0;

    for (int i = 0; i < tests.size(); i++){
        if (tests[i].runTests()){
            test_success ++;
        } else {
            test_fail ++;
        }
    }

    if (test_fail == 0){
        out<<"All "<<test_success<<(test_success > 1? " tests groups " : " test group ") <<"passed"<<std::endl;
    } else if (test_success == 0){
        out<<"All "<<test_success<<(test_fail > 1? " tests groups " : " test group ") <<"failed"<<std::endl;
    } else {
        out<<test_success<<(test_success > 1? " tests groups " : " test group ") << "passed, "
                <<test_fail<<(test_fail > 1? " tests groups " : " test group ") << "failed"<<std::endl;
    }
}