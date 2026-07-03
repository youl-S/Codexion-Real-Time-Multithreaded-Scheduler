/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_coder_dongle.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ysimonne <ysimonne@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 16:48:11 by ysimonne          #+#    #+#             */
/*   Updated: 2026/02/24 19:29:24 by ysimonne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	init_coder_variable(
	int i, int *args, t_coder *coder, t_dongle *dongles)
{
	coder->id = i + 1;
	coder->left_dongle = &dongles[i];
	coder->number_of_compiles = 0;
	coder->last_compile = time_ms();
	if (i < args[NUMBER_OF_CODERS] - 1)
		coder->right_dongle = &dongles[i + 1];
	else
		coder->right_dongle = &dongles[0];
}

t_coder	*create_coders(int *args, t_dongle *dongles, t_data *data)
{
	int		i;
	t_coder	*coders;

	i = 0;
	coders = malloc(sizeof(t_coder) * args[NUMBER_OF_CODERS]);
	if (coders == NULL)
		return (NULL);
	while (i < args[NUMBER_OF_CODERS])
	{
		init_coder_variable(i, args, &coders[i], dongles);
		coders[i].data = data;
		if (pthread_mutex_init(&coders[i].coder_mutex, NULL) != 0)
		{
			printf("Thread error\n");
			while (i > 0)
			{
				i--;
				pthread_mutex_destroy(&coders[i].coder_mutex);
			}
			free(coders);
			return (NULL);
		}
		i++;
	}
	return (coders);
}

static void	*error_cond_mutex_free(t_dongle *dongles, int i, int cond_fail)
{
	if (cond_fail == 1)
		pthread_mutex_destroy(&dongles[i].dongle_mutex);
	while (i > 0)
	{
		i--;
		pthread_mutex_destroy(&dongles[i].dongle_mutex);
		pthread_cond_destroy(&dongles[i].cond);
	}
	free(dongles);
	printf("Thread error\n");
	return (NULL);
}

t_dongle	*create_dongles(int number_of_dongles, t_data *data)
{
	int			i;
	t_dongle	*dongles;

	dongles = malloc(sizeof(t_dongle) * number_of_dongles);
	if (dongles == NULL)
		return (NULL);
	i = 0;
	while (i < number_of_dongles)
	{
		dongles[i].available = 1;
		dongles[i].data = data;
		dongles[i].queue_size = 0;
		dongles[i].last_usage = 0;
		if (pthread_mutex_init (&dongles[i].dongle_mutex, NULL) != 0)
			return (error_cond_mutex_free(dongles, i, 0));
		if (pthread_cond_init(&dongles[i].cond, NULL) != 0)
			return (error_cond_mutex_free(dongles, i, 1));
		i++;
	}
	return (dongles);
}
