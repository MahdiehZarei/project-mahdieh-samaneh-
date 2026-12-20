#include "Node.hpp"
#include <iostream>
Node* Directory::detach_child(const string& name) {
    for (auto it = children.begin(); it != children.end(); ++it) {
        if ((*it)->get_name() == name) {
            Node* target = *it;
            children.erase(it);
            return target;
        }
    }
    return nullptr;
}
