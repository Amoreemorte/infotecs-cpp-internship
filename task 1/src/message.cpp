#include <iostream>
#include <chrono>
#include <optional>

#include "../include/constants.hpp"

enum class ImportanceLevel {
    Low = 0, 
    Medium, 
    High
};

enum class MessageError{
    Ok, 
    EmptyName, 
    ForbiddenSymbols,
    Exceedinglength
};

class Message {
    private: 
    std::string text;
    ImportanceLevel level;
    std::time_t time;

    Message(
            const std::string& text, 
            const ImportanceLevel& level
        ) {
            this->text = text;
            this->level = level;
            auto time = std::chrono::system_clock::now();
            std::time_t time_c = std::chrono::system_clock::to_time_t(time);
            this->time = time_c;
        };

    public:
    static MessageResult createMessage(
            const std::string& text, 
            const ImportanceLevel& level
        ) {
            const MessageError text_validate_result = validateText(text);
            if (text_validate_result != MessageError::Ok){
                return {
                    std::nullopt, 
                    text_validate_result  
                };
            }

            return {
                Message(text, level),
                MessageError::Ok
            };
        }

    std::string     getText() const{
        return this->text;
    };
    ImportanceLevel getLevel() const{
        return this->level;
    };
    std::time_t     getTime() const{
        return this->time;
    };
    std::string     getStringTime() const{
        return std::ctime(&this->time);
    };

    protected:
    static MessageError validateText(const std::string& text){
        //Check text on emptiness
        if (text.empty()){
            return MessageError::EmptyName;
        }
        
        //Check text on forbidden symbols
        for (int i = 0; i < FORBIDDEN_NAMING_SYMBOLS.length(); i++){
            if (text.find(FORBIDDEN_NAMING_SYMBOLS[i])){
                return MessageError::ForbiddenSymbols;
            }
        }

        //Check name on exceeding the max length
        if (text.length() > MAX__MESSAGE_TEXT_LENGTH){
            return MessageError::Exceedinglength;
        }

        return MessageError::Ok;
    }
};

class MessageResult{
    public:
    std::optional<Message> message;
    MessageError error;
};