#ifndef lscommand_hpp
#define lscommand_hpp

#include "Command.hpp"
class LsCommand : public Command {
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
