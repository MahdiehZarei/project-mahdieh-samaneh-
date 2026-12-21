# Linux Shell Simulator
This is a university project written in C++.
The goal of this project is to create a simple Linux shell simulator.
It works with files and directories in a virtual file system.

## Main Features
Command execution
Home directory expansion using `~`
File editing with `nano`
Moving files with `mv`
Wildcard patterns
Command history using `BigDashHistory`

## Creative Feature: BigDashHistory

**What it does:** Keeps a numbered list of commands executed during the current shell session and prints them in order.
**How to use:** Run `BigDashHistory` without any arguments. If extra arguments are passed, it prints `BigDashHistory: too many arguments`.
**Why we chose it:** Viewing command history is one of the most practical features in real Linux shells, and it is easy to test and demonstrate without changing the default output of standard commands.

## Project Files
Command.hpp
Shell.hpp / Shell.cpp
ExitCommand.hpp / ExitCommand.cpp
NanoCommand.hpp / NanoCommand.cpp
MvCommand.hpp / MvCommand.cpp
ShellUtils.hpp / ShellUtils.cpp
wildcard.hpp / Wildcard.cpp
BigDashHistory.hpp / BigDashHistory.cpp
BigDashColor.hpp / BigDashColor.cpp
node.hpp / Node.cpp
FileSystem.hpp / FileSystem.cpp
tests.cpp

## File System & Core Commands (Mahdieh Zarei)
Tree structure implementation (`Node`, `File`, `Directory`)
Parent-child management (`find_child`, `has_child`, `detach_child`)
Path resolution (`resolve_path` supporting absolute/relative paths, `.`, and `..`)
File and directory operations (`mkdir`, `create_file`, `exists`, `remove`, `move`)
`std::ostream&` overloads for command integration
`pwd` command (prints current absolute path)
`cd` command (supports `/`, `~`, `.`, `..`, and standard error messages)
`ls` command (supports `-a`, `-l`, `-la`/`-al`, and multiple paths)
`file` command (identifies node types)

## Team Members
Samaneh Soltani
Mahdieh Zarei
