*This project has been created as part of the 42 curriculum by vicarauj.*

# get_next_line

## Description

**get_next_line** is a C function that returns one line at a time from a file descriptor. Each call to `get_next_line(fd)` returns the next line read from `fd`, including the terminating `\n` (except for the last line of a file that doesn't end with one). When there is nothing left to read, or when an error occurs, it returns `NULL`.

The goal of the project is to learn about **static variables** (state that survives between function calls), **file descriptors**, the `read()` system call, and careful **dynamic memory management** (no leaks, no double frees).

Allowed functions: `read`, `malloc`, `free`. Forbidden: `libft`, `lseek`, global variables.

### Files

| File | Content |
|------|---------|
| `get_next_line.c` / `get_next_line.h` | Main function and helpers |
| `get_next_line_utils.c` | `ft_strlen`, `ft_strchr`, `ft_strjoin` |
| `get_next_line_bonus.c` / `.h` | Bonus: multiple file descriptors at once |
| `get_next_line_utils_bonus.c` | Helpers for the bonus part |

## Instructions

### Compilation

The files must be compiled together with `-D BUFFER_SIZE=n`, which sets the number of bytes read per `read()` call. If the flag is omitted, `BUFFER_SIZE` defaults to `42`.

```bash
# Mandatory part
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl

# Bonus part
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main_bonus.c -o gnl_bonus
```

(`main.c` is your own test program, it is not part of the project.)

### Usage

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("test.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

The caller is responsible for freeing every returned line. `get_next_line` also works on the standard input (`fd = 0`).

### Testing

```bash
# Several buffer sizes
for b in 1 3 42 9999 10000000; do
	cc -Wall -Wextra -Werror -D BUFFER_SIZE=$b get_next_line.c get_next_line_utils.c main.c -o gnl
	./gnl test.txt
done

# Memory leaks and invalid accesses
valgrind --leak-check=full ./gnl test.txt

# Norm
norminette get_next_line*.c get_next_line*.h
```

Cases worth testing: empty file, file with only `\n`, last line without `\n`, one very long line, invalid fd (`-1`), `BUFFER_SIZE` of `1`, `9999` and `10000000`, and reading from `stdin`. The project was also checked with [francinette](https://github.com/xicodomingues/francinette).

## Algorithm

The function keeps what it has already read but not yet returned in a **static string, the `stash`**, which survives between calls. Each call does three steps:

1. **Read** (`ft_read_file`): while the `stash` doesn't contain a `\n`, read `BUFFER_SIZE` bytes into a heap-allocated buffer, add a `'\0'`, and append it to the `stash` with `ft_strjoin`. The loop stops as soon as a `\n` shows up (so we never read more than needed) or when `read()` returns `0` (end of file).
2. **Extract** (`ft_get_line`): copy the `stash` from the beginning up to and including the first `\n` (or up to the end, if there is none) into a newly allocated string. This is the line that is returned. It does not modify the `stash`.
3. **Update** (`ft_update_stash`): replace the `stash` with whatever comes after that `\n`. If nothing is left, the `stash` is freed and set to `NULL`.

### Why this design

- **A static `stash` is the only way to remember state between calls** without global variables. Anything read past the `\n` (a `read()` returns up to `BUFFER_SIZE` bytes, not one line) is kept there for the next call.
- **Reading only until the first `\n`** follows the subject's advice of reading as little as possible, and avoids loading a whole file in memory.
- **Any `BUFFER_SIZE` works.** With `1` the loop simply runs once per byte. With `10000000` the buffer is on the heap (`malloc`), not on the stack, so there is no stack overflow, and the loop still stops at the first `\n`.
- **Errors and end of file are handled separately.** If `read()` returns `-1`, the `stash` is freed and `NULL` is returned. If it returns `0`, whatever is left in the `stash` (a last line without `\n`) is still returned, and the next call returns `NULL`.
- **Memory safety.** Every `malloc` is checked. The temporary buffer is freed on every call, and the `stash` is freed as soon as it's empty or when an error happens. This was verified with `valgrind`.

### Trade-off

`ft_strjoin` allocates a new string and copies the old `stash` each time a block is added. For a normal file this is negligible, but for an extremely long line read with a very small `BUFFER_SIZE`, the total copying grows roughly quadratically with the line length. For this project that simplicity was preferred over a more complex structure (such as a linked list of chunks).

### Bonus

The bonus uses **a single static variable**, an array `static char *stash[MAX_FD]` indexed by the file descriptor (`MAX_FD` is `1024`). Each fd has its own `stash`, so calls can alternate between fds (3, then 4, then 3...) without mixing their reading state. An fd that is negative or `>= MAX_FD` returns `NULL`.

## Resources

### References

- [`read(2)` – Linux manual page](https://man7.org/linux/man-pages/man2/read.2.html)
- [`malloc(3)` / `free(3)` – Linux manual page](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [Static variable – Wikipedia](https://en.wikipedia.org/wiki/Static_variable)
- [File descriptor – Wikipedia](https://en.wikipedia.org/wiki/File_descriptor)
- [Valgrind User Manual](https://valgrind.org/docs/manual/manual.html)
- [Norminette – 42School](https://github.com/42School/norminette)
- [francinette – 42 project tester](https://github.com/xicodomingues/francinette)
- Peer discussions during the 42 curriculum.

### Use of AI

AI (Claude, by Anthropic) was used as a support tool, not to write the project from scratch. The algorithm and the first version of the code were written by me. AI was used for:

- **Code review:** pointing out bugs in my drafts (wrong return type, wrong `ft_strjoin` / `free` order, a double free in `ft_read_file`, missing handling of `read()` returning `-1`, mismatched prototypes in the header), which I then fixed.
- **Explaining concepts:** static variables, the difference between `read()` returning `0` and `-1`, and why a shared `stash` breaks with multiple file descriptors (which led to the bonus design).
- **Norm and formatting:** finding Norminette errors (tabs, declarations with assignment, header indentation, 25-line limit). `ft_update_stash` was shortened with AI suggestions to fit the Norm.
- **Bonus headers:** fixing the include guard and `#include` in the `_bonus` files.
- **Testing:** generating test programs (`main.c`, `main_bonus.c`), test files for the edge cases above, and valgrind / `BUFFER_SIZE` test loops.
- **Tooling and documentation:** troubleshooting the francinette installation, and drafting this README, which I reviewed and adapted.

I can explain every part of the code and the algorithm above.
