/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 22:29:12 by hhammouc          #+#    #+#             */
/*   Updated: 2025/08/16 11:13:05 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>
# include <limits.h>
# include <sys/time.h>
# include <inttypes.h>

struct	s_info;

typedef struct s_philo
{
	struct s_info		*data;
	pthread_t			tid;
	int					phid;
	int					eat_count;
	int					is_full;		// flagfull
	int					eating;			// flageting
	uint64_t			time_to_die;
	uint64_t			last_meal;
	pthread_mutex_t		*l_fork;
	pthread_mutex_t		*r_fork;
	pthread_mutex_t		lock;
}		t_philo;

typedef struct s_info
{
	int					philo_num;
	uint64_t			death_time;
	uint64_t			time_to_eat;
	uint64_t			time_to_sleep;
	int					meals_num;
	int					dead;			// flag ifdead
	int					finished;		// flag feat
	uint64_t			simulat_start;
	t_philo				*philos;
	pthread_mutex_t		*forks;
	pthread_mutex_t		die;
	pthread_mutex_t		lock;
	pthread_mutex_t		write;
}		t_info;

// Function prototypes
int			args_parse(int argc, char **argv, t_info *data);
int			ft_atoi(const char *str);
int			data_init(t_info *data);
int			philos_init(t_info *data);
uint64_t	get_time(void);
void		*monitor(void *arg);
void		status_print(t_philo *philo, char *msg);
void		my_usleep(uint64_t time_in_ms, t_philo *philo);
void		clean_all(t_info *data);

#endif
