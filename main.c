/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sotto <sotto@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 21:20:22 by sotto             #+#    #+#             */
/*   Updated: 2026/12/17 21:55:54 by sotto            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <fcntl.h>
#include "get_next_line.h"

int	main(int argc, char **argv)
{
	int		fd;
	int		i;
	char	*line;

	if (argc > 1)
		fd = open(argv[1], O_RDONLY);
	else
		fd = open("test.txt", O_RDONLY);
	if (fd < 0)
		return (perror("open"), 1);
	i = 1;
	line = get_next_line(fd);
	while (line)
	{
		printf("[%d] %s", i++, line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
