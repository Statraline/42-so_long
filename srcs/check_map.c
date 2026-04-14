/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srichard <srichard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/25 17:21:53 by srichard          #+#    #+#             */
/*   Updated: 2026/02/06 17:21:36 by srichard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

static void	check_walls(t_game *game)
{
	int	i;

	i = 0;
	while (i < game->map.rows)
	{
		if (game->map.grid[i][0] != '1' ||
			game->map.grid[i][game->map.cols - 1] != '1')
			error_exit("Map is not enclosed by walls (sides)", game);
		i++;
	}
	i = 0;
	while (i < game->map.cols)
	{
		if (game->map.grid[0][i] != '1' ||
			game->map.grid[game->map.rows - 1][i] != '1')
			error_exit("Map is not enclosed by walls (top/bottom)", game);
		i++;
	}
}

static void	check_tile(t_game *game, int x, int y)
{
	char	c;

	c = game->map.grid[y][x];
	if (c == 'P')
	{
		game->map.p_count++;
		game->p_x = x;
		game->p_y = y;
	}
	else if (c == 'E')
		game->map.e_count++;
	else if (c == 'C')
		game->map.c_count++;
	else if (c != '1' && c != '0')
		error_exit("Invalid character in map", game);
}

static void	count_elements(t_game *game)
{
	int		x;
	int		y;

	y = 0;
	while (y < game->map.rows)
	{
		x = 0;
		while (x < game->map.cols)
		{
			check_tile(game, x, y);
			x++;
		}
		y++;
	}
}

static void	check_counts(t_game *game)
{
	if (game->map.p_count != 1)
		error_exit("Map must have exactly one player", game);
	if (game->map.e_count != 1)
		error_exit("Map must have exactly one exit", game);
	if (game->map.c_count < 1)
		error_exit("Map must have at least one collectible", game);
}

void	check_map_validity(t_game *game)
{
	int	i;

	i = 0;
	while (i < game->map.rows)
	{
		if ((int)ft_strlen(game->map.grid[i]) != game->map.cols)
			error_exit("Map is not rectangular", game);
		i++;
	}
	check_walls(game);
	count_elements(game);
	check_counts(game);
	check_path(game);
}
