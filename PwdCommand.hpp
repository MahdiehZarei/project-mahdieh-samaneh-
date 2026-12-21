#ifndef pwdcommand_hpp
#define pwdcommand_hpp
#include "Command.hpp"

class PwdCommand : public Command {
public:
bool execute(const std::vector<std::string>&arge,
FileSystem& fs,
std::istream& input,
std::ostream& output,
std::ostream& error) override;
};
#endif
