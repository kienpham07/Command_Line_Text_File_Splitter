# COP 3540 - Project 6: Command Line Text File Splitter

## Overview

This C program splits a text input file into numbered chunk files by line count. It reads the source file in fixed-size buffer segments (30 bytes at a time) and writes to output files named `1.chunk.txt`, `2.chunk.txt`, etc., each containing up to N lines as specified by the user.

## Compile

Requirement: A C compiler installed on your system (like `gcc`).

```bash
cc project6.c -o splitter
# or
gcc project6.c -o splitter
```

## Usage

```bash
./splitter <input_filename> <max_lines_per_chunk>
```

Example on Window:

```bash
gcc main.c project6.c -o a.exe
.\a.exe tolkien.txt 10
```

Example on Mac/Linux:

```bash
gcc main.c project6.c -o a
./a tolkien.txt 10
```

This produces:

- `1.chunk.txt` (first 10 lines)
- `2.chunk.txt` (next 10 lines)
- ... and so on until EOF.

## Exit codes

- `1` = incorrect number of arguments
- `2` = second argument is not a positive integer
- `3` = failed to open input file
- `4` = failed to create an output chunk file
- `0` = success

## Notes

- The program counts a line on detection of `\n` inside the read buffer.
- If the final chunk has fewer than requested lines, it still writes the partial chunk.
- Output filenames are automatically generated as `<number>.chunk.txt`.

![alt text](image.png)
