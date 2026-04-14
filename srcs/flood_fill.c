/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srichard <srichard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 13:53:52 by srichard          #+#    #+#             */
/*   Updated: 2026/03/14 15:08:07 by srichard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

static void	flood_fill(char **tab, int x, int y, t_game *game)
{
	if (x < 0 || x >= game->map.cols || y < 0 || y >= game->map.rows)
		return ;
	if (tab[y][x] == '1' || tab[y][x] == 'F')
		return ;
	if (tab[y][x] == 'E')
	{
		tab[y][x] = 'F';
		return ;
	}
	tab[y][x] = 'F';
	flood_fill(tab, x + 1, y, game);
	flood_fill(tab, x - 1, y, game);
	flood_fill(tab, x, y + 1, game);
	flood_fill(tab, x, y - 1, game);
}

static void	free_map_copy(char **tab, int rows)
{
	int	i;

	i = 0;
	while (i < rows)
	{
		free(tab[i]);
		i++;
	}
	free(tab);
}

static char	**make_map_copy(t_game *game)
{
	char	**copy;
	int		i;

	copy = malloc(sizeof(char *) * (game->map.rows + 1));
	if (!copy)
		return (NULL);
	i = 0;
	while (i < game->map.rows)
	{
		copy[i] = ft_strdup(game->map.grid[i]);
		if (!copy[i])
		{
			free_map_copy(copy, i);
			return (NULL);
		}
		i++;
	}
	copy[i] = NULL;
	return (copy);
}

void	check_path(t_game *game)
{
	char	**temp_map;
	int		i;
	int		j;

	temp_map = make_map_copy(game);
	if (!temp_map)
		error_exit("Malloc failed during map copy", game);
	flood_fill(temp_map, game->p_x, game->p_y, game);
	i = 0;
	while (i < game->map.rows)
	{
		j = 0;
		while (j < game-> map.cols)
		{
			if (temp_map[i][j] == 'C' || temp_map[i][j] == 'E')
			{
				free_map_copy(temp_map, game->map.rows);
				error_exit("Map invalid : No valid path ", game);
			}
			j++;
		}
		i++;
	}
	free_map_copy(temp_map, game->map.rows);
}
