/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 15:49:01 by tstelken          #+#    #+#             */
/*   Updated: 2026/04/15 15:52:10 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

//check if alle textures da sin, check ob f und c da sind
// jump \n und ' ' for map
// baue ein char** aus map
// flood fill. kein 0 oder player darf ' ' oder '\n' oder '\0' bruehen (keine offene karte)