/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hajadid <hajadid@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 14:01:08 by hajadid           #+#    #+#             */
/*   Updated: 2025/04/23 19:05:57 by hajadid          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	hanlde_single_philo(t_program *prog)
{
	if (prog->args.num_philosophers == 0)
		error("Invalid number of philosophers", prog);
	else
	{
		printf("%ld %d has taken a fork\n", get_time() - prog->start_time, 1);
		usleep(prog->args.time_to_die * 1000);
		printf("%ld %d died\n", get_time() - prog->start_time, 1);
		cleanup_program(prog);
	}
}

int	main(int argc, char **argv)
{
	t_program	program;
	int			i;

	i = 0;
	program = (t_program){0};
	program_init(&program, argc, argv);
	if (program.args.num_philosophers <= 1)
		return (hanlde_single_philo(&program), 1);
	while (i < program.args.num_philosophers)
	{
		pthread_create(&program.philosophers[i].thread, NULL, philo_routine,
			&program.philosophers[i]);
		i++;
	}
	pthread_create(&program.monitor_thread, NULL, monitor_routine, &program);
	i = 0;
	while (i < program.args.num_philosophers)
	{
		pthread_join(program.philosophers[i].thread, NULL);
		i++;
	}
	pthread_join(program.monitor_thread, NULL);
	cleanup_program(&program);
	return (0);
}
