#include "ShellUtils.hpp"

std::string expand_home(const std::string& path) {
    if (path == "~") {
        return "/home/ali";
    }
    if (path.length() >= 2 && path[0] == '~' && path[1] == '/') {
        return "/home/ali" + path.substr(1);
    }
    return path;
}
