/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ysimonne <ysimonne@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 17:51:04 by ysimonne          #+#    #+#             */
/*   Updated: 2026/03/05 11:12:30 by ysimonne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	monitor(t_coder *coders, int i, int finished)
{
	while (1)
	{
		if (check_nbr_compiles(&coders[i]) == coders[i].data->compiles_required)
			finished++;
		else if (time_ms() - check_last_compile(&coders[i])
			>= coders[i].data->time_to_burnout)
		{
			pthread_mutex_lock(&coders[i].data->stop_mutex);
			coders[i].data->stop = 1;
			pthread_mutex_unlock(&coders[i].data->stop_mutex);
			print(coders[i].data, coders[i].id, "burned out");
			break ;
		}
		if (finished == coders[0].data->number_of_coders)
			break ;
		i++;
		if (i == coders[0].data->number_of_coders)
		{
			i = 0;
			finished = 0;
			usleep(1000);
		}
	}
}

static void	*launch_monitor(void *void_coders)
{
	int		i;
	int		finished;
	t_coder	*coders;

	coders = (t_coder *)void_coders;
	i = 0;
	finished = 0;
	monitor(coders, i, finished);
	return (NULL);
}

static void	launch_threads(t_coder *coders, int *args)
{
	int			i;
	pthread_t	monitoring_thread;

	i = 0;
	pthread_create(&monitoring_thread, NULL, launch_monitor, (void *)coders);
	while (i < args[NUMBER_OF_CODERS])
	{
		pthread_create(&coders[i].thread, NULL,
			coder_routine, (void *)&coders[i]);
		i++;
	}
	i = 0;
	pthread_join(monitoring_thread, NULL);
	while (i < args[NUMBER_OF_CODERS])
	{
		pthread_join(coders[i].thread, NULL);
		i++;
	}
}

int	main(int argc, char **argv)
{
	int			*args;
	t_coder		*coders;
	t_dongle	*dongles;
	t_data		*data;

	args = NULL;
	coders = NULL;
	dongles = NULL;
	data = NULL;
	if (check_args(argc, argv) == 1)
		return (print_usage());
	if (atoi(argv[1]) == 0 || atoi(argv[6]) == 0)
		return (0);
	args = format_args(argv);
	if (args)
		data = create_data(args);
	if (data)
		dongles = create_dongles(args[NUMBER_OF_CODERS], data);
	if (dongles)
		coders = create_coders(args, dongles, data);
	if (coders)
		launch_threads(coders, args);
	free_and_destroy(args, coders, dongles, data);
}
