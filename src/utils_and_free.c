/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_and_free.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ysimonne <ysimonne@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 18:03:17 by ysimonne          #+#    #+#             */
/*   Updated: 2026/03/05 12:01:45 by ysimonne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	time_ms(void)
{
	long			time;
	struct timeval	time_data;

	gettimeofday(&time_data, NULL);
	time = time_data.tv_sec * 1000;
	time += time_data.tv_usec / 1000;
	return (time);
}

void	free_and_destroy(int *args,
	t_coder *coders, t_dongle *dongles, t_data *data)
{
	int	i;

	i = 0;
	if (dongles)
	{
		while (i < data->number_of_coders)
		{
			pthread_mutex_destroy(&dongles[i].dongle_mutex);
			pthread_cond_destroy(&dongles[i++].cond);
		}
	}
	free(dongles);
	i = 0;
	if (coders)
		while (i < data->number_of_coders)
			pthread_mutex_destroy(&coders[i++].coder_mutex);
	free(coders);
	free(args);
	if (data)
	{
		pthread_mutex_destroy(&data->print_mutex);
		pthread_mutex_destroy(&data->stop_mutex);
		free(data);
	}
}

void	usleep_ms(int to_sleep, t_data *data)
{
	long	start_time;

	start_time = time_ms();
	while ((time_ms() - start_time) < to_sleep)
	{
		usleep(100);
		if (check_if_stop(data) == 1)
			break ;
	}
}

void	edf_logic(t_dongle *dongle)
{
	long	queue_zero_burnout_time;
	long	queue_one_burnout_time;
	t_coder	*tmp;

	if (dongle->queue_size < 2)
		return ;
	queue_zero_burnout_time = check_last_compile(dongle->queue[0])
		+ dongle->data->time_to_burnout;
	queue_one_burnout_time = check_last_compile(dongle->queue[1])
		+ dongle->data->time_to_burnout;
	if (queue_one_burnout_time < queue_zero_burnout_time)
	{
		tmp = dongle->queue[0];
		dongle->queue[0] = dongle->queue[1];
		dongle->queue[1] = tmp;
	}
}
