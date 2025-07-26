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
    ) {
        this->text = text;
        this->level = level;
        auto time = std::chrono::system_clock::now();
        std::time_t time_c = std::chrono::system_clock::to_time_t(time);
        this->time = time_c;
    };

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

};