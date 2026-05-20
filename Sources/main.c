/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gprunet <gprunet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/12 12:46:54 by gprunet           #+#    #+#             */
/*   Updated: 2024/12/04 14:15:14 by gprunet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	final_free(t_program *p)
{
	int	i;

	i = 0;
	while (i < p->philos->nb_philo)
	{
		pthread_mutex_destroy(&p->forks[i]);
		i++;
	}
	pthread_mutex_destroy(p->dead_lock);
	pthread_mutex_destroy(p->print_lock);
	pthread_mutex_destroy(p->meal_lock);
	pthread_mutex_destroy(p->done_lock);
	free(p->dead_lock);
	free(p->print_lock);
	free(p->meal_lock);
	free(p->done_lock);
	free(p->all_done);
	free(p->philos);
	free(p->forks);
	free(p);
}

static int	init_thread(t_program *p)
{
	pthread_t	monitor;
	int			i;

	if (check_single(&p->philos[0]))
		return (0);
	if (pthread_create(&monitor, NULL, &monitoring, p))
		return (1);
	i = 0;
	while (i < p->philos[0].nb_philo)
	{
		if (check_create(&p->philos[i]) != 0)
		{
			printf("Error init thread\n");
			return (1);
		}
		i++;
	}
	join_result(p, monitor);
	return (0);
}

static int	check_args(int argc, char **argv)
{
	int	i;
	int	j;

	i = 1;
	if (argc != 5 && argc != 6)
		return (1);
	while (i < argc)
	{
		j = 0;
		while (argv[i][j])
		{
			if (argv[i][j] < '0' || argv[i][j] > '9')
				return (1);
			j++;
		}
		if (ft_atoi(argv[i]) <= 0)
			return (1);
		i++;
	}
	return (0);
}

int	main(int argc, char **argv)
{
	t_program	*p;

	if (check_args(argc, argv))
	{
		printf("Error args\n");
		return (1);
	}
	p = init_program(argc, argv);
	if (!p)
	{
		printf("Error prog\n");
		return (1);
	}
	if (init_thread(p))
	{
		printf("Error thread\n");
		return (1);
	}
	final_free(p);
	return (0);
}
