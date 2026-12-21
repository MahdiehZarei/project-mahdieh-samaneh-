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
    if (args.empty()) {
        fs.cd(fs.get_home_dir(), error);
        return true;
    }
    if (args.size() > 1) {
        error << "cd: too many arguments\n";
        return true;
    }
    fs.cd(args[0], error);
    return true;
}