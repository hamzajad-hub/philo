/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hajadid <hajadid@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 14:01:48 by hajadid           #+#    #+#             */
/*   Updated: 2025/03/11 14:50:38 by hajadid          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	cleanup_syncs(t_philosopher *philosophers, int num_philosophers)
{
	int	i;

	i = 0;
	while (i < num_philosophers)
	{
		sync_destroy(&philosophers[i].last_meal);
		sync_destroy(&philosophers[i].done);
		sync_destroy(&philosophers[i].is_eating);
		sync_destroy(&philosophers[i].someone_died);
		i++;
	}
}

void	cleanup_program(t_program *program)
{
	int	i;

	i = 0;
	if (program == NULL)
		return ;
	pthread_mutex_destroy(&program->print_lock);
	if (program->forks)
	{
		while (i < program->args.num_philosophers)
			pthread_mutex_destroy(&program->forks[i++]);
		free(program->forks);
	}
	if (program->philosophers)
	{
		cleanup_syncs(program->philosophers, program->args.num_philosophers);
		free(program->philosophers);
	}
}

void	error(char *msg, t_program *program)
{
	if (msg)
		printf("%s\n", msg);
	cleanup_program(program);
	exit(1);
}

long	get_time(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return (time.tv_sec * 1000L + time.tv_usec / 1000L);
}
