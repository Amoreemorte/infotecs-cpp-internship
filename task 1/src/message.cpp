#include <iostream>
#include <chrono>
#include <memory>
#include <cstring>

#include "../include/constants.hpp"
#include "../include/message.hpp"

Message::Message(
        const std::string& text, 
        const ImportanceLevel& level
    ) {
    this->text = text;
    this->level = level;
    auto time = std::chrono::system_clock::now();
    std::time_t time_c = std::chrono::system_clock::to_time_t(time);
    this->time = time_c;
};
MessageResult Message::createMessage(
    const std::string& text, 
    const ImportanceLevel& level
) {
    const MessageError text_validate_result = validateText(text);
    if (text_validate_result != MessageError::Ok){
        return {
            nullptr, 
            text_validate_result  
        };
    }

    return {
        std::unique_ptr<Message>(new Message(text, level)),
        MessageError::Ok
    };
};

std::string     Message::getText() const{
    return this->text;
};
ImportanceLevel Message::getLevel() const{
    return this->level;
};
std::time_t     Message::getTime() const{
    return this->time;
};
std::string     Message::getStringTime() const{
    std::string string_time = std::ctime(&this->time);
    string_time.pop_back(); //to avoid \n in the end
    return string_time;
};

MessageError Message::validateText(const std::string& text){
    //Check text on emptiness
    if (text.empty()){
        return MessageError::EmptyText;
    }
    
    //Check text on forbidden symbols
    for (int i = 0; i < FORBIDDEN_NAMING_SYMBOLS.length(); i++){
        if (text.find(FORBIDDEN_NAMING_SYMBOLS[i]) != std::string::npos){
            return MessageError::ForbiddenSymbols;
        }
    }

    //Check name on exceeding the max length
    if (text.length() > MAX__MESSAGE_TEXT_LENGTH){
        return MessageError::Exceedinglength;
    }

    return MessageError::Ok;
}