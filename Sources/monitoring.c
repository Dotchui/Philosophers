/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitoring.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hehe <hehe@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/12 15:38:20 by gprunet           #+#    #+#             */
/*   Updated: 2024/12/05 15:46:15 by hehe             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	check_all(int *all_done, t_program *p, int meals)
{
	int	i;
	int	size;

	i = 0;
	if (meals < 0)
		return (0);
	size = p->total;
	while (i < size)
	{
		pthread_mutex_lock(p->philos[i].done_lock);
		if (all_done[i] == 0)
		{
			pthread_mutex_unlock(p->philos[i].done_lock);
			return (0);
		}
		pthread_mutex_unlock(p->philos[i].done_lock);
		i++;
	}
	pthread_mutex_lock(p->dead_lock);
	p->dead_flag = 1;
	pthread_mutex_unlock(p->dead_lock);
	p->done = 1;
	pthread_mutex_unlock(p->meal_lock);
	return (1);
}

static int	check_time(void *arg)
{
	t_philo	*p;

	p = (t_philo *)arg;
	pthread_mutex_lock(p->dead_lock);
	if (p->nb_philo != 1 && p->last_meal != 0)
	{
		if (*p->dead == 0 && (get_time() - p->last_meal >= p->time_die))
		{
			print_action(p, "died");
			*p->dead = 1;
			pthread_mutex_unlock(p->meal_lock);
		}
	}
	pthread_mutex_unlock(p->dead_lock);
	return (*p->dead);
}

void	*monitoring(void *arg)
{
	t_program	*p;
	int			i;

	p = (t_program *)arg;
	while (1)
	{
		i = 0;
		while (i < p->philos[0].nb_philo)
		{
			pthread_mutex_lock(p->philos[i].meal_lock);
			if (check_time(&p->philos[i]))
				return (NULL);
			if (check_all(p->all_done, p, p->meals))
				return (NULL);
			pthread_mutex_unlock(p->philos[i].meal_lock);
			i++;
		}
		pthread_mutex_lock(p->meal_lock);
		if (check_all(p->all_done, p, p->meals))
			return (NULL);
		pthread_mutex_unlock(p->meal_lock);
	}
	return (NULL);
}
