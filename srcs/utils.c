/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srichard <srichard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/25 17:15:08 by srichard          #+#    #+#             */
/*   Updated: 2026/03/14 15:24:56 by srichard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

void	free_map(t_game *game)
{
	int	i;

	if (!game-> map.grid)
		return ;
	i = 0;
	while (i < game->map.rows)
	{
		if (game->map.grid[i] != NULL)
			free(game->map.grid[i]);
		i++;
	}
	free(game->map.grid);
	game->map.grid = NULL;
}

void	free_images(t_game *game)
{
	if (game->wall.img_ptr)
		mlx_destroy_image(game->mlx_ptr, game->wall.img_ptr);
	if (game->floor.img_ptr)
		mlx_destroy_image(game->mlx_ptr, game->floor.img_ptr);
	if (game->collect.img_ptr)
		mlx_destroy_image(game->mlx_ptr, game->collect.img_ptr);
	if (game->player.img_ptr)
		mlx_destroy_image(game->mlx_ptr, game->player.img_ptr);
	if (game->exit.img_ptr)
		mlx_destroy_image(game->mlx_ptr, game->exit.img_ptr);
}

void	error_exit(char *msg, t_game *game)
{
	ft_printf("Error\n%s\n", msg);
	close_game(game);
	exit(1);
}

int	close_game(t_game *game)
{
	free_images(game);
	free_map(game);
	if (game->win_ptr)
		mlx_destroy_window(game->mlx_ptr, game->win_ptr);
	if (game->mlx_ptr)
	{
		mlx_destroy_display(game->mlx_ptr);
		free(game->mlx_ptr);
	}
	exit(0);
	return (0);
}
