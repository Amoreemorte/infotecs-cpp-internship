#include <iostream>
#include <vector>
#include <chrono>
#include <fstream>
#include <memory>

#include "../include/constants.hpp"
#include "../include/message.hpp"
#include "../include/journal.hpp"

Journal::Journal(
    const std::string& journal_name,
    const ImportanceLevel default_message_level
) : journal_file(journal_name + FILETYPE, std::ios::app){
    this->journal_name = journal_name;
    this->default_message_level = ImportanceLevel::Medium;
};

JournalResult Journal::createJournal(
    const std::string& journal_name,
    const ImportanceLevel default_message_level
) {
    JournalError check_name_result = validateName(journal_name);
    if (check_name_result != JournalError::Ok){
        return JournalResult{
            check_name_result,
            nullptr
        };
    }

    std::ofstream journal_file(journal_name + FILETYPE, std::ios::app);
    if (!journal_file.is_open()){
        return JournalResult{
            JournalError::FileError,
            nullptr
        };
    } 
    journal_file.close();
    return JournalResult{
        JournalError::Ok,
        std::unique_ptr<Journal>(new Journal(journal_name, default_message_level))
    };
}

void Journal::setDefaultMessageLevel(const ImportanceLevel& new_importance_level){
    this->default_message_level = new_importance_level;
}

void Journal::setName(const std::string& new_journal_name){
    if (this->validateName(new_journal_name) == JournalError::Ok){
        this->journal_name = new_journal_name;
    }
}

MessageError Journal::addMessage (const Message& new_message){
    if(static_cast<int>(this->default_message_level) <= static_cast<int>(new_message.getLevel())){
        journal_file<<new_message.getText()<<FIELD_SEPARATOR
                    <<static_cast<int>(new_message.getLevel())<<FIELD_SEPARATOR
                    <<new_message.getStringTime()<<FIELD_SEPARATOR<<std::endl;
    }
    return MessageError::Ok;
}

MessageError Journal::addMesage (
    const std::string& text,
    const ImportanceLevel& level
) {
    if(static_cast<int>(this->default_message_level) <= static_cast<int>(level)){
        MessageResult new_message = Message::createMessage(text, level);
        if (new_message.error == MessageError::Ok){
            journal_file<<(*new_message.message).getText()<<FIELD_SEPARATOR
                        <<static_cast<int>((*new_message.message).getLevel())<<FIELD_SEPARATOR
                        <<(*new_message.message).getStringTime()<<FIELD_SEPARATOR<<std::endl;
        } else {
            return new_message.error;
        }
    } 
    return MessageError::Ok;
}

ImportanceLevel Journal::getLevel() const{
    return this->default_message_level;
};

std::string Journal::getJournalName() const{
    return this->journal_name;
};

Journal::~Journal(){
    journal_file.close();
}

Journal::Journal(Journal && moved): journal_file(std::move(journal_file)){}
JournalError Journal::validateName(const std::string& name){
    //Check name on emptiness
    if (name.empty()){
        return JournalError::EmptyName;
    }
    
    //Check name on forbidden symbols
    for (int i = 0; i < FORBIDDEN_NAMING_SYMBOLS.length(); i++){
        if (name.find(FORBIDDEN_NAMING_SYMBOLS[i] ) != std::string::npos){
            return JournalError::ForbiddenSymbols;
        }
    }

    //Check name on exceeding the max length
    if (name.length() > MAX__JOURNAL_NAME_LENGTH){
        return JournalError::Exceedinglength;
    }

    return JournalError::Ok;
}