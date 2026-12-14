# Line Editor in C

## Team members
- Mohammed Shamsul Qhadri Shareef

## Features
- Add, insert, replace and delete lines
- Print with line numbers
- Find a word and substitute a word
- Save and open files
- Warning before unsaved work is lost

## Data structure
A doubly linked list with one node per line. Insert and delete only change links.

## Compile and run
```
gcc -Wall -Wextra editor.c -o editor
./editor
```
On Windows, run `editor.exe`.

See [HELP.md](HELP.md) for all commands.
