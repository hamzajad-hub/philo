/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hajadid <hajadid@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 14:00:53 by hajadid           #+#    #+#             */
/*   Updated: 2025/02/23 14:00:54 by hajadid          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

#define E_OVER "Error: parsing: overflow"
#define E_MISSING_ARGUMENT "Error: parsing: missing argument"
#define E_INVALID_ARGUMENT "Error: parsing: invalid argument"
#define E_NEGATIVE_NUMBER "Error: parsing: negative number"
#define E_INVALID_PHILO_NUM "Error: parsing: Invalid number of philosophers"

static void	cond_error(bool cond, char *msg)
{
	if (cond)
		error(msg, NULL);
}

static int	ft_atoi_e(const char *str)
{
	int		sign;
	long	result;

	cond_error((str == NULL), E_MISSING_ARGUMENT);
	sign = 1;
	result = 0;
	while (*str == ' ' || (*str >= 9 && *str <= 13))
		str++;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	while (*str >= '0' && *str <= '9')
	{
		result = result * 10 + (*str - '0');
		cond_error(result * sign > INT_MAX || result * sign < INT_MIN, E_OVER);
		str++;
	}
	cond_error((*str != '\0'), E_INVALID_ARGUMENT);
	cond_error((result * sign < 0), E_NEGATIVE_NUMBER);
	return ((int)(result * sign));
}

t_program_args	parse_args(int argc, char **argv)
{
	t_program_args	args;

	if (argc != 5 && argc != 6)
		error("Error: invalid number of arguments", NULL);
	args.num_philosophers = ft_atoi_e(argv[1]);
	cond_error((args.num_philosophers < 1), E_INVALID_PHILO_NUM);
	args.time_to_die = ft_atoi_e(argv[2]);
	args.time_to_eat = ft_atoi_e(argv[3]);
	args.time_to_sleep = ft_atoi_e(argv[4]);
	args.max_meals = -1;
	if (argc == 6)
		args.max_meals = ft_atoi_e(argv[5]);
	return (args);
}
