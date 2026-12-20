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
    void ls()const;
    const vector<Node*>& get_children() const;
private:
    Directory* root;
    Directory* current_directory;
};
#endif
