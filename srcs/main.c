/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srichard <srichard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/25 16:11:53 by srichard          #+#    #+#             */
/*   Updated: 2026/02/06 17:23:15 by srichard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

int	check_ber(char *file)
{
	size_t	len;

	len = ft_strlen(file);
	if (len < 4)
		return (0);
	if (ft_strncmp(file + len - 4, ".ber", 4) != 0)
		return (0);
	return (1);
}

void	init_game(t_game *game)
{
	game->mlx_ptr = NULL;
	game->win_ptr = NULL;
	game->map.grid = NULL;
	game->map.c_count = 0;
	game->map.e_count = 0;
	game->map.p_count = 0;
	game->moves = 0;
	game->wall.img_ptr = NULL;
	game->floor.img_ptr = NULL;
	game->collect.img_ptr = NULL;
	game->player.img_ptr = NULL;
	game->exit.img_ptr = NULL;
}

static void	init_graphics(t_game *game)
{
	game->mlx_ptr = mlx_init();
	if (!game->mlx_ptr)
		error_exit("MLX init failed", game);
	game->win_ptr = mlx_new_window(game->mlx_ptr, game->map.cols * TILE_SIZE,
			game->map.rows * TILE_SIZE, "So Long");
	if (!game->win_ptr)
		error_exit("Window init fail", game);
	load_textures(game);
	render_map(game);
}

int	main(int argc, char **argv)
{
	t_game	game;

	if (argc != 2)
	{
		ft_printf("Error\nUsage: ./solong maps/map.ber\n");
		return (1);
	}
	if (!check_ber(argv[1]))
	{
		ft_printf("Error\nMap file must contain .ber extension\n");
		return (1);
	}
	init_game(&game);
	parse_map(argv[1], &game);
	check_map_validity(&game);
	init_graphics(&game);
	mlx_hook(game.win_ptr, 2, 1L << 0, handle_keypress, &game);
	mlx_hook(game.win_ptr, 17, 0, close_game, &game);
	mlx_loop(game.mlx_ptr);
	return (0);
}
