
*This project has been created as part of the 42 curriculum by ankadava.*

# get_next_line

## Description

`get_next_line` is a C function that returns one line at a time from a file descriptor.

```c
char *get_next_line(int fd);
```

Repeated calls read a file (or standard input) line by line. Each returned line includes its terminating `\n`, except when the last line of the file has none. When there is nothing left to read, or an error occurs, the function returns `NULL`.

The project teaches static variables, dynamic memory management (no leaks, no double frees), and reading from a file descriptor with `read()` using a configurable buffer size.

**Allowed functions:** `read`, `malloc`, `free`. No libft, no `lseek`, no global variables.

**Files:**

| Part | Files |
|------|-------|
| Mandatory | `get_next_line.c`, `get_next_line_utils.c`, `get_next_line.h` |
| Bonus | `get_next_line_bonus.c`, `get_next_line_utils_bonus.c`, `get_next_line_bonus.h` |

The bonus version handles several file descriptors at the same time, using a single static variable.

## Instructions

Compile with a buffer size of your choice (a default is defined in the header, so the flag is optional):

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

Bonus:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c
```

`main.c` is your own test program (not part of the submission). A minimal usage example:

```c
int     fd = open("file.txt", O_RDONLY);
char    *line;

while ((line = get_next_line(fd)))
{
    printf("%s", line);
    free(line);
}
close(fd);
```

The caller owns every returned line and must `free` it.

## Algorithm

The function keeps the bytes it has read but not yet returned in a **static pointer** (`saved`). Because a static variable keeps its value between calls, leftover data from one call is available to the next, which is needed because `read()` does not stop at line boundaries.

Each call does three steps:

1. **`read_save`**: while `saved` does not contain a `\n`, read `BUFFER_SIZE` bytes into a temporary buffer and append them to `saved` with `ft_strjoin`. Reading stops as soon as a `\n` appears or `read()` returns `0` (end of file), so the file is never read further than needed.
2. **`get_line`**: copy `saved` from the start up to and including the first `\n` (or to the end if there is none) into a new string, which is the returned line.
3. **`update_saved`**: allocate a new string holding only what follows that `\n`, free the old `saved`, and keep the new one for the next call.

**Why this design:**

- Reading only until the first `\n` follows the subject's advice to read as little as possible, and the result does not depend on `BUFFER_SIZE`: with `1` it simply loops more, and with a very large value it still returns one line per call. The temporary buffer lives on the heap, so a huge `BUFFER_SIZE` does not overflow the stack.
- Keeping leftovers in a string that is rebuilt on each call keeps the code simple and the ownership clear.
- The trade-off is that `ft_strjoin` re-copies `saved` on every read, so a very long line with a tiny `BUFFER_SIZE` costs more copying. For this project's scope this is an acceptable cost for simplicity.

**End of file and errors:**

- `read()` returning `0` ends the loop without discarding `saved`, so a last line without a trailing `\n` is still returned.
- If nothing is left in `saved` at EOF, the function returns `NULL`, which ends the caller's loop.
- `read()` returning `-1`, or any failed `malloc`, frees everything held and leaves the static as `NULL`, so the next call starts clean.

**Bonus (multiple file descriptors):** the single static variable is an array of pointers indexed by file descriptor, `static char *saved[OPEN_MAX]`, so each descriptor has its own leftover string and reading from fd 3, 4, then 3 again does not mix data. The limitation is that descriptors greater than or equal to `OPEN_MAX` are rejected and `NULL` is returned.

## Resources

**References**

- `man 2 read`
- `man 3 malloc` and `man 3 free`
- https://www.geeksforgeeks.org/c/static-variables-in-c/
- https://www.educative.io/answers/read-data-from-a-file-using-read-in-c
- https://www.w3schools.com/c/c_files_read.php
- https://pubs.opengroup.org/onlinepubs/007904875/functions/open.html

**Use of AI**

AI (Claude) was used as a tutor and reviewer, not to write the code. All of the project code was written by me.

- **Understanding the project:** explanations of the subject, the role of static variables, and the edge cases to test (empty file, no trailing newline, different buffer sizes, stdin).
- **Code review:** I submitted my functions for review. The feedback pointed out where bugs were (an infinite loop at end of file, a lost last line, a use after free, a double free, a dangling static pointer, a memory leak on a failed `malloc`) and listed norminette issues. I fixed all of them myself.
- **This README:** drafted with AI assistance from my project description, and checked by me against my code.

No code was copied from AI; I can explain every part of it.