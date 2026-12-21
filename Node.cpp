#include "Node.hpp"

Node::Node(
    const std::string& name,
    Node* parent,
    bool is_directory
) : name(name), parent(parent), is_directory(is_directory) {
}
Node::~Node() {
}
std::string Node::get_name() const {
    return name;
}
bool Node::get_is_directory() const {
    return is_directory;
}
Node* Node::get_parent() const {
    return parent;
}
void Node::set_parent(Node* new_parent) {
    parent = new_parent;
}
void Node::set_name(const std::string& new_name) {
    name = new_name;
}
File::File(const std::string& name, Node* parent)
    : Node(name, parent, false), content("") {
}
void File::print_info() const {
    std::cout << "[File] " << name << '\n';
}
std::string File::get_content() const {
    return content;
}
void File::set_content(const std::string& text) {
    content = text;
}
Directory::Directory(const std::string& name, Node* parent)
    : Node(name, parent, true) {
}
Directory::~Directory() {
    for (Node* child : children) {
        delete child;
    }
    children.clear();
}
void Directory::print_info() const {
    std::cout << "[Directory] " << name << '\n';
}
void Directory::add_child(Node* child) {
    if (child != nullptr) {
        child->set_parent(this);
        children.push_back(child);
    }
}
Node* Directory::find_child(const std::string& child_name) const {
    for (Node* child : children) {
        if (child->get_name() == child_name) {
            return child;
        }
    }
    return nullptr;
}
bool Directory::has_child(const std::string& child_name) const {
    return find_child(child_name) != nullptr;
}
const std::vector<Node*>& Directory::get_children() const {
    return children;
}
Node* Directory::detach_child(const std::string& child_name) {
    for (std::vector<Node*>::iterator it = children.begin();
         it != children.end(); ++it) {
        if ((*it)->get_name() == child_name) {
            Node* target = *it;
            children.erase(it);
            target->set_parent(nullptr);
            return target;
        }
    }
    return nullptr;
}
