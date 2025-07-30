#pragma once

#include <string>

namespace {
    const std::string   FORBIDDEN_NAMING_SYMBOLS = "/,";
    const short int     MAX__JOURNAL_NAME_LENGTH = 64; 
    const short int     MAX__MESSAGE_TEXT_LENGTH = 256; 
    const std::string   FILETYPE = ".txt";
    const char          FIELD_SEPARATOR = ',';
}