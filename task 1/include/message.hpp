#include <iostream>
#include <chrono>

enum class ImportanceLevel {
    Low = 0, 
    Medium, 
    High
};

class Message {
    private: 
    std::string text;
    ImportanceLevel level;
    std::time_t time;

    public:
    Message(
        const std::string& text, 
        const ImportanceLevel& level
    );

    std::string     getText() const;
    ImportanceLevel getLevel() const;
    std::time_t     getTime() const;
    std::string     getStringTime() const;
};