# Name
Journal App LIbrary

# Definition 

Lib to create an app from Journal lib from task 1:

* Listens for messages from standard input until END_OF_LINE_CHARACTER is encountered
* Optionally accepts message importance level as the last character before END_OF_LINE_CHARACTER
* Writes messages to journal in a separate thread without interrupting main input loop
* Uses default importance level when not specified

# Usage

App is so simple to start

```C++
int main(){
    auto new_journal_app = JournalApp::create("test", ImportanceLevel::Medium);

    if (new_journal_app.error == JournalError::Ok){
        (*new_journal_app.journal_app).start();
    };
}
```
The source code of starting is located in ./test/test_main.cpp

# Installation 
```C++
//in your file
#include "journal_app.hpp"
```
Files:
    ../../task 1/src/message.cpp 
    ../../task 1/src/journal.cpp 
    ../src/journal_app.cpp 
in your build command/makefile.

# Dependencies

C++17 or newer