#include "../../task 1/libs/testing/include/test.hpp"
#include "../include/journal_app.hpp"

int main(){
    auto journal_tests = TestGroup("JournalApp tests", {
            Test("Right name", JournalApp::create(
                "test", 
                ImportanceLevel::Medium).error == JournalError::Ok
            )
            ,
            Test("Catch wrong journal name. Empty name", JournalApp::create(
                "", 
                ImportanceLevel::Medium).error == JournalError::EmptyName
            ), 
            Test("Catch wrong journal name. Exceeding length", JournalApp::create(
                std::string(MAX__JOURNAL_NAME_LENGTH + 1, '*'), //allocate string with size MAX__JOURNAL_NAME_LENGTH + 1
                ImportanceLevel::Medium).error == JournalError::Exceedinglength
            ),
            Test("Catch wrong journal name. Forbidden symbols", JournalApp::create(
                FORBIDDEN_NAMING_SYMBOLS, 
                ImportanceLevel::Medium).error == JournalError::ForbiddenSymbols
            ),
            Test("Catch file opening error",JournalApp::create(
                "|<>", 
                ImportanceLevel::Medium).error == JournalError::FileError
            )
        }
    ); 
    runTestGroups({journal_tests});
    return 0;
}