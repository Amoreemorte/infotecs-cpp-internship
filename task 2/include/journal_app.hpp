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

    JournalApp(JournalResult& journal_result);

    public:
    static JournalAppResult create(std::string journal_name, ImportanceLevel level);

    MessageResult ReadMessage(std::istream &in = std::cin) const;

    protected:
    std::string Read(std::istream &in = std::cin) const;
};