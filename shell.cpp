#include "Shell.hpp"
#include "ExitCommand.hpp"
#include "NanoCommand.hpp"
#include "MvCommand.hpp"
#include "BigDashHistory.hpp"
#include "ShellUtils.hpp"
#include "Wildcard.hpp"
#include <exception>

Shell::Shell() {
    running = true;
    register_commands();
}
Shell::~Shell() {
    for (auto item : commands) {
        delete item.second;
    }
    commands.clear();
}
void Shell::register_commands() {
    commands["exit"] = new ExitCommand();
    commands["nano"] = new NanoCommand();
    commands["mv"] = new MvCommand();
    commands["BigDashHistory"] = new BigDashHistory();
}
std::vector<std::string> Shell::parse(const std::string& line) {
    std::vector<std::string> words;
    std::string word;
    for (size_t i = 0; i < line.length(); i++) {
        if (line[i] == ' ' || line[i] == '\t') {
            if (!word.empty()) {
                words.push_back(word);
                word.clear();
            }
        }
        else {
            word += line[i];
        }
    }
    if (!word.empty()) {
        words.push_back(word);
    }
    return words;
}
void Shell::run(
    std::istream& input,
    std::ostream& output,
    std::ostream& error
) {
    std::string line;
    while (running) {
        output << "ali@linux-sim:~$ ";
        if (!std::getline(input, line)) {
            running = false;
            break;
        }
        std::vector<std::string> words = parse(line);
        if (words.empty()) {
            continue;
        }
        BigDashHistory::add_command(line);
        std::string command_name = words[0];
        std::vector<std::string> args;
        for (size_t i = 1; i < words.size(); i++) {
            args.push_back(expand_home(words[i]));
        }

        try {
            args = expand_wildcards(args, fs);

            if (commands.find(command_name) == commands.end()) {
                error << command_name
                      << ": command not found" << '\n';
                continue;
            }
            running = commands[command_name]->execute(
                args,
                fs,
                input,
                output,
                error
            );
        }
        catch (const std::exception& e) {
            error << e.what() << '\n';
        }
    }
}
