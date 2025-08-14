/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 11:32:25 by hhammouc          #+#    #+#             */
/*   Updated: 2025/08/13 12:45:13 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	data_init(t_info *data)
{
	int	i;

	i = 0;
	data->forks = malloc(sizeof(pthread_mutex_t) * data->philo_num);
	if (!data->forks)
		return (printf("Error: Failed to allocate memory for forks\n"), 1);
	while (i < data->philo_num)
		if (pthread_mutex_init(&data->forks[i++], NULL))
			return (printf("Error: Failed to initialize fork mutex\n"), 1);
	if (pthread_mutex_init(&data->die, NULL)
		|| pthread_mutex_init(&data->write, NULL)
		|| pthread_mutex_init(&data->lock, NULL))
		return (printf("Error: Failed to initialize global mutexes\n"), 1);
	data->philos = malloc(sizeof(t_philo) * data->philo_num);
	if (!data->philos)
		return (printf("Error: Failed to allocate memory for philos\n"), 1);
	return (0);
}

int	philos_init(t_info *data)
{
	int	i;

	i = 0;
	while (i < data->philo_num)
	{
		data->philos[i].data = data;
		data->philos[i].phid = i + 1;
		data->philos[i].eat_count = 0;
		data->philos[i].is_full = 0;
		data->philos[i].eating = 0;
		data->philos[i].l_fork = &data->forks[i];
		data->philos[i].r_fork = &data->forks[(i + 1) % data->philo_num];
		if (pthread_mutex_init(&data->philos[i].lock, NULL))
			return (printf("Error: Failed to lock init\n"), 1);
		i++;
	}
	return (0);
}
