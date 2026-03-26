# cli OOP1 Project

A command-line interpreter written in C++ that mimics Unix/Linux shell functionality.

## Features

- Command parsing with support for options and arguments
- Pipeline chaining with `|`
- Input/output redirection: `<`, `>`, `>>`
- Multi-line input (Ctrl+Z to finish)
- Quote handling (strings in double quotes are preserved)
- Batch command execution from file

## Supported Commands

| Command    | Description                                  |
|------------|----------------------------------------------|
| `echo`     | Print text to stdout                         |
| `prompt`   | Change the command prompt                    |
| `time`     | Display current time (HH:MM:SS)              |
| `date`     | Display current date (DD.MM.YYYY)            |
| `touch`    | Create a new empty file                      |
| `truncate` | Clear file contents                          |
| `rm`       | Delete a file                                |
| `wc`       | Word/character counter (`-w`, `-c`)          |
| `tr`       | Text replacement/translation                 |
| `head`     | Display first N lines (`-n<count>`)          |
| `batch`    | Execute commands from input                  |
| `exit`     | Exit the interpreter                         |

## Build

Open `cli2deo.sln` in Visual Studio 2017 or newer and build the solution (x64 Debug or Release).

## Usage

Run the compiled executable and start typing commands:

```
$ echo Hello World
Hello World

$ echo foo | tr foo bar
bar

$ head -n2 < file.txt

$ echo output > result.txt
```
