#ifndef wildcard_hpp
#define wildcard_hpp

#include <string>
#include <vector>
#include "FileSystem.hpp"
std::vector<std::string> expand_wildcards(
    const std::vector<std::string>& args,
    FileSystem& fs
);
#endif
