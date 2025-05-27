/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sync.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hajadid <hajadid@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 14:01:26 by hajadid           #+#    #+#             */
/*   Updated: 2025/05/27 22:38:59 by hajadid          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "sync.h"

void	sync_init(t_sync *sync, long data)
{
	sync->data = data;
	pthread_mutex_init(&sync->mutex, NULL);
}

void	sync_destroy(t_sync *sync)
{
	pthread_mutex_destroy(&sync->mutex);
}

void	sync_set(t_sync *sync, long data)
{
	pthread_mutex_lock(&sync->mutex);
	sync->data = data;
	pthread_mutex_unlock(&sync->mutex);
}

long	sync_get(t_sync *sync)
{
	long	tmp;

	pthread_mutex_lock(&sync->mutex);
	tmp = sync->data;
	pthread_mutex_unlock(&sync->mutex);
	return (tmp);
}
