#ifndef bigdashhistory_hpp
#define bigdashhistory_hpp

#include "Command.hpp"
#include <string>
class BigDashHistory : public Command {
private:
    static std::vector<std::string> history;
public:
    static void add_command(const std::string& command);
    bool execute(
        const std::vector<std::string>& args,
        FileSystem& fs,
        std::istream& input,
        std::ostream& output,
        std::ostream& error
    ) override;
};
#endif
