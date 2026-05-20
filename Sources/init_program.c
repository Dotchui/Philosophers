/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_program.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gprunet <gprunet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/12 15:04:50 by gprunet           #+#    #+#             */
/*   Updated: 2024/12/04 14:13:43 by gprunet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	*init_all_done(t_program *p)
{
	int	*all_done;
	int	i;

	i = 0;
	if (p->philos[0].nb_meals == -1)
		return (NULL);
	all_done = malloc(sizeof(int) * p->philos[0].nb_philo);
	if (!all_done)
	{
		check_init(p, 1);
		return (NULL);
	}
	while (i < p->philos[0].nb_philo)
	{
		all_done[i] = 0;
		p->philos[i].done = &all_done[i];
		i++;
	}
	return (all_done);
}

static void	*init_forks(t_program *p, int philos)
{
	int	i;

	i = 0;
	p->forks = malloc(sizeof(pthread_mutex_t) * philos);
	if (!p->forks)
		return (NULL);
	while (i < philos)
	{
		if (pthread_mutex_init(&p->forks[i], NULL))
		{
			while (--i >= 0)
				pthread_mutex_destroy(&p->forks[i]);
			free(p->forks);
			free_locks(p);
			return (NULL);
		}
		i++;
	}
	return (p);
}

static void	*init_philos(t_program *p, int argc, char **argv)
{
	int	i;
	int	nb_philo;

	i = 0;
	nb_philo = ft_atoi(argv[1]);
	p->philos = malloc(sizeof(t_philo) * nb_philo);
	if (check_init(p, 0))
		return (NULL);
	while (i < nb_philo)
	{
		p->philos[i].id = i + 1;
		init_argv(p, argc, argv, i);
		p->philos[i].last_meal = 0;
		p->philos[i].start = get_time();
		p->philos[i].dead = &p->dead_flag;
		p->philos[i].r_forks = &p->forks[(i + 1) % nb_philo];
		p->philos[i].l_forks = &p->forks[i];
		p->philos[i].print_lock = p->print_lock;
		p->philos[i].dead_lock = p->dead_lock;
		p->philos[i].meal_lock = p->meal_lock;
		p->philos[i].done_lock = p->done_lock;
		i++;
	}
	return (p);
}

static int	init_locks(t_program *p)
{
	p->print_lock = malloc(sizeof(pthread_mutex_t));
	if (!p->print_lock)
		return (1);
	p->dead_lock = malloc(sizeof(pthread_mutex_t));
	if (!p->dead_lock)
		return (1);
	p->meal_lock = malloc(sizeof(pthread_mutex_t));
	if (!p->meal_lock)
		return (1);
	p->done_lock = malloc(sizeof(pthread_mutex_t));
	if (!p->done_lock)
		return (1);
	pthread_mutex_init(p->print_lock, NULL);
	pthread_mutex_init(p->dead_lock, NULL);
	pthread_mutex_init(p->meal_lock, NULL);
	pthread_mutex_init(p->done_lock, NULL);
	return (0);
}

void	*init_program(int argc, char **argv)
{
	t_program	*p;

	p = malloc(sizeof(t_program));
	if (!p)
		return (NULL);
	if (init_locks(p))
	{
		free(p);
		return (NULL);
	}
	p->dead_flag = 0;
	p->done = 0;
	if (init_forks(p, ft_atoi(argv[1])) == NULL)
		return (NULL);
	if (init_philos(p, argc, argv) == NULL)
		return (NULL);
	p->meals = p->philos[0].nb_meals;
	p->total = p->philos[0].nb_philo;
	p->all_done = init_all_done(p);
	return (p);
}
