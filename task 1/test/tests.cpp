#include <iostream>
#include <string>
#include <vector>

#include "../libs/testing/include/test.hpp"
#include "../include/journal.hpp"
#include "../include/message.hpp"
#include "../include/constants.hpp"

int main(){
    auto journal_tests = TestGroup("Journal tests", {
            Test("Right name", Journal::createJournal(
                "test", 
                ImportanceLevel::Medium).error == JournalError::Ok
            )
            ,
            Test("Catch wrong journal name. Empty name", Journal::createJournal(
                "", 
                ImportanceLevel::Medium).error == JournalError::EmptyName
            ), 
            Test("Catch wrong journal name. Exceeding length", Journal::createJournal(
                std::string(MAX__JOURNAL_NAME_LENGTH + 1, '*'), //allocate string with size MAX__JOURNAL_NAME_LENGTH + 1
                ImportanceLevel::Medium).error == JournalError::Exceedinglength
            ),
            Test("Catch wrong journal name. Forbidden symbols", Journal::createJournal(
                FORBIDDEN_NAMING_SYMBOLS, 
                ImportanceLevel::Medium).error == JournalError::ForbiddenSymbols
            ),
            Test("Catch file opening error", Journal::createJournal(
                "|<>", 
                ImportanceLevel::Medium).error == JournalError::FileError
            ),
            Test("Catch adding message error. Any", (*Journal::createJournal(
                "test", 
                ImportanceLevel::Medium).journal).addMesage("", ImportanceLevel::Medium) != MessageError::Ok
            )
        }
    );
    auto message_tests = TestGroup("Message tests", {
            Test("Right message text", Message::createMessage(
                "test", 
                ImportanceLevel::Medium).error == MessageError::Ok
            ),
            Test("Catch wrong text. Empty text",  Message::createMessage(
                "", 
                ImportanceLevel::Medium).error == MessageError::EmptyText
            ), 
            Test("Catch wrong text. Exceeding length", Message::createMessage(
                std::string(MAX__MESSAGE_TEXT_LENGTH + 1, '*'), //allocate string with size MAX__JOURNAL_NAME_LENGTH + 1
                ImportanceLevel::Medium).error == MessageError::Exceedinglength
            ),
            Test("Catch wrong text. Forbidden symbols", Message::createMessage(
                FORBIDDEN_NAMING_SYMBOLS, 
                ImportanceLevel::Medium).error == MessageError::ForbiddenSymbols
            )
        }
    );

    runTestGroups({journal_tests, message_tests});
    return 0;
}