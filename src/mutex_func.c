/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mutex_func.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ysimonne <ysimonne@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 17:49:57 by ysimonne          #+#    #+#             */
/*   Updated: 2026/03/05 11:44:35 by ysimonne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	check_last_compile(t_coder *coder)
{
	long	value;

	pthread_mutex_lock(&coder->coder_mutex);
	value = coder->last_compile;
	pthread_mutex_unlock(&coder->coder_mutex);
	return (value);
}

int	check_nbr_compiles(t_coder *coder)
{
	int	value;

	pthread_mutex_lock(&coder->coder_mutex);
	value = coder->number_of_compiles;
	pthread_mutex_unlock(&coder->coder_mutex);
	return (value);
}

int	check_if_stop(t_data *data)
{
	int	stop;

	stop = 0;
	pthread_mutex_lock(&data->stop_mutex);
	if (data->stop == 1)
		stop = 1;
	pthread_mutex_unlock(&data->stop_mutex);
	return (stop);
}

void	print(t_data *data, int coder_id, char *status)
{
	long	dev_time;

	pthread_mutex_lock(&data->print_mutex);
	dev_time = time_ms() - data->starting_time;
	if (check_if_stop(data) == 0 || strcmp(status, "burned out") == 0)
		printf("%ld %d %s\n", dev_time, coder_id, status);
	pthread_mutex_unlock(&data->print_mutex);
}
