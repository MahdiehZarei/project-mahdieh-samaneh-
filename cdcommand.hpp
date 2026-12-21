#ifndef cdcommand_hpp
#define cdcommand_hpp

#include "Command.hpp"
class CdCommand : public Command {
public:
    bool execute(
        const std::vector<std::string>& args,
        FileSystem& fs,
        std::istream& input,
        std::ostream& output,
        std::ostream& error
    ) override;
};
#endif
