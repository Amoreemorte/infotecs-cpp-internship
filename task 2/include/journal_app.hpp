#pragma once 

#include <memory>
#include <string>
#include <mutex>

#include "../../task 1/include/message.hpp"
#include "../../task 1/include/journal.hpp"
#include "console_reader.hpp"
#include "constants.hpp"
#include "../../task 1/include/constants.hpp"

class JournalApp;

struct JournalAppResult{
    JournalError error;
    std::unique_ptr<JournalApp> journal_app;
};

class JournalApp{
    private:
    JournalResult journal;
    ConsoleReader reader;
    std::mutex mu, read_mutex;

    JournalApp(JournalResult& journal_result);

    public:
    
    static JournalAppResult create(std::string journal_name, ImportanceLevel level);

    void start(std::istream &in = std::cin);
    
    protected:
    MessageResult   ReadMessage(std::istream &in = std::cin);
    std::string     ReadFromCosole(std::istream &in = std::cin) const;

    MessageError    WriteMessage(const Message& new_message);
    void            WriteMessageToJournal(const Message& new_message);
    
    ImportanceLevel numToImportanceLevel(int num) const;
};