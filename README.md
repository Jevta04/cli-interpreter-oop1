# cli2deo — CLI Interpreter in C++

A command-line interpreter written in C++ that mimics core Unix/Linux shell functionality.
Developed as a course project for **Objektno Orijentisano Programiranje 1 (OOP1)**.

---

## About the Project

The interpreter reads user input line by line, parses it, and executes the corresponding commands.
It supports pipelines, input/output redirection, multi-line input, and batch execution from a file.

The project is structured using object-oriented principles with clearly separated responsibilities across multiple classes:

- **`Interpreter`** — main loop that drives the program
- **`InputHandler`** — parsing input lines, pipelines, redirections, and quote handling
- **`Commands`** — execution logic for each supported command
- **`ErrorHandler`** — centralized error reporting with context highlighting

---

## Project Structure

```
cli2deo/
├── main.cpp            # Entry point — creates and starts the Interpreter
├── Interpreter.h/.cpp  # Main loop, ties all components together
├── InputHandler.h/.cpp # Lexing and parsing of input lines
├── Commands.h/.cpp     # Implementation of all supported commands
├── ErrorHandler.h/.cpp # Error handling and display
└── cli2deo.sln         # Visual Studio solution file
```

---

## Features

- Command parsing with support for options and arguments
- Pipeline chaining with `|` (output of one command becomes input of the next)
- Input/output redirection: `<`, `>`, `>>`
- Multi-line input (terminated with Ctrl+Z)
- Quote handling — strings in double quotes are treated as a single token
- Batch command execution from file or multi-line input
- Custom prompt via the `prompt` command
- Descriptive error messages with context highlighting

---

## Supported Commands

| Command      | Description                                               |
|--------------|-----------------------------------------------------------|
| `echo`       | Print text to stdout                                      |
| `prompt`     | Change the command prompt symbol                          |
| `time`       | Display current time in `HH:MM:SS` format                 |
| `date`       | Display current date in `DD.MM.YYYY` format               |
| `touch`      | Create a new empty file                                   |
| `truncate`   | Clear the contents of an existing file                    |
| `rm`         | Delete a file                                             |
| `wc`         | Count words (`-w`) or characters (`-c`) in input          |
| `tr`         | Replace all occurrences of one string with another        |
| `head`       | Display the first N lines of input (`-n<count>`)          |
| `batch`      | Execute a sequence of commands from input or a file       |
| `exit`       | Exit the interpreter                                      |

---

## Build

Open `cli2deo.sln` in **Visual Studio 2017 or newer** and build the solution (x64 Debug or Release).

No external dependencies — only the C++ standard library is used.

---

## Usage Examples

```
$ echo Hello World
Hello World

$ echo foo | tr foo bar
bar

$ head -n2 < input.txt

$ echo output > result.txt

$ echo appended line >> result.txt

$ wc -w < document.txt

$ prompt >
> echo custom prompt works
custom prompt works
```

---

## How to Add a New Command

The codebase is designed to be easily extensible. To add a new command:

1. Declare the private method in `Commands.h`
2. Add a new entry to the `CommandType` enum in `InputHandler.h`
3. Register it in `getCommandType()` and `getMeta()` in `InputHandler.cpp`
4. Add the case to the `switch` in `Commands.cpp` and implement the function

---

## Course

This project was developed as part of the course:
**Objektno Orijentisano Programiranje 1 (OOP1)**
School of Electrical Engineering, University of Belgrade
