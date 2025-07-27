#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <optional>

#include "./message.hpp"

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
    );

    public:
    static JournalResult createJournal(
        const std::string& journal_name,
        const ImportanceLevel default_message_level
    );

    void setDefaultMessageLevel(const ImportanceLevel& new_importance_level);
    void setName(const std::string& new_journal_name);

    void addMessage (const Message& new_message);
    void addMesage (
        const std::string& text,
        const ImportanceLevel& level
    );

    protected:
    static JournalError validateName(const std::string& name);
};

class JournalResult{
    public:
    JournalError error;
    std::optional<Journal> journal;
};