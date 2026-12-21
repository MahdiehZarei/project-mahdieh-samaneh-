#include "PwdCommand.hpp"

bool PwdCommand::execute(
    const std::vector<std::string>& args,
    FileSystem& fs,
    std::istream& input,
    std::ostream& output,
    std::ostream& error
) {
    (void)input;
    if (!args.empty()) {
        error << "pwd: too many arguments\n";
        return true;
    }
    fs.pwd(output);
    return true;
}
