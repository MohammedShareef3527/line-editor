# Line Editor Help

Each command is typed at the `>` prompt.

| Command | What it does | Usage example |
|---|---|---|
| `a` | Add lines at the end; finish with a single `.` | `a` then `Hello` then `.` |
| `i N` | Insert a line before line N | `i 1` then type `Title` |
| `r N` | Replace line N | `r 2` then type `New text` |
| `d N` | Delete line N | `d 3` |
| `p` | Print all lines with numbers | `p` |
| `f WORD` | Show lines containing WORD | `f Hello` |
| `s N OLD NEW` | Change the first OLD to NEW on line N (single words) | `s 1 Hello Hi` |
| `w FILE` | Save to a file | `w notes.txt` |
| `o FILE` | Open a file (save current changes first) | `o notes.txt` |
| `h` | Show help | `h` |
| `q` / `q!` | Quit / quit without saving | `q` |
