# Lab 01: Linux Commands

**Course:** Operating Systems | **Environment:** Ubuntu Linux (virtual machine), terminal

## Objective
To practice the basic Linux terminal commands for creating, moving, copying, editing and removing files and folders. Every command was run in the `~/oslab1` folder and the result was captured as a screenshot.

## Commands practiced

| # | Command | Purpose |
|---|---------|---------|
| 1 | mkdir (Make Directory) | Creates a new directory (folder) in the Linux file system, so files and projects can be organized in a hierarchy. |
| 2 | cd (Change Directory) | Changes the current working directory, so you can move from one folder to another in the terminal. |
| 3 | pwd (Print Working Directory) | Prints the full absolute path of the current directory, so you always know where you are in the file system. |
| 4 | touch (Create Empty File) | Creates an empty file, or updates the timestamps of an existing file without opening it. |
| 5 | Overwrite a file ( > ) | The `>` operator redirects output into a file and replaces everything that was in it before. |
| 6 | Append to a file ( >> ) | The `>>` operator adds new text at the end of a file and keeps the old content. |
| 7 | cd .. (Parent Directory) | Moves one level up in the directory tree, from a sub-folder back to its parent. |
| 8 | ls (List Directory Contents) | Lists the files and folders inside the current directory. |
| 9 | cp (Copy Files) | Copies a file or directory from one location to another. |
| 10 | mv (Move / Rename Files) | Moves a file to another directory, or renames a file or folder. |
| 11 | rm (Remove Files) | Deletes the given file permanently from the file system. |
| 12 | Dry run flag ( -s ) | The `-s` (simulate) flag lets apt-get show what an install would do, without changing anything on the system. |
| 13 | ls with a folder name | Lists the contents of a specific directory without moving into it first. |

## 1. mkdir (Make Directory)

Creates a new directory (folder) in the Linux file system, so files and projects can be organized in a hierarchy.

```bash
mkdir oslab1
```

![mkdir (Make Directory)](screenshots/01_mkdir.png)

## 2. cd (Change Directory)

Changes the current working directory, so you can move from one folder to another in the terminal.

```bash
cd oslab1
```

![cd (Change Directory)](screenshots/02_cd.png)

## 3. pwd (Print Working Directory)

Prints the full absolute path of the current directory, so you always know where you are in the file system.

```bash
pwd
```

![pwd (Print Working Directory)](screenshots/03_pwd.png)

## 4. touch (Create Empty File)

Creates an empty file, or updates the timestamps of an existing file without opening it.

```bash
touch lab1.txt
ls
```

![touch (Create Empty File)](screenshots/04_touch.png)

## 5. Overwrite a file ( > )

The `>` operator redirects output into a file and replaces everything that was in it before.

```bash
echo "Hello my name is Fida Hussain" > lab1.txt
cat lab1.txt
```

![Overwrite a file ( > )](screenshots/05_overwrite.png)

## 6. Append to a file ( >> )

The `>>` operator adds new text at the end of a file and keeps the old content.

```bash
echo "Welcome To OS Lab" >> lab1.txt
cat lab1.txt
```

![Append to a file ( >> )](screenshots/06_append.png)

## 7. cd .. (Parent Directory)

Moves one level up in the directory tree, from a sub-folder back to its parent.

```bash
pwd
cd ..
pwd
```

![cd .. (Parent Directory)](screenshots/07_cd_parent.png)

## 8. ls (List Directory Contents)

Lists the files and folders inside the current directory.

```bash
cd oslab1
mkdir backup_folder
ls
```

![ls (List Directory Contents)](screenshots/08_ls.png)

## 9. cp (Copy Files)

Copies a file or directory from one location to another.

```bash
cp lab1.txt backup_folder
cd backup_folder
ls
```

![cp (Copy Files)](screenshots/09_cp.png)

## 10. mv (Move / Rename Files)

Moves a file to another directory, or renames a file or folder.

```bash
mv sample.txt backup_folder
ls
```

![mv (Move / Rename Files)](screenshots/10_mv.png)

## 11. rm (Remove Files)

Deletes the given file permanently from the file system.

```bash
rm note.txt
ls
```

![rm (Remove Files)](screenshots/11_rm.png)

## 12. Dry run flag ( -s )

The `-s` (simulate) flag lets apt-get show what an install would do, without changing anything on the system.

```bash
sudo apt-get install -s build-essential
```

![Dry run flag ( -s )](screenshots/12_dry_run.png)

## 13. ls with a folder name

Lists the contents of a specific directory without moving into it first.

```bash
ls backup_folder
```

![ls with a folder name](screenshots/13_inventory.png)

## Full report
The complete lab report (PDF) is in the [`report`](report/) folder.

[Back to all labs](../README.md)
