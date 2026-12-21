#include "FileCommand.hpp"

bool FileCommand::execute(
    const std::vector<std::string>& args,
    FileSystem& fs,
    std::istream& input,
    std::ostream& output,
    std::ostream& error
) {
    (void)input;
    (void)output;
    if (args.size() != 1) {
        error << "file: expected one file name\n";
        return true;
    }
    fs.create_file(args[0], error);
    return true;
}
