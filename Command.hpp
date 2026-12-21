#ifndef command_hpp
#define command_hpp

#include <iostream>
#include <vector>
#include <string>
#include "FileSystem.hpp"

class Command {
public:
    virtual bool execute(
        const std::vector<std::string>& args,
        FileSystem& fs,
        std::istream& input,
        std::ostream& output,
        std::ostream& error
    ) = 0;
    virtual ~Command() {}
};
#endif
