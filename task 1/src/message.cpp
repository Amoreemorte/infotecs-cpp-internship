#include <iostream>

enum class ImportanceLevel {
    Low = 0, 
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
    ) {
        this->text = text;
        this->level = level;
        this->time = time; 
    };

    std::string     getText() const{
        return text;
    };
    ImportanceLevel getLevel() const{
        return level;
    };
    std::string     getTime() const{
        return time;
    };

};