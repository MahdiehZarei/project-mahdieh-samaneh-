#include "LsCommand.hpp"

bool LsCommand::execute(
    const std::vector<std::string>& args,
    FileSystem& fs,
    std::istream& input,
    std::ostream& output,
    std::ostream& error
) {
    (void)input;
    if (!args.empty()) {
        error << "ls: too many arguments\n";
        return true;
    }
    fs.ls(output);
    return true;
}
