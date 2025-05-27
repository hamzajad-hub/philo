/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sync.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hajadid <hajadid@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 14:01:26 by hajadid           #+#    #+#             */
/*   Updated: 2025/03/20 15:59:01 by hajadid          ###   ########.fr       */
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
