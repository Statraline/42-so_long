/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srichard <srichard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/25 14:35:07 by srichard          #+#    #+#             */
/*   Updated: 2026/02/06 16:39:19 by srichard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "../minilibx-linux/mlx.h"
# include "../Libft/libft.h"
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>

# define KEY_ESC 65307
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100

# define TILE_SIZE 64
/*Structures*/
/*1. Structure pour image/texture*/
typedef struct s_img
{
	void	*img_ptr;
	int		width;
	int		height;
}		t_img;

/*2. Structure pour la map*/
typedef struct s_map
{
	char	**grid;
	int		rows;
	int		cols;
	int		c_count;
	int		e_count;
	int		p_count;
}		t_map;

/*3. Structure principale du jeu*/
typedef struct s_game
{
	void	*mlx_ptr;
	void	*win_ptr;
	int		moves;
	t_map	map;
	int		p_x;
	int		p_y;
	t_img	wall;
	t_img	floor;
	t_img	collect;
	t_img	player;
	t_img	exit;
}		t_game;

/*Protypes*/
//Initialisation et parsing
void	init_game(t_game *game);
void	parse_map(char *file, t_game *game);
void	check_map_validity(t_game *game);
void	check_path(t_game *game);

//Graphique et rendu
void	load_textures(t_game *game);
void	render_map(t_game *game);
void	put_img_to_window(t_game *game, t_img img, int x, int y);
int		render_frame(t_game *game);

//Gameplay
int		handle_keypress(int keysym, t_game *game);
void	move_player(t_game *game, int x, int y);
int		close_game(t_game *game);

//Utils
void	error_exit(char *msg, t_game *game);
void	free_all(t_game *game);

#endif
