#define _GNU_SOURCE
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <errno.h>

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 42
#endif

int	main(int ac, char **av)
{
	char buf[BUFFER_SIZE];
	char *res = NULL;
	char *tmp;
	char *p;
	size_t total = 0;
	size_t len;
	size_t i;
	ssize_t r;
	
}