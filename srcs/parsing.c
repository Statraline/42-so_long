/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srichard <srichard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/25 16:32:32 by srichard          #+#    #+#             */
/*   Updated: 2026/03/14 15:23:15 by srichard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

static int	get_map_height(char *file)
{
	int		fd;
	int		lines;
	char	*line;

	lines = 0;
	fd = open(file, O_RDONLY);
	if (fd < 0)
		return (0);
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		free(line);
		lines++;
	}
	close(fd);
	return (lines);
}

static void	remove_newline(char *line)
{
	int		i;

	i = 0;
	while (line[i])
	{
		if (line[i] == '\n')
		{
			line[i] = '\0';
			return ;
		}
		i++;
	}
}

static void	fill_grid(int fd, t_game *game)
{
	char	*line;
	int		i;

	i = 0;
	while (i < game->map.rows)
	{
		line = get_next_line(fd);
		if (!line)
			error_exit("Reading map failed", game);
		remove_newline(line);
		game->map.grid[i] = line;
		i++;
	}
	line = get_next_line(fd);
	if (line)
		free(line);
}

void	parse_map(char *file, t_game *game)
{
	int	fd;

	game->map.rows = get_map_height(file);
	if (game->map.rows == 0)
		error_exit("Map is empty or not found", game);
	game->map.grid = ft_calloc((game->map.rows + 1), sizeof(char *));
	if (!game->map.grid)
		error_exit("Memory allocation failed", game);
	fd = open(file, O_RDONLY);
	if (fd < 0)
		error_exit("Could not open map file", game);
	fill_grid(fd, game);
	close(fd);
	game->map.cols = ft_strlen(game->map.grid[0]);
}
