/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hajadid <hajadid@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 14:00:24 by hajadid           #+#    #+#             */
/*   Updated: 2025/05/27 19:48:18 by hajadid          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_status(char *msg, int id, t_program *prog)
{
	pthread_mutex_lock(&prog->print_lock);
	if (sync_get(&prog->philosophers[id - 1].someone_died))
	{
		pthread_mutex_unlock(&prog->print_lock);
		return ;
	}
	printf("%ld %d %s\n", get_time() - prog->start_time, id, msg);
	pthread_mutex_unlock(&prog->print_lock);
}

void	philo_eat(t_philosopher *philo)
{
	pthread_mutex_lock(philo->left_fork);
	print_status("has taken a fork", philo->id, philo->program);
	pthread_mutex_lock(philo->right_fork);
	print_status("has taken a fork", philo->id, philo->program);
	sync_set(&philo->is_eating, true);
	sync_set(&philo->last_meal, get_time());
	print_status("is eating", philo->id, philo->program);
	usleep(philo->program->args.time_to_eat * 1000);
	pthread_mutex_unlock(philo->right_fork);
	pthread_mutex_unlock(philo->left_fork);
	philo->total_meals++;
	sync_set(&philo->is_eating, false);
}
