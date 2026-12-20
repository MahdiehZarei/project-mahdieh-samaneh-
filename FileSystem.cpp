#include "FileSystem.hpp"
#include <iostream>
using namespace std;
FileSystem::FileSystem(){
    root= new Directory("/",nullptr);
    current_directory=root;
}
FileSystem::~FileSystem(){
    delete root;
}
void FileSystem::pwd()const{
    if (current_directory == root) {
        cout << "/" << endl;
        return;
    }
    string path = "";
    Node* temp = current_directory;
    while (temp != root) {
        path = "/" + temp->get_name() + path;
        temp = temp->get_parent();
    }
    cout << path << endl;
}
void FileSystem::mkdir(const string& name){
    if(current_directory->has_child(name)){
        cout<<"error:directory already exists!"<<endl;
    }else{
    Directory* new_dir= new Directory(name, current_directory);
    current_directory->add_child(new_dir);
    }
}
void FileSystem::ls()const{
    const vector<Node*>& children =current_directory->get_children();
    for (size_t i = 0; i < children.size(); i++) {
        if (children[i]->get_is_directory()) {
            cout << children[i]->get_name() << "/ ";
        } else {
            cout << children[i]->get_name() << " ";
        }
    }
    cout<<endl;
}
void FileSystem::cd(const string& path){
    if (path == "/") {
        current_directory = root;
        return;
    }
    if (path == ".") {
        return;
    }
    if (path == "..") {
        if (current_directory->get_parent() != nullptr) {
            current_directory = static_cast<Directory*>(current_directory->get_parent());
        }
        return;
    }
    Node* target = current_directory->find_child(path);
    if (target == nullptr) {
        cout << "error: directory not found!" << endl;
    } else if (!target->get_is_directory()) {
        cout << "error: not a directory!" << endl;
    } else {
        current_directory = static_cast<Directory*>(target);
    }
}
void FileSystem::create_file(const string& name){
    if (current_directory->has_child(name)) {
        cout << "error: file already exists!" << endl;
    } else {
        File* new_file = new File(name, current_directory);
        current_directory->add_child(new_file);
    }
}
const vector<Node*>& FileSystem::get_children() const {
    return current_directory->get_children();
}
File* FileSystem::find_file(const string& path) {
    Node* target = resolve_path(path); 
    if (target == nullptr || target->get_is_directory()) {
        return nullptr;
    }
    return static_cast<File*>(target);
}
