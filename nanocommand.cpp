#include "NanoCommand.hpp"
#include <string>

bool NanoCommand::execute(
    const std::vector<std::string>& args,
    FileSystem& fs,
    std::istream& input,
    std::ostream& output,
    std::ostream& error
) {
    if (args.size() != 1) {
        error << "nano: expected one file name" << '\n';
        return true;
    }
    File* file = fs.find_file(args[0]);
    if (file == nullptr) {
        error << "nano: " << args[0] << ": file not found" << '\n';
        return true;
    }
    output << "Editing " << args[0] << '\n';
    output << "Enter text. Use :wq to save or :q to quit." << '\n';
    std::string line;
    std::string new_content;
    while (std::getline(input, line)) {
        if (line == ":wq") {
            file->set_content(file->get_content() + new_content);
            output << "Saved." << '\n';
            return true;
        }
        if (line == ":q") {
            output << "Changes discarded." << '\n';
            return true;
        }
        new_content += line + '\n';
    }
    return true;
}
