#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "ExitCommand.hpp"
#include "PwdCommand.hpp"
#include "CdCommand.hpp"
#include "LsCommand.hpp"
#include "FileCommand.hpp"
#include "ShellUtils.hpp"

using namespace std;
int main() {
    FileSystem fs;
    istringstream input("");
    ostringstream output;
    ostringstream error;
    int passed = 0;
    int total = 0;
    auto check = [&](bool condition, const string& name) {
        total++;
        if (condition) {
            cout << name << " PASS\n";
            passed++;
        } else {
            cout << name << " FAIL\n";
        }
        output.str("");
        output.clear();
        error.str("");
        error.clear();
    };
    ExitCommand exitCommand;
    PwdCommand pwdCommand;
    CdCommand cdCommand;
    LsCommand lsCommand;
    FileCommand fileCommand;
    vector<string> args;
    bool result = exitCommand.execute(
        args, fs, input, output, error
    );
    check(!result && error.str().empty(), "Test 1");
    args = {"extra"};
    result = exitCommand.execute(
        args, fs, input, output, error
    );
    check(result && !error.str().empty(), "Test 2");
    args.clear();
    result = pwdCommand.execute(
        args, fs, input, output, error
    );
    check(
        result && output.str() == "/home/ali\n",
        "Test 3"
    );
    fs.mkdir("docs", output, error);
    check(fs.exists("docs"), "Test 4");
    args = {"docs"};
    result = cdCommand.execute(
        args, fs, input, output, error
    );
    check(result && error.str().empty(), "Test 5");
    args.clear();
    result = pwdCommand.execute(
        args, fs, input, output, error
    );
    check(
        result && output.str() == "/home/ali/docs\n",
        "Test 6"
    );
    result = lsCommand.execute(
        args, fs, input, output, error
    );
    check(result && error.str().empty(), "Test 7");
    args = {"notes.txt"};
    result = fileCommand.execute(
        args, fs, input, output, error
    );
    check(result && fs.exists("notes.txt"), "Test 8");
    result = fileCommand.execute(
        args, fs, input, output, error
    );
    check(result && !error.str().empty(), "Test 9");
    check(
        expand_home("~") == "/home/ali",
        "Test 10"
    );
    check(
        expand_home("~/Documents") == "/home/ali/Documents",
        "Test 11"
    );
    check(
        expand_home("/home/test/file.txt") ==
        "/home/test/file.txt",
        "Test 12"
    );
    cout << "\nRESULT: " << passed << "/" << total << '\n';
    return passed == total ? 0 : 1;
}
