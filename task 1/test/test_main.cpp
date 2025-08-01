#include "../include/journal.hpp"

int main(){
    //Create a Journal result structure with unique_ptr on journal and JournalError::Ok
    //If error is catched return nullptr and JournalError 
    auto journal = Journal::createJournal("test", ImportanceLevel::Medium);
    if (journal.error == JournalError::Ok){
        //to change default message level
        (*journal.journal).setDefaultMessageLevel(ImportanceLevel::High);
        //to add a message in a jornal
        (*journal.journal).addMesage("test", ImportanceLevel::High);
    }
}