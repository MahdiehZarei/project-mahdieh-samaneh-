#ifndef FILESYSTEM_HPP
#define FILESYSTEM_HPP

#include "Node.hpp"

#include <iostream>
#include <string>
#include <vector>

class FileSystem {
private:
    Directory* root;
    Directory* current_directory;

    Node* resolve_path(const std::string& path) const;

public:
    FileSystem();
    ~FileSystem();

    // Directory and file operations
    void pwd(std::ostream& output) const;

    void mkdir(
        const std::string& name,
        std::ostream& output,
        std::ostream& error
    );

    void create_file(
        const std::string& name,
        std::ostream& error
    );

    void cd(
        const std::string& path,
        std::ostream& error
    );

    void ls(std::ostream& output) const;

    // File lookup and management
    const std::vector<Node*>& get_children() const;

    File* find_file(const std::string& path);

    bool exists(const std::string& path) const;

    bool remove(const std::string& path);

    bool move(
        const std::string& source,
        const std::string& destination
    );

    // Current directory
    Directory* get_current_directory() const;
};

#endif
