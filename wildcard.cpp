#include "Wildcard.hpp"
#include <algorithm>

bool has_wildcard(const std::string& text) {
    return text.find('*') != std::string::npos ||
           text.find('?') != std::string::npos ||
           text.find('[') != std::string::npos;
}
bool match_bracket(
    const std::string& pattern,
    int& p,
    char character
) {
    int end = p + 1;
    bool found = false;
    bool negated = false;

    if (end < (int)pattern.length() && pattern[end] == '!') {
        negated = true;
        end++;
    }
    while (end < (int)pattern.length() && pattern[end] != ']') {
        if (pattern[end] == character) {
            found = true;
        }
        end++;
    }
    if (end == (int)pattern.length()) {
        return false;
    }
    p = end + 1;
    if (negated) {
        return !found;
    }
    return found;
}
bool wildcard_match(
    const std::string& pattern,
    int p,
    const std::string& name,
    int n
) {
    if (p == (int)pattern.length()) {
        return n == (int)name.length();
    }
    if (pattern[p] == '*') {
        while (p < (int)pattern.length() && pattern[p] == '*') {
            p++;
        }
        for (int i = n; i <= (int)name.length(); i++) {
            if (wildcard_match(pattern, p, name, i)) {
                return true;
            }
        }
        return false;
    }
    if (n >= (int)name.length()) {
        return false;
    }
    if (pattern[p] == '?') {
        return wildcard_match(pattern, p + 1, name, n + 1);
    }
    if (pattern[p] == '[') {
        int next = p;
        if (!match_bracket(pattern, next, name[n])) {
            return false;
        }
        return wildcard_match(pattern, next, name, n + 1);
    }
    if (pattern[p] == name[n]) {
        return wildcard_match(pattern, p + 1, name, n + 1);
    }
    return false;
}
bool wildcard_match(
    const std::string& pattern,
    const std::string& name
) {
    return wildcard_match(pattern, 0, name, 0);
}
std::vector<std::string> expand_wildcards(
    const std::vector<std::string>& args,
    FileSystem& fs
) {
    std::vector<std::string> result;
    for (int i = 0; i < (int)args.size(); i++) {
        const std::string& pattern = args[i];
        if (!has_wildcard(pattern)) {
            result.push_back(pattern);
            continue;
        }
        std::vector<std::string> matches;
        const std::vector<Node*>& children = fs.get_children();
        for (Node* child : children) {
            std::string name = child->get_name();
            if (!name.empty() && name[0] == '.' &&
                pattern[0] != '.') {
                continue;
            }
            if (wildcard_match(pattern, name)) {
                matches.push_back(name);
            }
        }
        std::sort(matches.begin(), matches.end());
        if (matches.empty()) {
            result.push_back(pattern);
        }
        else {
            for (const std::string& name : matches) {
                result.push_back(name);
            }
        }
    }
    return result;
}
