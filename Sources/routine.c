/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gprunet <gprunet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/12 14:56:25 by gprunet           #+#    #+#             */
/*   Updated: 2024/12/09 12:32:52 by gprunet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	check_death(t_philo *p)
{
	pthread_mutex_lock(p->dead_lock);
	if (*p->dead)
	{
		pthread_mutex_unlock(p->dead_lock);
		return (1);
	}
	pthread_mutex_unlock(p->dead_lock);
	return (0);
}

static int	odd_eating(t_philo *p)
{
	pthread_mutex_lock(p->r_forks);
	if (check_death(p) == 1)
	{
		pthread_mutex_unlock(p->r_forks);
		return (1);
	}
	print_action(p, "has taken a fork");
	pthread_mutex_lock(p->l_forks);
	if (check_death(p) == 1)
	{
		pthread_mutex_unlock(p->r_forks);
		pthread_mutex_unlock(p->l_forks);
		return (1);
	}
	print_action(p, "has taken a fork");
	if (check_death(p) == 1)
	{
		pthread_mutex_unlock(p->r_forks);
		pthread_mutex_unlock(p->l_forks);
		return (1);
	}
	return (0);
}

static int	even_eating(t_philo *p)
{
	pthread_mutex_lock(p->l_forks);
	if (check_death(p) == 1)
	{
		pthread_mutex_unlock(p->l_forks);
		return (1);
	}
	print_action(p, "has taken a fork");
	pthread_mutex_lock(p->r_forks);
	if (check_death(p) == 1)
	{
		pthread_mutex_unlock(p->l_forks);
		pthread_mutex_unlock(p->r_forks);
		return (1);
	}
	print_action(p, "has taken a fork");
	if (check_death(p) == 1)
	{
		pthread_mutex_unlock(p->l_forks);
		pthread_mutex_unlock(p->r_forks);
		return (1);
	}
	return (0);
}

static void	eat(t_philo *p)
{
	if (p->id % 2 == 0 && p->nb_philo % 2 == 0)
	{
		if (even_eating(p) == 1)
			return ;
	}
	else
	{
		if (odd_eating(p) == 1)
			return ;
	}
	pthread_mutex_lock(p->meal_lock);
	print_action(p, "is eating");
	pthread_mutex_lock(p->dead_lock);
	p->last_meal = get_time();
	pthread_mutex_unlock(p->dead_lock);
	pthread_mutex_unlock(p->meal_lock);
	ft_usleep(p->time_eat, p);
	pthread_mutex_unlock(p->r_forks);
	pthread_mutex_unlock(p->l_forks);
	minus_meals(p);
}

void	*routine(void *arg)
{
	t_philo	*p;

	p = (t_philo *)arg;
	if (p->id % 2 == 0)
		ft_usleep(p->time_die / 10, p);
	while (check_death(p) == 0)
	{
		if (p->nb_meals != 0)
			eat(p);
		if (check_death(p) == 1)
			return (NULL);
		print_action(p, "is sleeping");
		ft_usleep(p->time_sleep, p);
		if (check_death(p) == 1)
			return (NULL);
		print_action(p, "is thinking");
	}
	return (NULL);
}
