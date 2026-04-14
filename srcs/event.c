/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   event.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srichard <srichard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 14:30:44 by srichard          #+#    #+#             */
/*   Updated: 2026/02/06 17:22:06 by srichard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

static void	update_player_pos(t_game *game, int new_x, int new_y)
{
	game->map.grid[game->p_y][game->p_x] = '0';
	put_img_to_window(game, game->floor, game->p_x, game->p_y);
	game->p_x = new_x;
	game->p_y = new_y;
	game->map.grid[new_y][new_x] = 'P';
	put_img_to_window(game, game->player, new_x, new_y);
	game->moves++;
	ft_printf("Moves: %d\n", game->moves);
}

static void	handle_exit(t_game *game, int new_x, int new_y)
{
	if (game->map.c_count == 0)
	{
		update_player_pos(game, new_x, new_y);
		ft_printf("Congratulations! You won in %d moves! \n", game->moves);
		close_game(game);
	}
	else
		ft_printf("Collect all items before exiting!\n");
}

void	move_player(t_game *game, int new_x, int new_y)
{
	char	next_tile;

	if (new_x < 0 || new_x >= game->map.cols
		||new_y < 0 || new_y >= game->map.rows)
		return ;
	next_tile = game->map.grid[new_y][new_x];
	if (next_tile == '1')
		return ;
	if (next_tile == 'C')
	{
		game->map.c_count--;
		update_player_pos(game, new_x, new_y);
	}
	else if (next_tile == 'E')
		handle_exit(game, new_x, new_y);
	else
		update_player_pos(game, new_x, new_y);
}

int	handle_keypress(int keysym, t_game *game)
{
	ft_printf("Key pressed: %d\n", keysym);
	if (keysym == KEY_ESC)
		close_game(game);
	else if (keysym == KEY_W)
		move_player(game, game->p_x, game->p_y - 1);
	else if (keysym == KEY_S)
		move_player(game, game->p_x, game->p_y + 1);
	else if (keysym == KEY_A)
		move_player(game, game->p_x - 1, game->p_y);
	else if (keysym == KEY_D)
		move_player(game, game->p_x + 1, game->p_y);
	return (0);
}
