#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "ExitCommand.hpp"
#include "PwdCommand.hpp"
#include "CdCommand.hpp"
#include "LsCommand.hpp"
#include "FileCommand.hpp"
#include "NanoCommand.hpp"
#include "MvCommand.hpp"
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
    vector<string> args;
    bool result = exitCommand.execute(
        args, fs, input, output, error
    );
    check(!result && error.str().empty(), "Test 1");
    args.push_back("extra");
    result = exitCommand.execute(
        args, fs, input, output, error
    );
    check(
        result && error.str() == "exit: too many arguments\n",
        "Test 2"
    );
    PwdCommand pwdCommand;
    args.clear();
    result = pwdCommand.execute(
        args, fs, input, output, error
    );
    check(
        result && output.str() == "/home/ali\n",
        "Test 3"
    );
    fs.mkdir("docs", output, error);
    CdCommand cdCommand;
    args = {"docs"};
    result = cdCommand.execute(
        args, fs, input, output, error
    );
    check(
        result && error.str().empty(),
        "Test 4"
    );
    args.clear();
    result = pwdCommand.execute(
        args, fs, input, output, error
    );
    check(
        result && output.str() == "/home/ali/docs\n",
        "Test 5"
    );
    LsCommand lsCommand;
    result = lsCommand.execute(
        args, fs, input, output, error
    );
    check(result && error.str().empty(), "Test 6");
    FileCommand fileCommand;
    args = {"notes.txt"};
    result = fileCommand.execute(
        args, fs, input, output, error
    );
    check(
        result && fs.exists("notes.txt"),
        "Test 7"
    );
    result = fileCommand.execute(
        args, fs, input, output, error
    );
    check(
        result && !error.str().empty(),
        "Test 8"
    );
    check(
        expand_home("~") == "/home/ali",
        "Test 9"
    );
    check(
        expand_home("~/Documents") == "/home/ali/Documents",
        "Test 10"
    );
    check(
        expand_home("/home/test/file.txt") ==
        "/home/test/file.txt",
        "Test 11"
    );
    args = {"missing"};
    result = cdCommand.execute(
        args, fs, input, output, error
    );
    check(
        result && !error.str().empty(),
        "Test 12"
    );
    cout << "\nRESULT: " << passed << "/" << total << '\n';
    return passed == total ? 0 : 1;
}
// --- Mahdieh's Tests (FileSystem, Node, Directory, File) ---

    // Test 10: pwd در ریشه (/)
    total++;
    output.str("");
    error.str("");
    fs.pwd(output);
    if (output.str() == "/\n") {
        cout << "Test 10 PASS\n";
        passed++;
    } else {
        cout << "Test 10 FAIL\n";
    }

    // Test 11: mkdir و بررسی exists
    total++;
    output.str("");
    error.str("");
    fs.mkdir("docs", output, error);
    if (fs.exists("/docs") && error.str().empty()) {
        cout << "Test 11 PASS\n";
        passed++;
    } else {
        cout << "Test 11 FAIL\n";
    }

    // Test 12: cd به پوشه جدید و بررسی pwd
    total++;
    output.str("");
    error.str("");
    fs.cd("docs", error);
    fs.pwd(output);
    if (output.str() == "/docs\n" && error.str().empty()) {
        cout << "Test 12 PASS\n";
        passed++;
    } else {
        cout << "Test 12 FAIL\n";
    }

    // Test 13: cd به پوشه ناموجود (بررسی پیام خطای استاندارد)
    total++;
    output.str("");
    error.str("");
    fs.cd("nonexistent", error);
    if (error.str() == "cd: nonexistent: No such file or directory\n") {
        cout << "Test 13 PASS\n";
        passed++;
    } else {
        cout << "Test 13 FAIL\n";
    }

    // Test 14: create_file و بررسی ls
    total++;
    output.str("");
    error.str("");
    fs.create_file("notes.txt", error);
    fs.ls(output);
    if (fs.exists("notes.txt") && output.str() == "notes.txt\n" && error.str().empty()) {
        cout << "Test 14 PASS\n";
        passed++;
    } else {
        cout << "Test 14 FAIL\n";
    }

    // Test 15: cd به فایل (خطای Not a directory)
    total++;
    output.str("");
    error.str("");
    fs.cd("notes.txt", error);
    if (error.str() == "cd: notes.txt: Not a directory\n") {
        cout << "Test 15 PASS\n";
        passed++;
    } else {
        cout << "Test 15 FAIL\n";
    }

    // Test 16: move (تغییر نام فایل)
    total++;
    if (fs.move("notes.txt", "renamed.txt") && !fs.exists("notes.txt") && fs.exists("renamed.txt")) {
        cout << "Test 16 PASS\n";
        passed++;
    } else {
        cout << "Test 16 FAIL\n";
    }

    // Test 17: remove و بازگشت به ریشه با cd("..")
    total++;
    output.str("");
    error.str("");
    bool removed = fs.remove("renamed.txt");
    fs.cd("..", error);
    fs.pwd(output);
    if (removed && !fs.exists("/docs/renamed.txt") && output.str() == "/\n") {
        cout << "Test 17 PASS\n";
        passed++;
    } else {
        cout << "Test 17 FAIL\n";
    }
    cout << "\nRESULT: " << passed << "/" << total << '\n';
