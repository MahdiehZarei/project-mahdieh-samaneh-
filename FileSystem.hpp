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
    std::string home_dir="/home/ali";
public:
    FileSystem();
    ~FileSystem();

    Node* resolve_path(const std::string& path) const;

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
    void pwd() const;
    void mkdir(const std::string& name);
    void create_file(const std::string& name);
    void cd(const std::string& path);
    void ls(const std::vector<std::string>& args = {}) const;
    void file(const std::string& path) const;

    const std::vector<Node*>& get_children() const;
    File* find_file(const std::string& path);
    bool exists(const std::string& path) const;
    bool remove(const std::string& path);
    bool move(
        const std::string& source,
        const std::string& destination
    );

    Directory* get_current_directory() const;
    std::string get_home_dir()const {return home_dir;}
};

#endif