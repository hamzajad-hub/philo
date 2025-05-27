/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hajadid <hajadid@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 14:01:15 by hajadid           #+#    #+#             */
/*   Updated: 2025/03/05 14:47:37 by hajadid          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include "sync.h"
# include <limits.h>
# include <pthread.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct program_args
{
	int						num_philosophers;
	long					time_to_die;
	long					time_to_eat;
	long					time_to_sleep;
	int						max_meals;
}							t_program_args;

typedef struct s_program	t_program;

typedef struct s_philosopher
{
	int						id;
	pthread_mutex_t			*left_fork;
	pthread_mutex_t			*right_fork;
	t_program				*program;
	pthread_t				thread;
	int						total_meals;
	bool					is_odd;
	t_sync					last_meal;
	t_sync					done;
	t_sync					started;
	t_sync					is_eating;
	t_sync					someone_died;
}							t_philosopher;

struct						s_program
{
	t_program_args			args;
	pthread_mutex_t			*forks;
	t_philosopher			*philosophers;
	pthread_mutex_t			print_lock;
	pthread_t				monitor_thread;
	long					start_time;
};

void						error(char *msg, t_program *program);
void						cleanup_program(t_program *program);
long						get_time(void);

t_program_args				parse_args(int argc, char **argv);
void						program_init(t_program *program, int argc,
								char **argv);

void						*philo_routine(void *philo_ptr);
void						*monitor_routine(void *prog_ptr);

void						print_status(char *msg, int id, t_program *prog);
void						philo_eat(t_philosopher *philo);
void						philo_sleep(t_philosopher *philo);
void						philo_think(t_philosopher *philo);

#endif
