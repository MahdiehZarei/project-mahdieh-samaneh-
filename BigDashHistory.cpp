#include "BigDashHistory.hpp"

std::vector<std::string> BigDashHistory::history;
void BigDashHistory::add_command(const std::string& command) {
    history.push_back(command);
}
bool BigDashHistory::execute(
    const std::vector<std::string>& args,
    FileSystem& fs,
    std::istream& input,
    std::ostream& output,
    std::ostream& error
) {
    if (!args.empty()) {
        error << "BigDashHistory: too many arguments" << '\n';
        return true;
    }
    for (int i = 0; i < (int)history.size(); i++) {
        output << i + 1 << "  " << history[i] << '\n';
    }
    return true;
}
