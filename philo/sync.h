/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sync.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hajadid <hajadid@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/23 14:01:33 by hajadid           #+#    #+#             */
/*   Updated: 2025/05/27 22:38:37 by hajadid          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SYNC_H
# define SYNC_H

# include <pthread.h>
# include <stdbool.h>

typedef struct s_sync
{
	long			data;
	pthread_mutex_t	mutex;
}					t_sync;

void				sync_destroy(t_sync *sync);
void				sync_init(t_sync *sync, long data);
void				sync_increment(t_sync *sync);
void				sync_set(t_sync *sync, long data);
long				sync_get(t_sync *sync);

#endif
