#include "ExitCommand.hpp"

bool ExitCommand::execute(
    const std::vector<std::string>& args,
    FileSystem& fs,
    std::istream& input,
    std::ostream& output,
    std::ostream& error
) {
    if (args.size() > 0) {
        error << "exit: too many arguments" << '\n';
        return true;
    }
    return false;
}
