#ifndef NODE_HPP
#define NODE_HPP

#include <iostream>
#include <string>
#include <vector>

class Node {
public:
    Node(const std::string& name, Node* parent, bool is_directory);
    virtual ~Node();
    std::string get_name() const;
    bool get_is_directory() const;
    Node* get_parent() const;
    void set_parent(Node* new_parent);
    void set_name(const std::string& new_name);
    virtual void print_info() const = 0;
    virtual int get_size() const { return 0; }
protected:
    std::string name;
    Node* parent;
    bool is_directory;
};

class File : public Node {
public:
    File(const std::string& name, Node* parent);
    void print_info() const override;
    std::string get_content() const;
    void set_content(const std::string& text);
    int get_size() const override { return content.size(); }
private:
    std::string content;
};

class Directory : public Node {
public:
    Directory(const std::string& name, Node* parent);
    ~Directory() override;
    void print_info() const override;
    void add_child(Node* child);
    Node* find_child(const std::string& name) const;
    bool has_child(const std::string& name) const;
    const std::vector<Node*>& get_children() const;
    Node* detach_child(const std::string& name);
    int get_size() const override { return 4096; }
private:
    std::vector<Node*> children;
};

#endif