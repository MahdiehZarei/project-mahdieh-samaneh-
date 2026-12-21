#ifndef exitcommand_hpp
#define exitcommand_hpp

#include "Command.hpp"
class ExitCommand : public Command {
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
