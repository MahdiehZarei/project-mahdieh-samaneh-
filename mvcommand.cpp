#include "MvCommand.hpp"
#include <string>

bool MvCommand::execute(
    const std::vector<std::string>& args,
    FileSystem& fs,
    std::istream& input,
    std::ostream& output,
    std::ostream& error
) {
    bool force = false;
    bool interactive = false;
    bool no_clobber = false;
    bool verbose = false;
    std::vector<std::string> paths;
    for (int i = 0; i < (int)args.size(); i++) {
        if (args[i] == "-f") {
            force = true;
        }
        else if (args[i] == "-i") {
            interactive = true;
        }
        else if (args[i] == "-n") {
            no_clobber = true;
        }
        else if (args[i] == "-v") {
            verbose = true;
        }
        else {
            paths.push_back(args[i]);
        }
    }
    if (paths.size() != 2) {
        error << "mv: expected source and destination" << '\n';
        return true;
    }
    std::string source = paths[0];
    std::string destination = paths[1];
    if (!fs.exists(source)) {
        error << "mv: cannot stat '" << source << "': no such file or directory" << '\n';
        return true;
    }
    if (fs.exists(destination)) {
        if (no_clobber) {
            return true;
        }
        if (interactive && !force) {
            output << "overwrite '" << destination << "'? ";
            std::string answer;
            std::getline(input, answer);
            if (answer != "y" && answer != "Y") {
                return true;
            }
        }
        if (force || interactive) {
            fs.remove(destination);
        }
    }
    fs.move(source, destination);
    if (verbose) {
        output << "'" << source << "' -> '" << destination << "'" << '\n';
    }
    return true;
}
