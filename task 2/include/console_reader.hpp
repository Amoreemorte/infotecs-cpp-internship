#pragma once

#include <iostream>
#include <string>

class ConsoleReader{
    public:
    std::string Read(std::istream& in = std::cin) const{
        std::string readed; 
        getline(in, readed);
        return readed;
    }

    ConsoleReader() = default;
    ConsoleReader& operator=(const ConsoleReader& other) = delete;
};