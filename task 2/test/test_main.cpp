#include "../include/journal_app.hpp"

int main(){
    auto new_journal_app = JournalApp::create("test", ImportanceLevel::Medium);

    if (new_journal_app.error == JournalError::Ok){
        (*new_journal_app.journal_app).start();
    };
}