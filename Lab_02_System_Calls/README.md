# Lab 02: System Calls (open, read, write, lseek, close)

**Course:** Operating Systems | **Language:** C (POSIX system calls) | **Environment:** Ubuntu Linux, GCC, nano

## Objective
A program cannot use the disk, keyboard or screen directly. It asks the kernel through system calls. In this lab I wrote four C programs that use these calls directly (no `fopen` or `fgets`):

- write data to the screen with `write()`
- read keyboard input with `read()` and print it back with `write()`
- move the file offset with `lseek()` using `SEEK_SET`, `SEEK_CUR` and `SEEK_END`
- combine `open()`, `lseek()`, `read()`, `write()` and `close()` to copy a chosen line from one file to another
- check every system call with `perror()`

## File descriptors used
| fd | Name | Used for |
|----|------|----------|
| 0 | stdin | Reading from the keyboard |
| 1 | stdout | Writing to the screen |
| 2 | stderr | Error messages (`perror`) |

## How to compile and run
Run the programs from inside the `src` folder, because they open `lab2.txt`, `source.txt` and `target.txt` by name.
```bash
cd src
gcc w.c -o w && ./w
gcc rw.c -o rw && ./rw
gcc lseek.c -o lseek && ./lseek
gcc all_sys.c -o all_sys && ./all_sys
```
`all_sys.c` opens `target.txt` with `O_APPEND` and without `O_CREAT`, so `target.txt` must already exist (it is included). Each run appends one more line to it.

---

## Task 1: write() in `w.c`
**Aim:** print a message with `write()` and check how many bytes were written.

`write(1, buf, 29)` sends 29 bytes (28 characters plus the newline) to the screen. The returned value is printed to confirm it.

![w.c code](screenshots/01_w_code.png)

![w.c output](screenshots/02_w_output.png)

**Output:** the message appears, then `actual bytes writen: 29`, so all 29 bytes were written.

---

## Task 2: read() and write() with the keyboard in `rw.c`
**Aim:** read text typed by the user with `read()` from fd 0 and show it with `write()` on fd 1.

`read(0, b, 30)` waits for input and reads at most 30 bytes, including the Enter key. Only the `r` bytes that were really read are written back, so no garbage from the buffer is printed.

![rw.c code](screenshots/03_rw_code.png)

![rw.c output](screenshots/04_rw_output.png)

**Output:** I typed `Welcome To OS lab2.` (19 characters plus Enter), and the program printed it back with `total len is :20`.

---

## Task 3: lseek() in `lseek.c`
**Aim:** test all three reference points of `lseek()`.

The input file `lab2.txt` is built so the skipped parts are digits and the read parts are letters: `0123456789ABCDEFGHIJ12345KLMNOPQRST54321UVWXYZ` (47 bytes with the newline).

| Step | Call | Offset before | New offset | Bytes read | Offset after |
|------|------|---------------|------------|------------|--------------|
| 1 | `lseek(fd, 10, SEEK_SET)` | 0 | 10 | `ABCDEFGHIJ` | 20 |
| 2 | `lseek(fd, 5, SEEK_CUR)` | 20 | 25 | `KLMNOPQRST` | 35 |
| 3 | `lseek(fd, -7, SEEK_END)` | 47 (end) | 40 | `UVWXYZ` and newline | 47 |

![lseek.c code, part 1](screenshots/05_lseek_code_part1.png)

![lseek.c code, part 2](screenshots/06_lseek_code_part2.png)

![lseek.c output](screenshots/07_lseek_output.png)

**Output:** `ABCDEFGHIJKLMNOPQRSTUVWXYZ`. All digits are missing, which proves `lseek()` skipped exactly the bytes intended in all three modes.

---

## Task 4: combined program `all_sys.c`
**Aim:** open a source file, skip its first line with `lseek()`, read the second line, and append it to a target file.

1. Open `source.txt` with `O_RDONLY`.
2. `lseek(fd, 28, SEEK_SET)` skips the first line (27 characters plus newline).
3. `read(fd, buf, 34)` reads the second line.
4. Open `target.txt` with `O_WRONLY | O_APPEND`.
5. `write()` the bytes, then write one newline.
6. Print the counts and close both files with `close()`.

`O_APPEND` makes every write go to the end of the file, so the old line in `target.txt` is kept. Every error path also closes the files that are already open.

![all_sys.c code, part 1](screenshots/08_all_sys_code_part1.png)

![all_sys.c code, part 2](screenshots/09_all_sys_code_part2.png)

![all_sys.c output](screenshots/10_all_sys_output.png)

**Output:** `lseek position is : 28`, `bytes write in target.txt file :34`, `all done...`. After the run, `target.txt` shows the old line first and the copied line below it.

---

## Summary
| Program | System calls | Input | Result |
|---------|--------------|-------|--------|
| `w.c` | write | String inside the program | Message printed, returned 29 bytes |
| `rw.c` | read, write | Keyboard (fd 0) | Typed text echoed back, 20 bytes |
| `lseek.c` | open, lseek, read, write | `lab2.txt` (47 bytes) | `ABCDEFGHIJKLMNOPQRSTUVWXYZ` |
| `all_sys.c` | open, lseek, read, write, close | `source.txt` and `target.txt` | Second line of source appended to target (34 bytes) |

## What I learned
- `read()` and `write()` return the number of bytes processed, which is useful for checking results.
- `lseek()` moves the file offset from the start, the current position or the end.
- Always check the return value of every system call, print errors with `perror()`, write only the bytes that were read, and close every file descriptor.

## Full report
The complete lab report (PDF) is in the [`report`](report/) folder. `all_sys.c` is also shown in one picture in [`screenshots/11_all_sys_code_full.png`](screenshots/11_all_sys_code_full.png).

[Back to all labs](../README.md)
