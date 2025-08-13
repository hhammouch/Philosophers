/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 22:31:34 by hhammouc          #+#    #+#             */
/*   Updated: 2025/08/13 10:00:50 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int argc, char **argv)
{
	t_info	data;

	if (argc < 5 || argc > 6)
		return (printf("Wrong arguments number\n"));
	if (args_parse(argc, argv, &data))
		return (1);
	return (0);
}

//git add . && git commit -m  "🗿 struct and start parce" && git push