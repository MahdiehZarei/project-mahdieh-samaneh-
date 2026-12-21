#ifndef shell_hpp
#define shell_hpp

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include "Command.hpp"

class Shell {
private:
    FileSystem fs;
    std::map<std::string, Command*> commands;
    bool running;
    std::vector<std::string> parse(const std::string& line);
    void register_commands();
public:
    Shell();
    ~Shell();
    void run(
        std::istream& input,
        std::ostream& output,
        std::ostream& error
    );
};
#endif
