# Infinite Multiplication

A C program that multiplies two positive integers of any length, beyond the
limits of `int`, `long` or `unsigned long long`.

## Requirements

* Allowed editors: `vi`, `vim`, `emacs`
* Compiled on Ubuntu with `gcc`, using the flags `-Wall -pedantic -Werror -Wextra`
* Code follows the Betty style
* Output is done with `_putchar` only

## Usage

```bash
gcc -Wall -pedantic -Werror -Wextra 0-mul.c _putchar.c -o mul
./mul num1 num2
```

* `num1` and `num2` are given in base 10
* The result is printed followed by a new line
* If the number of arguments is wrong, or either argument contains anything
  other than digits, the program prints `Error` followed by a new line and
  exits with status `98`

## Example

```
$ ./mul 10 98
980
$ ./mul 12a 3
Error
$ echo $?
98
```

Results can be checked with `bc`:

```bash
echo "10 * 98" | bc
```

## How it works

The program does long multiplication, like on paper:

1. Each argument is checked to be a non-empty string of digits.
2. A zeroed buffer of `len(num1) + len(num2)` digits is allocated; the product
   can never be longer than that.
3. Each digit of `num1` is multiplied by each digit of `num2`, and the result
   is added at position `i + j + 1`, carrying into the position on its left.
4. Leading zeros are skipped (keeping a single `0` if the product is zero),
   and the digits are printed with `_putchar`.

## Files

| File | Description |
| --- | --- |
| `0-mul.c` | The program: argument checks, multiplication and printing |
| `_putchar.c` | Writes a single character to stdout |
| `holberton.h` | Header with the `_putchar` prototype |

## Author

MrKay12
