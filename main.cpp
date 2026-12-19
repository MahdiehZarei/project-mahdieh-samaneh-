#include "FileSystem.hpp"

int main() {
    FileSystem fs;
    fs.mkdir("docs");
    fs.create_file("readme.txt");
    fs.ls();
    fs.cd("docs");
    fs.pwd();
    return 0;
}