#include <iostream>
#include <vector>
#include <chrono>
#include <optional>

#include "../include/constants.hpp"
#include "../include/message.hpp"

enum class JournalError{
    Ok, 
    EmptyName, 
    ForbiddenSymbols,
    Exceedinglength
}; 


class Journal {
    private: 
    std::vector<Message> messages;
    std::string journal_name; 
    ImportanceLevel default_message_level;
    Journal(
        const std::string& journal_name,
        const ImportanceLevel default_message_level
    ){
        this->journal_name = journal_name;
        this->default_message_level = ImportanceLevel::Medium;
    };

    public:
    static JournalResult createJournal(
        const std::string& journal_name,
        const ImportanceLevel default_message_level
    ) {
        JournalError check_name_result = validateName(journal_name);
        if (check_name_result != JournalError::Ok){
            return {
                check_name_result,
                std::nullopt
            };
        }

        return {
            JournalError::Ok,
            Journal(journal_name, default_message_level)
        };
    }
    void setDefaultMessageLevel(const ImportanceLevel& new_importance_level){
        this->default_message_level = new_importance_level;
    }

    void setName(const std::string& new_journal_name){
        if (this->validateName(new_journal_name) == JournalError::Ok){
            this->journal_name = new_journal_name;
        }
    }

    void addMessage (const Message& new_message){
        if(static_cast<int>(this->default_message_level) <= static_cast<int>(new_message.getLevel())){
            this->messages.push_back(new_message);
        }
    }

    void addMesage (
        const std::string& text,
        const ImportanceLevel& level
    ) {
        if(static_cast<int>(this->default_message_level) <= static_cast<int>(level)){
            MessageResult new_message = Message::createMessage(text, level);
            if (new_message.error == MessageError::Ok){
                this->messages.push_back(new_message.message.value());
            }
        }
    }

    protected:
    static JournalError validateName(const std::string& name){
        //Check name on emptiness
        if (name.empty()){
            return JournalError::EmptyName;
        }
        
        //Check name on forbidden symbols
        for (int i = 0; i < FORBIDDEN_NAMING_SYMBOLS.length(); i++){
            if (name.find(FORBIDDEN_NAMING_SYMBOLS[i])){
                return JournalError::ForbiddenSymbols;
            }
        }

        //Check name on exceeding the max length
        if (name.length() > MAX__JOURNAL_NAME_LENGTH){
            return JournalError::Exceedinglength;
        }

        return JournalError::Ok;
    }
};

class JournalResult{
    public:
    JournalError error;
    std::optional<Journal> journal;
};