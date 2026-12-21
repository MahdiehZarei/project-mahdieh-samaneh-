#include "MkdirCommand.hpp"

bool MkdirCommand::execute(
    const std::vector<std::string>& args,
    FileSystem& fs,
    std::istream& input,
    std::ostream& output,
    std::ostream& error
) {
    (void)input;
    if (args.size() != 1) {
        error << "mkdir: expected one directory name\n";
        return true;
    }
    fs.mkdir(args[0], output, error);
    return true;
}
