/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hajadid <hajadid@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 14:00:38 by hajadid           #+#    #+#             */
/*   Updated: 2025/04/21 17:05:36 by hajadid          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	init_philosophers(t_program *program)
{
	int	n;
	int	i;

	n = program->args.num_philosophers;
	program->philosophers = malloc(sizeof(t_philosopher) * n);
	if (program->philosophers == NULL)
		error("malloc failed", program);
	i = 0;
	while (i < n)
	{
		program->philosophers[i].id = i + 1;
		program->philosophers[i].left_fork = &program->forks[(i + i % 2) % n];
		program->philosophers[i].right_fork = &program->forks[(i + 1 - i % 2)
			% n];
		program->philosophers[i].total_meals = 0;
		program->philosophers[i].program = program;
		program->philosophers[i].is_odd = program->args.num_philosophers
			% 2 == 1;
		sync_init(&program->philosophers[i].done, false);
		sync_init(&program->philosophers[i].is_eating, false);
		sync_init(&program->philosophers[i].someone_died, false);
		sync_init(&program->philosophers[i].last_meal, get_time());
		i++;
	}
}

static void	init_forks(t_program *program)
{
	int	i;

	program->forks = malloc(sizeof(pthread_mutex_t)
			* program->args.num_philosophers);
	if (program->forks == NULL)
		error("malloc failed", program);
	i = 0;
	while (i < program->args.num_philosophers)
	{
		pthread_mutex_init(&program->forks[i], NULL);
		i++;
	}
}

void	program_init(t_program *program, int argc, char **argv)
{
	program->args = parse_args(argc, argv);
	pthread_mutex_init(&program->print_lock, NULL);
	init_forks(program);
	init_philosophers(program);
	program->start_time = get_time();
}
