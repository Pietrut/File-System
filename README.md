# Virtual File System

A command-line virtual file system written in **C++**, inspired by the Windows Command Prompt.

The project simulates a basic directory and file management system using a tree-based structure. It supports directory navigation, file creation, renaming, deletion, and basic text manipulation through custom commands.

## Features

- Tree-based filesystem structure using pointers.
- Directory and file management.
- Relative and absolute path resolution.
- Parent-child relationships between nodes.
- File text writing and appending.

## Commands

| Command | Description | Usage |
|---------|-------------|-------|
| `cd`    | Changes the current directory. | `cd folder` |
| `dir`   | Lists the contents of the current directory.| `dir`|
| `mkdir` / `md` | Creates a new directory. | `mkdir folder` |
| `rmdir` / `rd` | Removes an empty directory. | `rmdir folder` |
| `rmdir /s` | Removes a directory and its contents recursively. | `rmdir /s folder` |
| `rmdir /s /a` | Removes a directory and its contents without confirmation. | `rmdir /s /a folder` |
| `ren`   | Renames a file or directory. | `ren old_name new_name` |
| `echo >` | Writes text to a file, overwriting its contents. | `echo Hello > file.txt` |
| `echo >>` | Appends text to a file. | `echo Hello >> file.txt` |
| `type`  | Displays the contents of a text file. | `type file.txt` |


## Technologies

- **Language:** C++
- **Standard:** C++23
- **Compiler:** GCC (MinGW-w64 / MSYS2)

## License

This project is licensed under the MIT License.