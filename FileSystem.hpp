#ifndef FILESYSTEM_HPP
#define FILESYSTEM_HPP
#include "Node.hpp"
#include <string>
using namespace std;
class FileSystem{
public:
    FileSystem();
    ~FileSystem();
    void pwd()const;
    void mkdir(const string& name);
    void create_file(const string& name);
    void cd(const string& path);
    void ls(const vector<string>& arg={})const;
    const vector<Node*>& get_children() const;
    File* find_file(const string& path);
    Node* resolve_path(const string& path) const;
    bool exists(const string& path) const;
    bool remove(const string& path);
    bool move(const string& source, const string& destination);
    void file(const string& name) const;
private:
    Directory* root;
    Directory* current_directory;
};
#endif
