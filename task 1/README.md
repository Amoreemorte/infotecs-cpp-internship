# Name
Journal LIbrary

# Definition 

Lib to create a journal:

* Initialisation needed in journal name and default message level
* Default message level can be change
* Journal can only be moved not copied 

# Usage

Use this sample to create a journal

```C++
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
```
The source code is located in ./test/test_main.cpp
# Format

Lib checks journal name/message test for:

* Emptiness
* Having forbidden characters
* Exceedinglength

Default journal file is a **".txt"**
Default field separator is a **","**

You can change them in a ./include/constsnts.hpp

# Installation 
```C++
//in your file
#include "journal.hpp"
```
Files:
    ../src/message.cpp 
    ../src/journal.cpp 
in your build command/makefile.

# Dependencies

C++17 or newer