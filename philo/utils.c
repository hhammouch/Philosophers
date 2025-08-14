/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/27 15:36:06 by hhammouc          #+#    #+#             */
/*   Updated: 2025/08/14 21:10:36 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_atoi(const char *str)
{
	unsigned long	result;
	int				sign;
	int				i;

	i = 0;
	sign = 1;
	result = 0;
	while ((str[i] >= '\t' && str[i] <= '\r') || str[i] == ' ')
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		result = result * 10 + (str[i] - '0');
		if (result > 2147483647 && sign == 1)
			return (-1);
		if (result > 2147483648 && sign == -1)
			return (0);
		i++;
	}
	return ((int)(result * sign));
}

uint64_t	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((uint64_t)(tv.tv_sec * 1000 + tv.tv_usec / 1000));
}

void	status_print(t_philo *philo, char *msg)
{
	pthread_mutex_lock(&philo->data->write);
	if (!philo->data->dead)
	{
		printf("%lu %d %s\n", get_time() - philo->data->simulat_start,
			philo->phid, msg);
	}
	pthread_mutex_unlock(&philo->data->write);
}

void	my_usleep(uint64_t time_in_ms, t_philo *philo)
{
	uint64_t	current;
	uint64_t	start;

	start = get_time();
	while (1)
	{
		pthread_mutex_lock(&philo->data->die);
		if (philo->data->dead)
		{
			pthread_mutex_unlock(&philo->data->die);
			break ;
		}
		pthread_mutex_unlock(&philo->data->die);
		current = get_time();
		if ((current - start) >= time_in_ms)
			break ;
		usleep(100); //sleep 100 microseconds
	}
}
void	clean_all(t_info *data)
{
	int	i;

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
