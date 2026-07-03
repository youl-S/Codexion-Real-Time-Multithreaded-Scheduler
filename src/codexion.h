/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ysimonne <ysimonne@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 18:10:21 by ysimonne          #+#    #+#             */
/*   Updated: 2026/03/05 11:44:13 by ysimonne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>
#include <string.h>

typedef struct s_coder	t_coder;

typedef struct s_data
{
	long			starting_time;
	int				time_to_debug;
	int				time_to_burnout;
	int				time_to_compile;
	int				time_to_refactor;
	int				number_of_coders;
	int				compiles_required;
	int				dongle_cooldown;
	int				stop;
	int				is_edf;
	pthread_mutex_t	stop_mutex;
	pthread_mutex_t	print_mutex;
}	t_data;

typedef struct s_dongle
{
	int				available;
	int				queue_size;
	long			last_usage;
	pthread_mutex_t	dongle_mutex;
	pthread_cond_t	cond;
	t_coder			*queue[2];
	t_data			*data;
}	t_dongle;

typedef struct s_coder
{
	int				id;
	pthread_t		thread;
	t_dongle		*right_dongle;
	t_dongle		*left_dongle;
	t_data			*data;
	long			last_compile;
	int				number_of_compiles;

	pthread_mutex_t	coder_mutex;
}	t_coder;

enum	e_args
{
	NUMBER_OF_CODERS,
	TIME_TO_BURNOUT,
	TIME_TO_COMPILE,
	TIME_TO_DEBUG,
	TIME_TO_REFACTOR,
	COMPILES_REQUIRED,
	DONGLE_COOLDOWN,
	IS_EDF
};

/*arguments_check_and_parsing.c*/
int			check_args(int argc, char**argv);
int			*format_args(char **argv);
int			print_usage(void);
/*init_data.c*/
t_data		*create_data(int *args);
/*init_coder_dongle.c*/
t_dongle	*create_dongles(int number_of_dongles, t_data *data);
t_coder		*create_coders(int *args, t_dongle *dongles, t_data *data);
/*utils_and_free.c*/
long		time_ms(void);
void		free_and_destroy(int *args,
				t_coder *coders, t_dongle *dongles, t_data *data);
void		usleep_ms(int to_sleep, t_data *data);
void		edf_logic(t_dongle *dongle);
/*mutex_func.c*/
void		print(t_data *data, int coder_id, char *status);
long		check_last_compile(t_coder *coder);
int			check_nbr_compiles(t_coder *coder);
int			check_if_stop(t_data *data);
/*coder_routine.c*/
void		*coder_routine(void *void_coder);
