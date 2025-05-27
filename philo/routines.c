/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routines.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hajadid <hajadid@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 14:01:21 by hajadid           #+#    #+#             */
/*   Updated: 2025/03/11 17:00:39 by hajadid          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*philo_routine(void *philo_ptr)
{
	t_philosopher	*philo;
	t_program		*prog;

	philo = philo_ptr;
	prog = philo->program;
	sync_set(&philo->last_meal, get_time());
	usleep(1000 * (philo->id & 1));
	while (prog->args.max_meals == -1
		|| philo->total_meals < prog->args.max_meals)
	{
		philo_eat(philo);
		print_status("is sleeping", philo->id, philo->program);
		usleep(philo->program->args.time_to_sleep * 1000);
		print_status("is thinking", philo->id, philo->program);
		if (philo->is_odd)
			usleep(1000);
		if (sync_get(&philo->someone_died) == true)
			return (NULL);
	}
	if (philo->total_meals == prog->args.max_meals)
		sync_set(&philo->done, true);
	return (NULL);
}

static void	terminate(t_program *prog, int dead_philo)
{
	int		i;

	i = 0;
	pthread_mutex_lock(&prog->print_lock);
	printf("%ld %d %s\n", (get_time() - prog->start_time), dead_philo, "died");
	while (i < prog->args.num_philosophers)
	{
		sync_set(&prog->philosophers[i].someone_died, true);
		i++;
	}
	usleep(3000);
	pthread_mutex_unlock(&prog->print_lock);
}

void	*monitor_routine(void *prog_ptr)
{
	t_program		*prog;
	int				done_philo;
	t_philosopher	*p;
	int				i;

	prog = (t_program *)prog_ptr;
	while (1)
	{
		i = 0;
		done_philo = 0;
		while (i < prog->args.num_philosophers)
		{
			p = &prog->philosophers[i];
			if (sync_get(&p->done))
				done_philo++;
			else if (sync_get(&p->is_eating) == false && get_time()
				- sync_get(&p->last_meal) > prog->args.time_to_die)
				return (terminate(prog, p->id), NULL);
			i++;
		}
		if (done_philo == prog->args.num_philosophers)
			return (NULL);
		usleep(1000 * 5);
	}
}
