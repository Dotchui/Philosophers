/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hehe <hehe@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/02 15:05:12 by gprunet           #+#    #+#             */
/*   Updated: 2024/12/05 15:37:25 by hehe             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	init_argv(t_program *p, int argc, char **argv, int i)
{
	p->philos[i].nb_philo = ft_atoi(argv[1]);
	p->philos[i].time_die = ft_atoi(argv[2]);
	p->philos[i].time_eat = ft_atoi(argv[3]);
	p->philos[i].time_sleep = ft_atoi(argv[4]);
	p->philos[i].nb_meals = -1;
	if (argc == 6)
		p->philos[i].nb_meals = ft_atoi(argv[5]);
}

int	check_init(t_program *p, int key)
{
	if (!p->philos)
	{
		free(p->philos);
		free(p->forks);
		free_locks(p);
		free(p);
		return (1);
	}
	if (key == 1)
	{
		if (p->all_done)
			return (0);
		free(p->all_done);
		free(p->philos);
		free(p->forks);
		free_locks(p);
		free(p);
		return (1);
	}
	return (0);
}

void	free_locks(t_program *p)
{
	if (p->print_lock)
	{
		pthread_mutex_destroy(p->print_lock);
		free(p->print_lock);
	}
	if (p->dead_lock)
	{
		pthread_mutex_destroy(p->dead_lock);
		free(p->dead_lock);
	}
	if (p->meal_lock)
	{
		pthread_mutex_destroy(p->meal_lock);
		free(p->meal_lock);
	}
	if (p->done_lock)
	{
		pthread_mutex_destroy(p->done_lock);
		free(p->done_lock);
	}
}
