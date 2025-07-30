#pragma once

#include <iostream>
#include <chrono>
#include <memory>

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

class Message;

struct MessageResult{
    std::unique_ptr<Message> message;
    MessageError error;
};

class Message {
    private: 
    std::string text;
    ImportanceLevel level;
    std::time_t time;

    Message(
            const std::string& text, 
            const ImportanceLevel& level
        );

    public:
    static MessageResult createMessage(
            const std::string& text, 
            const ImportanceLevel& level
        );

    std::string     getText() const;
    ImportanceLevel getLevel() const;
    std::time_t     getTime() const;
    std::string     getStringTime() const;

    protected:
    static MessageError validateText(const std::string& text);
};
