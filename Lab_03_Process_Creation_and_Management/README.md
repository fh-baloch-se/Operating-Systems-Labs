# Lab 03: Process Creation and Management in C

**Course:** Operating Systems | **Language:** C | **Environment:** Ubuntu Linux, GCC, nano

## Objective
To understand how processes are created and managed in Linux using C system calls, and to observe zombie and orphan processes. Each program was compiled with `gcc file.c` and run with `./a.out`.

## Key terms
| Term | Meaning |
|------|---------|
| `fork()` | Creates a new child process that is a copy of the parent. Returns 0 in the child, the child's PID in the parent, and -1 if it fails. |
| `exec` / `execlp()` | Replaces the program of the current process with a new program. The code after a successful exec never runs. |
| `wait()` | Makes the parent wait until a child finishes, and lets the system clean up the finished child. |
| `exit()` | Ends the current process. |
| Zombie process | A child that has finished, but its parent has not called `wait()` yet. It shows as `Z` in `ps`. |
| Orphan process | A child that is still running after its parent has ended. It is adopted by a system process. |

## How to compile and run
Run from inside the `src` folder (`fork_exec.c` reads `lab3.txt` from the current folder).
```bash
cd src
gcc fork_basic.c -o fork_basic && ./fork_basic
```
Use the same two commands for the other programs. For the zombie and orphan demos, open a second terminal while the program is sleeping and run:
```bash
ps -o pid,ppid,stat,rss,comm -C fork_zombie
```
(Replace `fork_zombie` with the executable name you used.)

---

## Demo 1: Creating a child process (`fork_basic.c`)

**Purpose:** To create a child process with `fork()` and see both processes run.

**How it works:** `fork()` returns 0 in the child and the child's PID in the parent. An `if / else if / else` checks this value, so the child block and the parent block each print their own PID.

Source: [`src/fork_basic.c`](src/fork_basic.c)

![fork_basic.c code](screenshots/01_fork_basic_code.png)

![fork_basic.c output](screenshots/01_fork_basic_output.png)

**Observation:**
- The program was run four times and the PIDs change on every run.
- In every run the child's PPID is equal to the parent's PID (for example, child 14091 has PPID 14090).
- The order of the output changes between runs because parent and child run independently (no `wait()` is used).

---

## Demo 2: Zombie process (`fork_zombie.c`)

**Purpose:** To create a zombie process.

**How it works:** The child calls `exit(0)` immediately. The parent sleeps for 15 seconds and never calls `wait()`, so the finished child stays in the process table as a zombie. While the parent sleeps, this was run in a second terminal: `ps -o pid,ppid,stat,rss,comm -C a.out`

Source: [`src/fork_zombie.c`](src/fork_zombie.c)

![fork_zombie.c code](screenshots/02_fork_zombie_code.png)

![fork_zombie.c output](screenshots/02_fork_zombie_output.png)

**Observation:**
- `ps` shows the child (PID 18986) with STAT `Z+`, which means zombie, and RSS 0. Its PPID 18985 is the parent.
- The parent (PID 18985) shows STAT `S+` because it is sleeping.
- After the parent finished, the second `ps` shows nothing, so the zombie was removed.

---

## Demo 3: Orphan process (`fork_orphan.c`)

**Purpose:** To create an orphan process.

**How it works:** The parent prints its message and exits immediately. The child sleeps for 12 seconds, so it is still running after its parent has ended. The child prints its PPID before and after sleeping.

Source: [`src/fork_orphan.c`](src/fork_orphan.c)

![fork_orphan.c code](screenshots/03_fork_orphan_code.png)

![fork_orphan.c output](screenshots/03_fork_orphan_output.png)

**Observation:**
- At the start, the child's PPID was 24067, which is its parent.
- After the parent exited, the child's PPID changed to 6123, so the child was adopted by a system process.
- `ps` shows PID 24068 with PPID 6123 and STAT `S`. After the child finished, `ps` shows nothing.
- The shell prompt came back before the child finished, which shows the parent had already ended.

---

## Demo 4: Parent waiting for the child (`fork_wait.c`)

**Purpose:** To use `wait()` so the parent waits until the child finishes.

**How it works:** The child sleeps for 5 seconds and then exits. The parent calls `wait(NULL)`, which blocks until the child terminates (`NULL` means the exit status is ignored). Because the parent waits, the child is cleaned up and no zombie is created.

Source: [`src/fork_wait.c`](src/fork_wait.c)

![fork_wait.c code](screenshots/04_fork_wait_code.png)

![fork_wait.c output](screenshots/04_fork_wait_output.png)

**Observation:**
- The parent's "waiting for child" message comes first. Its last message appears only after the child has finished.
- While running, `ps` shows the parent (PID 25925) and the child (PID 25927, PPID 25925), both with STAT `S+` (sleeping).
- After both ended, `ps` shows nothing, so no zombie was created.

---

## Demo 5: Code duplication after fork() (`fork_dup_1.c`)

**Purpose:** To show that `fork()` duplicates the process, so the code after it runs in both parent and child.

**How it works:** There is no `if / else` after `fork()`. The single `printf()` line runs once in the parent and once in the child, so "Hello" is printed twice.

Source: [`src/fork_dup_1.c`](src/fork_dup_1.c)

![fork_dup_1.c code](screenshots/05_fork_dup_code.png)

![fork_dup_1.c output](screenshots/05_fork_dup_output.png)

**Observation:**
- Two lines are printed: one by the child (PID 30169, PPID 30168) and one by the parent (PID 30168).
- The child's PPID (30168) is equal to the parent's PID.
- The parent's PPID (17259) is the shell that started the program.

---

## Demo 6: Running a program with exec (`fork_exec.c`)

**Purpose:** To replace the child's program with another program using `execlp()`.

**How it works:** The child calls `execlp("cat", "cat", "lab3.txt", NULL)`. The arguments are: the program to run, the program name (`argv[0]`), the file to read, and `NULL` to mark the end. After a successful exec, the child becomes the `cat` program, so the lines after `execlp()` do not run (they run only if exec fails). The parent calls `wait()` until `cat` finishes.

Source: [`src/fork_exec.c`](src/fork_exec.c)

![fork_exec.c code](screenshots/06_fork_exec_code.png)

![fork_exec.c output](screenshots/06_fork_exec_output.png)

**Observation:**
- The child (PID 6833) printed its message, then `cat` printed the four lines of `lab3.txt`.
- The lines of `lab3.txt` are printed by `cat`, not by the C program.
- The parent (PID 6832) printed its last message at the end because it waited for the child.

---

## Conclusion
- `fork()` creates a child process. Its return value tells the program whether it is running in the parent or the child.
- `wait()` lets the parent wait for the child and prevents a zombie process.
- `exec` (`execlp`) replaces the child's program with a new one. It is used together with `fork()` to run other programs.
- A zombie process is a finished child whose parent did not call `wait()`. It shows STAT `Z` in `ps`.
- An orphan process is a child whose parent ended first. Its PPID changes because a system process adopts it.

## Full report
The complete lab report (PDF) is in the [`report`](report/) folder.

[Back to all labs](../README.md)
