#ifndef NODE_HPP
#define NODE_HPP
#include<iostream>
#include<string>
#include<vector>
using namespace std;
class Node{
public:
    Node(string n, Node* p,bool is_dir): name(n),parent(p),is_directory(is_dir){}
    virtual ~Node() {}
    string get_name() const {return name;}
    bool get_is_directory() const {return is_directory;}
    Node* get_parent() const {return parent;}
    virtual void print_info() const=0;
    virtual int get_size() const{return 0;}
protected:
    string name;
    Node* parent;
    bool is_directory;
};
class File : public Node {
public:
    File(string n, Node* p): Node(n,p,false),content("") {}
    void print_info() const override {
        cout<<"[File] "<<name<<endl;
    }
    string get_content()const {return content;}
    void set_content(const string& text){content=text;}
    int get_size() const override { return content.size(); }
private:
    string content;
};
class Directory : public Node{
public:
    Directory(string n , Node* p): Node(n,p,true) {}
    ~Directory()override {
        for(Node* child:children){
            delete child;
        }
        children.clear();
    }
    void print_info() const override{
        cout<<"[Directory] "<<name<<endl;
    }
    void add_child(Node* child){
        children.push_back(child);
    }
    const vector<Node*>& get_children()const {
        return children;
    }
    Node* find_child(const string& name)const {
        for(Node* child : children) {
            if (child->get_name() == name) {
                return child;
            }
        }
        return nullptr;
    }
    bool has_child(const string& name) const {
        return find_child(name) != nullptr;
    }
    Node* detach_child(const string& name);
    int get_size() const override { return 4096; }
private:
    vector<Node*>children;
};
#endif
