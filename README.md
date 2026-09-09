# Simple Shell-Clone

*A basic UNIX shell implementation written in C for educational purposes.*

---

## Overview

A lightweight command-line shell that demonstrates core operating systems concepts including process management, signal handling, and I/O redirection. Built from the ground up to understand how shells actually work.

---

## Features

| Feature | Support |
|---------|---------|
| Command execution (ls, date, mkdir, pwd, rm, echo, cat, touch, mv, rmdir) | ✅ |
| Output redirection (`>`) | ✅ |
| Ctrl+C (SIGINT) handling | ✅ |
| Command parsing with arguments | ✅ |
| Timestamp prompt `[dd/mm hh:mm]#` | ✅ |
| cd (directory change) | ⚠️ Child process only |

---

## Commands

```bash
ls [-options] [path]   # List directory contents
date                   # Display current date/time
mkdir directory        # Create new directory
pwd                    # Print working directory
rm file                # Remove file
cd directory           # Change directory (child only)
echo text              # Display text
cat file               # Display file contents
touch file             # Create empty file
mv source dest         # Move/rename file
rmdir directory        # Remove empty directory
exit                   # Exit shell (Ctrl+D or Ctrl+C)
```

---

## Example Session

```bash
[20/05 14:30]# ls -l
total 48
-rwxr-xr-x 1 tirea tirea 24056 May 20 14:30 myshell
-rw-r--r-- 1 tirea tirea  4856 May 20 14:28 main.c

[20/05 14:31]# echo Hello > output.txt

[20/05 14:31]# cat output.txt
Hello

[20/05 14:31]# exit
```

---

## Installation

### Prerequisites
- C compiler (gcc)
- Linux/Unix environment (or WSL)

### Build

```bash
git clone https://github.com/TireJoye9/simple-shell-clone.git
cd simple-shell-clone
gcc -o myshell main.c -Wall -Wextra
./myshell
```

---

## Project Structure

```
simple-shell-clone/
├── main.c      # Core shell implementation
└── README.md   # Documentation
```

---

## Technical Highlights

- **Process Management**: Uses `fork()` and `exec()` to launch commands in child processes
- **Signal Handling**: Implements custom SIGINT handler for graceful Ctrl+C behavior
- **I/O Redirection**: Supports output redirection using `dup2()` and file descriptors
- **Command Parsing**: Tokenizes user input into command and arguments
- **Error Handling**: Provides meaningful error messages for invalid commands

---


## Author

**Tire Aruwajoye**  
[GitHub](https://github.com/TireJoye9)

---

*Last Updated: September 2026*
