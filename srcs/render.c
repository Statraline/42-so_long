/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srichard <srichard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 13:57:25 by srichard          #+#    #+#             */
/*   Updated: 2026/02/06 17:24:40 by srichard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

static void	load_img(t_game *game, t_img *img, char *path)
{
	img->width = 0;
	img->height = 0;
	img->img_ptr = mlx_xpm_file_to_image(game->mlx_ptr, path,
			&img->width, &img->height);
	if (!img->img_ptr)
		error_exit("Failed to load texture (check path)", game);
}

void	load_textures(t_game *game)
{
	load_img(game, &game->wall, "textures/wall.xpm");
	load_img(game, &game->floor, "textures/floor.xpm");
	load_img(game, &game->collect, "textures/collect.xpm");
	load_img(game, &game->player, "textures/player.xpm");
	load_img(game, &game->exit, "textures/exit.xpm");
}

void	put_img_to_window(t_game *game, t_img img, int x, int y)
{
	mlx_put_image_to_window(game->mlx_ptr, game->win_ptr, img.img_ptr,
		x * TILE_SIZE, y * TILE_SIZE);
}

void	render_map(t_game *game)
{
	int		y;
	int		x;
	char	c;

	y = 0;
	while (y < game->map.rows)
	{
		x = 0;
		while (x < game->map.cols)
		{
			c = game->map.grid[y][x];
			put_img_to_window(game, game->floor, x, y);
			if (c == '1')
				put_img_to_window(game, game->wall, x, y);
			else if (c == 'P')
				put_img_to_window(game, game->player, x, y);
			else if (c == 'C')
				put_img_to_window(game, game->collect, x, y);
			else if (c == 'E')
				put_img_to_window(game, game->exit, x, y);
			x++;
		}
		y++;
	}
}
