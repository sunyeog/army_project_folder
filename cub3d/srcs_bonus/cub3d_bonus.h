/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sunhnoh <sunhnoh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/12 12:15:18 by jeonhan           #+#    #+#             */
/*   Updated: 2026/11/30 16:28:33 by sunhnoh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_BONUS_H
# define CUB3D_BONUS_H

// 1. System Calls & File I/O
# include <fcntl.h>	  // open
# include <unistd.h>	  // close, read, write
# include <sys/stat.h> // open flags (O_RDONLY, etc.)

// 2. Standard Library & Error Handling
# include <stdlib.h>	  // Dynamic memory allocation (malloc, free, exit)
# include <stdio.h>	  // Standard I/O (printf)
# include <errno.h>	  // Global error numbers for system calls
# include <string.h>	  // Error description string utilities (strerror)
# include <sys/time.h> // Execution time measurement (gettimeofday)

// 3. Core & Graphics Libraries (libft, math, mlx)
# include "libft.h"		// Libft
# include <math.h>		// Vector & Ray-tracing geometry calculations
# include <mlx.h>		// MiniLibX core functions
# include <X11/X.h>		// X11 Window/Event masks & modes
# include <X11/keysym.h> // X11 Keyboard keycodes (X11/keysymdef.h matching)

// 4. Custom Projects Headers & Prototypes
# include "cub3d_defines_bonus.h"
# include "validate_arg/validate_arg_bonus.h"
# include "util/util_bonus.h"
# include "render/render_bonus.h"
# include "parsing/parsing_bonus.h"

#endif