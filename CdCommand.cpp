#include "CdCommand.hpp"

bool CdCommand::execute(
    const std::vector<std::string>& args,
    FileSystem& fs,
    std::istream& input,
    std::ostream& output,
    std::ostream& error
) {
    (void)input;
    (void)output;
    if (args.size() != 1) {
        error << "cd: expected one directory path\n";
        return true;
    }
    fs.cd(args[0], error);
    return true;
}
