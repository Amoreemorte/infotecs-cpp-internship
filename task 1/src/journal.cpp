#include <iostream>
#include <vector>
#include "../include/message.hpp"

class Journal {
    private: 
    std::vector<Message> messages;
    std::string journal_name; 
    ImportanceLevel default_message_level;

    public:
    Journal(
        const std::string& journal_name,
        ImportanceLevel default_message_level
    ){
        this->journal_name = journal_name;
        this->default_message_level = ImportanceLevel::Medium;
    };

    void setDefaultMessageLevel(const ImportanceLevel& new_importance_level){
        this->default_message_level = new_importance_level;
    }

    void setName(const std::string& new_journal_name){
        this->journal_name = new_journal_name;
    }

    void addMessage (const Message& new_message){
        if(static_cast<int>(this->default_message_level) <= static_cast<int>(new_message.getLevel())){
            this->messages.push_back(new_message);
        }
    }

    void addMesage (
        const std::string& text,
        const ImportanceLevel& level,
        const std::string& time
    ) {
        if(static_cast<int>(this->default_message_level) <= static_cast<int>(level)){
            Message new_message = Message(text, level, time);
            this->messages.push_back(new_message);
        }
    }
};