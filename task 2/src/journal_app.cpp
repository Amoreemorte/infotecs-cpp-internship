#include <string>
#include <iostream>
#include <memory>
#include <mutex>
#include <thread>

#include "../include/console_reader.hpp"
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

ImportanceLevel JournalApp::numToImportanceLevel(int num) const {
    switch (num){
    case 0:
        return ImportanceLevel::Low;
    case 1:
        return ImportanceLevel::Medium;
    case 2:
        return ImportanceLevel::High;
    default:
        return ImportanceLevel::Low;
    };
}

MessageResult JournalApp::ReadMessage(std::istream &in) {
    std::lock_guard<std::mutex> lock_read(this->read_mutex);
    std::string message;
    while (true){
        auto readed = (*this).ReadFromCosole();

        if (*(readed.end() - 1) == END_OF_LINE_CHARACTER){
            //try to get importance level from character before END_OF_LINE_CHARACTER
            //if not - ignore
            try {
                char char_importance_level = readed[readed.size() - 2];
                if (std::isdigit(char_importance_level)) {
                    int num_importance_level = char_importance_level - '0';  
                    if (num_importance_level <= static_cast<int>(ImportanceLevel::High) 
                        && num_importance_level >= static_cast<int>(ImportanceLevel::Low)){
                        return Message::createMessage(
                            message + readed.substr(0, readed.size() - 2),
                            this->numToImportanceLevel(num_importance_level)
                        );
                    }
                }
            } catch (...){}
            return Message::createMessage(
                message + readed.substr(0, readed.size() - 1), 
                (*(this->journal.journal)).getLevel()
            );
        } else {
            message += readed + " ";
        }
    }
}

std::string JournalApp::ReadFromCosole(std::istream &in) const{
    std::string readed = this->reader.Read(in);
    return readed;
}

MessageError  JournalApp::WriteMessage(const Message& new_message) {
    std::lock_guard<std::mutex> lock(this->mu);
    auto error = (*this->journal.journal).addMessage(new_message);
    return error;
}

void JournalApp::WriteMessageToJournal(const Message& new_message){
    std::thread write_thread([this, &new_message]() {
        this->WriteMessage(new_message);
    });
    write_thread.detach();
}

void JournalApp::start(std::istream& in){
    while (true){
        std::thread start_thred([this, &in](){
            auto message = this->ReadMessage(in);
            if (message.error == MessageError::Ok){
                this->WriteMessageToJournal(*message.message);
            } 
        });

        start_thred.join();
    };
}