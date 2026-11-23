#include <stdlib.h>
#include "holberton.h"

/**
 * print_str - prints a string followed by a new line
 * @s: string to print
 */
void print_str(char *s)
{
	while (*s)
		_putchar(*s++);
	_putchar('\n');
}

/**
 * error_exit - prints Error and exits with status 98
 */
void error_exit(void)
{
	print_str("Error");
	exit(98);
}

/**
 * check_digits - checks that a string is a non-empty string of digits
 * @s: string to check
 *
 * Return: length of the string
 */
int check_digits(char *s)
{
	int len = 0;

	if (!s[0])
		error_exit();
	while (s[len])
	{
		if (s[len] < '0' || s[len] > '9')
			error_exit();
		len++;
	}
	return (len);
}

/**
 * multiply - multiplies two digit strings into a digit buffer
 * @n1: first number
 * @l1: length of n1
 * @n2: second number
 * @l2: length of n2
 * @res: zeroed buffer of l1 + l2 ints receiving the digits
 */
void multiply(char *n1, int l1, char *n2, int l2, int *res)
{
	int i, j, carry, sum;

	for (i = l1 - 1; i >= 0; i--)
	{
		carry = 0;
		for (j = l2 - 1; j >= 0; j--)
		{
			sum = (n1[i] - '0') * (n2[j] - '0') + res[i + j + 1] + carry;
			res[i + j + 1] = sum % 10;
			carry = sum / 10;
		}
		res[i] += carry;
	}
}

/**
 * main - multiplies two positive numbers
 * @argc: argument count
 * @argv: argument vector
 *
 * Return: 0 on success, exits with 98 on error
 */
int main(int argc, char *argv[])
{
	int l1, l2, i, total;
	int *res;

	if (argc != 3)
		error_exit();
	l1 = check_digits(argv[1]);
	l2 = check_digits(argv[2]);
	total = l1 + l2;
	res = calloc(total, sizeof(int));
	if (!res)
		error_exit();
	multiply(argv[1], l1, argv[2], l2, res);
	i = 0;
	while (i < total - 1 && res[i] == 0)
		i++;
	for (; i < total; i++)
		_putchar(res[i] + '0');
	_putchar('\n');
	free(res);
	return (0);
}
