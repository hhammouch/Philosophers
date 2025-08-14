/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 22:31:34 by hhammouc          #+#    #+#             */
/*   Updated: 2025/08/14 21:00:34 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
void	eat(t_philo *philo)
{
	pthread_mutex_lock(philo->l_fork);
	status_print(philo, "has taken a fork");
	pthread_mutex_lock(philo->r_fork);
	status_print(philo, "has taken a fork");
	pthread_mutex_lock(&philo->lock);
	philo->eating = 1;
	philo->time_to_die = get_time() + philo->data->death_time;
	status_print(philo, "is eating");
	philo->eat_count++;
	if (philo->eat_count >= philo->data->meals_num && 
		philo->data->meals_num != -1)
		philo->is_full = 1;
	pthread_mutex_unlock(&philo->lock);
	my_usleep(philo->data->time_to_eat, philo);
	pthread_mutex_lock(&philo->lock);
	philo->eating = 0;
	pthread_mutex_unlock(&philo->lock);
	pthread_mutex_unlock(philo->r_fork);
	pthread_mutex_unlock(philo->l_fork);
}

void	*routine(void *arge)
{
	t_philo	*philo;
	int		finished;

	finished = 0;
	philo = (t_philo *)arge;
	if (philo->data->philo_num == 1)
	{
		pthread_mutex_lock(philo->l_fork);
		status_print(philo, "has taken a fork");
		my_usleep(philo->data->death_time, philo);
		return (pthread_mutex_unlock(philo->l_fork), NULL);
	}
	if (philo->phid % 2 == 0)
		usleep(1000);
	while (!philo->data->dead && !finished)
	{
		status_print(philo, "is thinking");
		eat(philo);
		status_print(philo, "is sleeping");
		my_usleep(philo->data->time_to_sleep, philo);
		pthread_mutex_lock(&philo->data->lock);
		finished = philo->data->finished;
		pthread_mutex_unlock(&philo->data->lock);
	}
	return (NULL);
}

void	simulation_start(t_info *data)
{
	int			i;
	pthread_t	t_monitor;

	i = 0;
	data->simulat_start = get_time();
	while (i < data->philo_num)
		data->philos[i++].time_to_die = data->simulat_start + data->death_time;
	pthread_create(&t_monitor, NULL, &monitor, data);
	i = 0;
	while (i < data->philo_num)
	{
		pthread_create(&data->philos[i].tid, NULL, &routine, &data->philos[i]);
		i++;
	}
	i = 0;
	while (i < data->philo_num)
		pthread_join(data->philos[i++].tid, NULL);
	pthread_join(t_monitor, NULL);
	i = 0;
	while (i < data->philo_num)
	{
		pthread_mutex_destroy(&data->forks[i]);
		pthread_mutex_destroy(&data->philos[i].lock);
		i++;
	}
	pthread_mutex_destroy(&data->write);
	pthread_mutex_destroy(&data->lock);
	free(data->philos);
	free(data->forks);
}

int	main(int argc, char **argv)
{
	t_info	data;

	if (argc < 5 || argc > 6)
		return (printf("Wrong arguments number\n"));
	if (args_parse(argc, argv, &data))
		return (1);
	if (philos_init(&data) || data_init(&data))
		return (1);
	simulation_start(&data);
	return (0);
}
