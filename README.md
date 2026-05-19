# Simplified Shell-Clone

# Simple Shell (UCD Assignment 2)

A basic UNIX shell implementation written in C for educational purposes. Supports command execution, output redirection, and handles common Linux commands.

## 👤 Author
- **Me** 

## 📋 Features

| Feature | Support |
|---------|---------|
| Command execution (ls, date, mkdir, pwd, rm, echo, cat, touch, mv, rmdir) | ✅ |
| Output redirection (`>`) | ✅ |
| Ctrl+C (SIGINT) handling | ✅ (ignored in parent) |
| Command parsing with arguments | ✅ |
| Timestamp prompt `[dd/mm hh:mm]#` | ✅ |
| cd (directory change) | ⚠️ (doesn't persist) |

## 🚀 Commands Supported

``bash
ls [-options] [path]
date
mkdir directory
pwd
rm file
cd directory      # child only - won't persist
echo text
cat file
touch file
mv source dest
rmdir directory

## Example Session
[20/05 14:30]# ls -l
total 48
-rwxr-xr-x 1 tirea tirea 24056 May 20 14:30 myshell
-rw-r--r-- 1 tirea tirea  4856 May 20 14:28 main.c

[20/05 14:31]# echo Hello > output.txt

[20/05 14:31]# cat output.txt
Hello

[20/05 14:31]# exit
(use Ctrl+D or Ctrl+C to exit)

⚠️ Limitations
cd changes directory in child process, does NOT affect parent shell

No pipe (|) support

No background execution (&)

Commands are hardcoded (doesn't use PATH environment variable)

Memory leak: input buffer not freed after each iteration

🔜 Future Improvements
Implement cd to persist in parent shell

Add pipe support for command chaining

Use execvp with PATH lookup (remove hardcoded commands)

Fix memory leaks

Add background process support (&)

Add command history

Tab completion

🧪 Testing
Tested on Ubuntu WSL with commands:

bash

ls -la

pwd

echo "test"

mkdir newfolder

> output.txt

cat output.txt
