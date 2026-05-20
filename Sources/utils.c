/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hehe <hehe@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/11 21:04:24 by gprunet           #+#    #+#             */
/*   Updated: 2024/12/05 15:58:09 by hehe             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_atoi(const char *str)
{
	int		sign;
	long	res;

	sign = 1;
	res = 0;
	while ((*str > 8 && *str < 14) || *str == 32)
		str++;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			sign = sign * -1;
		str++;
	}
	while (*str > 47 && *str < 58)
		res = res * 10 + (*str++ - 48);
	return (res * sign);
}

void	print_action(t_philo *p, char *str)
{
	pthread_mutex_lock(p->print_lock);
	printf("%lu Philo %d %s\n", r_time(p->start), p->id, str);
	pthread_mutex_unlock(p->print_lock);
}

unsigned long	r_time(unsigned long start)
{
	return (get_time() - start);
}

unsigned long	get_time(void)
{
	struct timeval	u_time;
	unsigned long	total;
	unsigned long	sec;
	unsigned long	usec;

	gettimeofday(&u_time, NULL);
	sec = (u_time.tv_sec * 1000);
	usec = (u_time.tv_usec / 1000);
	total = sec + usec;
	return (total);
}

void	ft_usleep(unsigned long time, t_philo *p)
{
	unsigned long	start;

	start = get_time();
	while ((get_time() - start) < time)
	{
		if (check_death(p) == 1)
			return ;
		usleep(500);
	}
}
