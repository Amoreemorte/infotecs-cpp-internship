#pragma once

#include <iostream>
#include <vector>
#include "./message.hpp"

class Journal {
    private: 
    std::vector<Message> messages;
    std::string journal_name; 
    ImportanceLevel default_message_level;

    public:
    Journal(
        std::string journal_name
    );

    void setDefaultMessageLevel(const ImportanceLevel& new_importance_level);
    void setName(const std::string& new_journal_name);

    void addMessage (const Message& new_message);
    void addMesage (
        const std::string& text,
        const ImportanceLevel& level,
        const std::string& time
    );
};