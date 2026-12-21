#include "FileSystem.hpp"
#include <iostream>
#include <algorithm>
#include <sstream>
#include<iomanip>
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
void FileSystem::ls(const vector<string>& args)const{
    bool is_a_mode=false;
    bool is_l_mode=false;
    vector<string>paths;
    for(int i=0;i<args.size();i++){
        if (args[i] == "-a") {
            is_a_mode = true;
        } else if (args[i] == "-l") {
            is_l_mode = true;
        } else if (args[i] == "-la" || args[i] == "-al") {
            is_a_mode = true;
            is_l_mode = true;
        } else {
            paths.push_back(args[i]);
        }
    }
    if(paths.size()==0){
        paths.push_back(".");
    }
    for(int i=0;i<paths.size();i++){
        if(resolve_path(paths[i])==nullptr){
            cout<<"ls: cannot access '"<<paths[i]<<"': No such file or directory" << endl;
            return;
        }
    }
    for (int i = 0; i < paths.size(); i++) {
        Node* node = resolve_path(paths[i]);
        if (!node->get_is_directory()) {
            if (is_l_mode) cout << "- " << setw(6) << node->get_size() << " " << paths[i] << endl;
            else cout << paths[i] << endl;
        }
    }
    bool printed=false;
    for (int i = 0; i < paths.size(); i++) {
        Node* node = resolve_path(paths[i]);
        if (!node->get_is_directory()) 
            continue;
        if(printed)
            cout<<endl;
        if (paths.size() > 1) {
            cout << paths[i] << ":" << endl;
        }
        printed=true;
        Directory* dir = (Directory*)node;
        const vector<Node*>& children = dir->get_children();
        vector<string> names;
        for (int j = 0; j < children.size(); j++) {
            names.push_back(children[j]->get_name());
        }
        sort(names.begin(), names.end());
        if (is_a_mode) {
            if (is_l_mode) {
                cout << "d " << setw(6) << 4096 << " ." << endl;
                cout << "d " << setw(6) << 4096 << " .." << endl;
            } else {
                cout << "." << endl << ".." << endl;
            }
        }
        for (int j = 0; j < names.size(); j++) {
            if (!is_a_mode && names[j][0] == '.') continue;
            Node* child = dir->find_child(names[j]);
            if (child == nullptr)
                 continue;
            if (is_l_mode) {
                char type = child->get_is_directory() ? 'd' : '-';
                int size = child->get_is_directory() ? 4096 : child->get_size();
                cout << type << " " << setw(6) << size << " " << names[j] << endl;
            } else {
                cout << names[j] << endl;
            }
        }
    }
}
void FileSystem::cd(const string& path){
    if (path == "/"||path==""||path=="~") {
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
    Node* target = resolve_path(path);
    if (target == nullptr) {
        cout <<"cd: "<<path<<": No such file or directory"<< endl;
    } else if (!target->get_is_directory()) {
        cout <<"cd: "<<path<<": Not a directory"<< endl;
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
void FileSystem::file(const string& path) const {
    Node* target = resolve_path(path);
    if (target == nullptr) {
        cout << "file: cannot open '" << path << "' (No such file or directory)" << endl;
        return;
    }
    cout << path << ": ";
    if (target->get_is_directory()) {
        cout << "directory" << endl;
    } else if (target->get_size() == 0) {
        cout << "empty" << endl;
    } else if ((path.size() >= 4 && path.substr(path.size() - 4) == ".cpp") ||
               (path.size() >= 2 && path.substr(path.size() - 2) == ".h")) {
        cout << "C++ source, ASCII text" << endl;
    } else {
        cout << "ASCII text" << endl;
    }
}
Node* FileSystem::resolve_path(const string& path)const{
    if(path=="")
        return nullptr;
    Node* current;
    if(path[0]=='/'){
        current=root;
    }else{
        current=current_directory;
    }
    vector<string>parts;
    string current_part="";
    for(int i=0;i<path.length();i++){
        if(path[i]=='/'){
            if(current_part !=""){
                parts.push_back(current_part);
                current_part="";
            }
        }else{
            current_part+=path[i];
        }
    }
    if(current_part !=""){
        parts.push_back(current_part);
    }
    for (int i = 0; i < parts.size(); i++) {
        string part = parts[i];

        if (part == ".") {
            continue;
        } else if (part == "..") {
            if (current->get_parent() != nullptr) {
                current = current->get_parent();
            }
        } else {
            if (!current->get_is_directory()) {
                return nullptr;
            }
            Directory* dir = (Directory*)current;
            current = dir->find_child(part);
            if (current == nullptr) {
                return nullptr;
            }
        }
    }
    return current;
}

Directory* FileSystem::get_current_directory() const {
    return current_directory;
}

bool FileSystem::exists(const std::string& path) const {
    return resolve_path(path) != nullptr;
}

bool FileSystem::remove(const std::string& path) {
    Node* target = resolve_path(path);
    if (target == nullptr || target == root) {
        return false;
    }
    Directory* parent = static_cast<Directory*>(target->get_parent());
    if (parent == nullptr) {
        return false;
    }
    Node* detached = parent->detach_child(target->get_name());
    if (detached != nullptr) {
        delete detached;
        return true;
    }
    return false;
}

bool FileSystem::move(const std::string& source, const std::string& destination) {
    Node* src_node = resolve_path(source);
    if (src_node == nullptr || src_node == root) {
        return false;
    }
    Directory* src_parent = static_cast<Directory*>(src_node->get_parent());
    if (src_parent == nullptr) {
        return false;
    }

    Node* dest_node = resolve_path(destination);
    if (dest_node != nullptr && dest_node->get_is_directory()) {
        // جابه‌جایی به داخل یک پوشه موجود
        Directory* dest_dir = static_cast<Directory*>(dest_node);
        Node* detached = src_parent->detach_child(src_node->get_name());
        if (detached == nullptr) return false;
        detached->set_parent(dest_dir);
        dest_dir->add_child(detached);
        return true;
    }

    // تغییر نام یا جابه‌جایی به مسیر جدید
    size_t last_slash = destination.find_last_of('/');
    Directory* dest_parent = nullptr;
    std::string new_name;

    if (last_slash == std::string::npos) {
        dest_parent = current_directory;
        new_name = destination;
    } else {
        std::string parent_path = (last_slash == 0) ? "/" : destination.substr(0, last_slash);
        new_name = destination.substr(last_slash + 1);
        Node* p_node = resolve_path(parent_path);
        if (p_node == nullptr || !p_node->get_is_directory()) {
            return false;
        }
        dest_parent = static_cast<Directory*>(p_node);
    }

    if (new_name.empty()) {
        return false;
    }

    Node* detached = src_parent->detach_child(src_node->get_name());
    if (detached == nullptr) return false;
    detached->set_name(new_name);
    detached->set_parent(dest_parent);
    dest_parent->add_child(detached);
    return true;
}

void FileSystem::pwd(std::ostream& output) const {
    if (current_directory == root) {
        output << "/" << '\n';
        return;
    }
    std::string path = "";
    Node* temp = current_directory;
    while (temp != root) {
        path = "/" + temp->get_name() + path;
        temp = temp->get_parent();
    }
    output << path << '\n';
}

void FileSystem::mkdir(const std::string& name, std::ostream& output, std::ostream& error) {
    if (current_directory->has_child(name)) {
        error << "error: directory already exists!" << '\n';
    } else {
        Directory* new_dir = new Directory(name, current_directory);
        current_directory->add_child(new_dir);
    }
}

void FileSystem::create_file(const std::string& name, std::ostream& error) {
    if (current_directory->has_child(name)) {
        error << "error: file already exists!" << '\n';
    } else {
        File* new_file = new File(name, current_directory);
        current_directory->add_child(new_file);
    }
}

void FileSystem::cd(const std::string& path, std::ostream& error) {
    if (path == "/" || path == "" || path == "~") {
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
    Node* target = resolve_path(path);
    if (target == nullptr) {
        error << "cd: " << path << ": No such file or directory" << '\n';
    } else if (!target->get_is_directory()) {
        error << "cd: " << path << ": Not a directory" << '\n';
    } else {
        current_directory = static_cast<Directory*>(target);
    }
}

void FileSystem::ls(std::ostream& output) const {
    const std::vector<Node*>& children = current_directory->get_children();
    std::vector<std::string> names;
    for (size_t i = 0; i < children.size(); i++) {
        names.push_back(children[i]->get_name());
    }
    std::sort(names.begin(), names.end());
    for (size_t i = 0; i < names.size(); i++) {
        if (names[i][0] == '.') continue;
        output << names[i] << '\n';
    }
}
