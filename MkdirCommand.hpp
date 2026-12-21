#ifndef mkdircommand_hpp
#define mkdircommand_hpp

#include "Command.hpp"
class MkdirCommand : public Command {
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
