/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 20:10:32 by hhammouc          #+#    #+#             */
/*   Updated: 2025/08/14 20:19:29 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	check_death_philo(t_info *data, int i, int is_full)
{
	uint64_t	current_time;

	pthread_mutex_lock(&data->philos[i].lock);
	current_time = get_time();
	if (current_time >= data->philos[i].time_to_die)
	{
		pthread_mutex_lock(&data->die);
		pthread_mutex_lock(&data->lock);
		pthread_mutex_lock(&data->write);
		if (!data->dead)
		{
			data->dead = 1;
			printf("%lu %d died\n", current_time - data->simulat_start,
				data->philos[i].phid);
		}
		pthread_mutex_unlock(&data->die);
		pthread_mutex_unlock(&data->lock);
		pthread_mutex_unlock(&data->write);
		return (pthread_mutex_unlock(&data->philos[i].lock), 1);
	}
	is_full = data->philos[i].is_full;
	pthread_mutex_unlock(&data->philos[i].lock);
	if (is_full)
		return (2);
	return (0);
}

void	*monitor(void *arge)
{
	t_info	*data;
	int		i;
	int		result;
	int		full_count;

	data = (t_info *)arge;
	while (1)
	{
		full_count = 0;
		i = -1;
		while (++i < data->philo_num)
		{
			result = check_death_philo(data, i, 0);
			if (result == 1)
				return (NULL);
			if (result == 2)
				full_count++;
		}
		pthread_mutex_lock(&data->lock);
		if (data->meals_num != -1 && full_count == data->philo_num)
			return (data->finished = 1, 
				pthread_mutex_unlock(&data->lock), NULL);
		pthread_mutex_unlock(&data->lock);
		usleep(10);
	}
}
