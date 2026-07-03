/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arguments_check_and_parsing.c                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ysimonne <ysimonne@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 19:27:19 by ysimonne          #+#    #+#             */
/*   Updated: 2026/03/05 10:44:24 by ysimonne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	print_usage(void)
{
	printf("Usage of arguments:");
	printf("\n1. number_of_coders\n2. time_to_burnout (in milliseconds)\n");
	printf("3. time_to_compile (in milliseconds)\n4. time_to_debug");
	printf("(in milliseconds)\n5. time_to_refactor (in milliseconds)\n");
	printf("6. compiles_required\n");
	printf("7. dongle_cooldown (in milliseconds)\n");
	printf("8. scheduler ('fifo' or 'edf')\n");
	return (1);
}

static int	value_checker(char *str)
{
	int			i;
	long long	result;

	result = 0;
	i = 0;
	if (str[i] == '-')
		return (1);
	if (str[i] == '+')
		i++;
	while (str[i] == '0')
		i++;
	while (str[i])
	{
		if (str[i] >= '0' && str[i] <= '9')
		{
			result *= 10;
			result = result + str[i] - '0';
		}
		else
			return (1);
		i++;
	}
	if (result > 2147483647)
		return (1);
	return (0);
}

static int	check_scheduler(char *str)
{
	int		i;
	char	*edf;
	char	*fifo;

	edf = "edf";
	fifo = "fifo";
	i = 0;
	while (str[i])
	{
		if (str[i] == edf[i])
			i++;
		else if (str[i] == fifo[i])
			i++;
		else
			return (1);
	}
	if ((str[0] == 'e' && strlen(str) != 3)
		|| (str[0] == 'f' && strlen(str) != 4))
		return (1);
	return (0);
}

int	check_args(int argc, char**argv)
{
	int	i;

	if (argc != 9)
	{
		printf("Error: %d arguments provided, 8 expected.\n", argc - 1);
		return (1);
	}
	i = 1;
	while (i < 8)
	{
		if (value_checker(argv[i]) == 1)
		{
			printf("Error: Invalid arguments '%s'\n", argv[i]);
			printf("This argument must be a positive integer or '0'.\n");
			return (1);
		}
		i++;
	}
	if (check_scheduler(argv[8]) == 1)
	{
		printf("Error: Invalid scheduler '%s'\n", argv[8]);
		printf("Accepted values: 'fifo' or 'edf'.\n");
		return (1);
	}
	return (0);
}

int	*format_args(char **argv)
{
	int	i;
	int	*args;

	args = NULL;
	args = malloc(sizeof(int) * 8);
	if (args == NULL)
		return (NULL);
	i = 1;
	while (i < 8)
	{
		args[i - 1] = atoi(argv[i]);
		i++;
	}
	if (argv[8][0] == 'e')
		args[7] = 1;
	else
		args[7] = 0;
	return (args);
}
