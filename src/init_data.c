/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_data.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ysimonne <ysimonne@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 17:00:45 by ysimonne          #+#    #+#             */
/*   Updated: 2026/02/25 08:33:49 by ysimonne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	init_data_mutex(t_data *data)
{
	if (pthread_mutex_init(&data->stop_mutex, NULL) != 0)
	{
		printf("Mutex error\n");
		return (1);
	}
	if (pthread_mutex_init(&data->print_mutex, NULL) != 0)
	{
		pthread_mutex_destroy(&data->stop_mutex);
		printf("Mutex error\n");
		return (1);
	}
	return (0);
}

t_data	*create_data(int *args)
{
	t_data	*data;

	data = malloc(sizeof(t_data));
	if (data == NULL)
	{
		printf("Memory allocation error\n");
		return (NULL);
	}
	data->time_to_burnout = args[TIME_TO_BURNOUT];
	data->time_to_compile = args[TIME_TO_COMPILE];
	data->time_to_debug = args[TIME_TO_DEBUG];
	data->time_to_refactor = args[TIME_TO_REFACTOR];
	data->compiles_required = args[COMPILES_REQUIRED];
	data->number_of_coders = args[NUMBER_OF_CODERS];
	data->dongle_cooldown = args[DONGLE_COOLDOWN];
	data->starting_time = time_ms();
	data->stop = 0;
	data->is_edf = args[IS_EDF];
	if (init_data_mutex(data) != 0)
	{
		free(data);
		return (NULL);
	}
	return (data);
}
