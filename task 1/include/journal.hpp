#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <optional>
#include <fstream>

#include "./message.hpp"

enum class JournalError{
    Ok, 
    EmptyName, 
    ForbiddenSymbols,
    Exceedinglength,
    FileError
}; 

class Journal;

struct JournalResult{
    JournalError error;
    std::unique_ptr<Journal> journal;
};

class Journal {
    private: 
    std::string journal_name; 
    ImportanceLevel default_message_level;
    std::ofstream journal_file;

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

    MessageError addMessage (const Message& new_message);
    MessageError addMesage (
        const std::string& text,
        const ImportanceLevel& level
    );
    
    ImportanceLevel getLevel() const;
    std::string getJournalName() const;
    
    Journal(Journal && moved);
    ~Journal();
    Journal(const Journal&) = delete;            
    Journal& operator=(const Journal&) = delete;
    protected:
    static JournalError validateName(const std::string& name);
};