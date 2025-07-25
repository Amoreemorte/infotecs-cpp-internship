#pragma once

#include <iostream>

enum class ImportanceLevel {
    Low, 
    Medium, 
    High
};

class Message {
    private: 
    std::string text;
    ImportanceLevel level;
    std::string time;

    public:
    Message(
        const std::string& text, 
        const ImportanceLevel& level,
        const std::string& time
    );

    std::string     getText() const;
    ImportanceLevel getLevel() const;
    std::string     getTime() const;

};