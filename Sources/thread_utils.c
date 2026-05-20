/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gprunet <gprunet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/02 15:33:57 by gprunet           #+#    #+#             */
/*   Updated: 2024/12/09 12:32:13 by gprunet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	minus_meals(t_philo *p)
{
	p->nb_meals--;
	if (p->nb_meals == 0)
	{
		pthread_mutex_lock(p->done_lock);
		*p->done = 1;
		pthread_mutex_unlock(p->done_lock);
	}
}

int	check_single(t_philo *p)
{
	if (p->nb_philo == 1)
	{
		printf("%ld philo 1 has taken a fork\n", r_time(p->start));
		ft_usleep(p->time_die, p);
		printf("%ld philo 1 died\n", r_time(p->start));
		return (1);
	}
	return (0);
}

void	join_result(t_program *p, pthread_t monitor)
{
	int	i;

	pthread_join(monitor, NULL);
	i = 0;
	while (i < p->philos[0].nb_philo)
	{
		pthread_join(p->philos[i].thread, NULL);
		i++;
	}
	if (p->done == 1)
		printf("All philos are done eating\n");
	else
		printf("A philo died\n");
}

int	check_create(t_philo *p)
{
	if (pthread_create(&p->thread, NULL, &routine, p) != 0)
	{
		printf("Error init thread\n");
		return (1);
	}
	return (0);
}
