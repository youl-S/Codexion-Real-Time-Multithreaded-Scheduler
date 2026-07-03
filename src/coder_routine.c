/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ysimonne <ysimonne@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 16:43:23 by ysimonne          #+#    #+#             */
/*   Updated: 2026/03/05 11:15:41 by ysimonne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	take_dongle(t_dongle *dongle, t_coder *coder)
{
	long	time_to_wait;

	pthread_mutex_lock(&dongle->dongle_mutex);
	dongle->queue[dongle->queue_size] = coder;
	dongle->queue_size++;
	if (dongle->data->is_edf == 1)
		edf_logic(dongle);
	while ((dongle->available == 0 || dongle->queue[0] != coder))
		pthread_cond_wait(&dongle->cond, &dongle->dongle_mutex);
	dongle->available = 0;
	dongle->queue[0] = dongle->queue[1];
	dongle->queue[1] = NULL;
	dongle->queue_size--;
	time_to_wait = dongle->data->dongle_cooldown
		- (time_ms() - dongle->last_usage);
	pthread_mutex_unlock(&dongle->dongle_mutex);
	if (time_to_wait > 0)
		usleep_ms(time_to_wait, dongle->data);
	print(dongle->data, coder->id, "has taken a dongle");
}

static void	return_dongle(t_dongle *right_dongle, t_dongle *left_dongle)
{
	pthread_mutex_lock(&right_dongle->dongle_mutex);
	right_dongle->last_usage = time_ms();
	right_dongle->available = 1;
	pthread_cond_broadcast(&right_dongle->cond);
	pthread_mutex_unlock(&right_dongle->dongle_mutex);
	pthread_mutex_lock(&left_dongle->dongle_mutex);
	left_dongle->last_usage = time_ms();
	left_dongle->available = 1;
	pthread_cond_broadcast(&left_dongle->cond);
	pthread_mutex_unlock(&left_dongle->dongle_mutex);
}

static int	ask_dongles(t_coder *coder)
{
	if (coder->data->number_of_coders == 1)
	{
		take_dongle(coder->left_dongle, coder);
		usleep_ms(coder->data->time_to_burnout + 5, coder->data);
		return (1);
	}
	if (coder->id % 2 == 0)
	{
		take_dongle(coder->right_dongle, coder);
		take_dongle(coder->left_dongle, coder);
	}
	else
	{
		take_dongle(coder->left_dongle, coder);
		take_dongle(coder->right_dongle, coder);
	}
	return (0);
}

void	*coder_routine(void *void_coder)
{
	t_coder			*coder;
	int				number_of_compiles;

	coder = (t_coder *) void_coder;
	while (check_if_stop(coder->data) == 0)
	{
		if (ask_dongles(coder) == 1)
			break ;
		pthread_mutex_lock(&coder->coder_mutex);
		coder->last_compile = time_ms();
		coder->number_of_compiles++;
		number_of_compiles = coder->number_of_compiles;
		pthread_mutex_unlock(&coder->coder_mutex);
		print(coder->data, coder->id, "is compiling");
		usleep_ms(coder->data->time_to_compile, coder->data);
		return_dongle(coder->right_dongle, coder->left_dongle);
		if (number_of_compiles == coder->data->compiles_required)
			break ;
		print(coder->data, coder->id, "is debugging");
		usleep_ms(coder->data->time_to_debug, coder->data);
		print(coder->data, coder->id, "is refactoring");
		usleep_ms(coder->data->time_to_refactor, coder->data);
	}
	return (NULL);
}
