#ifndef mvcommand_hpp
#define mvcommand_hpp

#include "Command.hpp"
class MvCommand : public Command {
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
