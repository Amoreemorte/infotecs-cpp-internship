#include <string>
#include <iostream>
#include <memory>
#include <mutex>

#include "../../task 1/include/message.hpp"
#include "../../task 1/include/journal.hpp"
#include "../include/console_reader.hpp"
#include "../../task 1/include/constants.hpp"
#include "../include/constants.hpp"
#include "../include/journal_app.hpp"

JournalApp::JournalApp(JournalResult& journal_result) {
    this->journal.error = JournalError::Ok;
    this->journal.journal.swap(journal_result.journal); 
};

JournalAppResult JournalApp::create(std::string journal_name, ImportanceLevel level){
    auto journal_result = Journal::createJournal(journal_name, level);
    if (journal_result.error == JournalError::Ok){
        return {
            journal_result.error, 
            std::unique_ptr<JournalApp>(new JournalApp(journal_result))
        };
    } else {
        return {
            journal_result.error, 
            nullptr
        };
    }
}

MessageResult JournalApp::ReadMessage(std::istream &in = std::cin) const {
    std::mutex mu;
    std::string message;
    while (true){
        mu.lock();
        auto readed = (*this).Read();
        if (*(readed.end() - 1) == END_OF_LINE_CHARACTER){
            mu.unlock();
            return Message::createMessage(
                message + readed.substr(0, readed.size() - 1), 
                (*(this->journal.journal)).getLevel()
            );
        } else {
            if ((message + readed + " ").size() > MAX__MESSAGE_TEXT_LENGTH){
                mu.unlock();
                return {
                    nullptr,
                    MessageError::Exceedinglength
                };
            } else {
                message += readed + " ";
            }
            ;
        }
    }
}

std::string JournalApp::Read(std::istream &in = std::cin) const{
    std::string readed = this->reader.Read(in);
    return readed;
}