/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gprunet <gprunet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/12 12:47:30 by gprunet           #+#    #+#             */
/*   Updated: 2024/12/09 12:32:39 by gprunet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H
# include <stdlib.h>
# include <pthread.h>
# include <stdio.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_philo
{
	pthread_t			thread;
	pthread_mutex_t		*r_forks;
	pthread_mutex_t		*l_forks;
	pthread_mutex_t		*print_lock;
	pthread_mutex_t		*dead_lock;
	pthread_mutex_t		*meal_lock;
	pthread_mutex_t		*done_lock;
	int					*dead;
	int					*done;
	unsigned long		last_meal;
	unsigned long		time_die;
	unsigned long		time_eat;
	unsigned long		time_sleep;
	unsigned long		start;
	int					id;
	int					nb_meals;
	int					nb_philo;
}		t_philo;

typedef struct s_program
{
	t_philo			*philos;
	pthread_mutex_t	*dead_lock;
	pthread_mutex_t	*print_lock;
	pthread_mutex_t	*meal_lock;
	pthread_mutex_t	*done_lock;
	pthread_mutex_t	*forks;
	int				*all_done;
	int				dead_flag;
	int				done;
	int				meals;
	int				total;
}		t_program;

void			*init_program(int argc, char **argv);
void			init_argv(t_program *p, int argc, char **argv, int i);
void			free_locks(t_program *p);
void			*monitoring(void *arg);
void			*routine(void *arg);
void			minus_meals(t_philo *p);
void			ft_usleep(unsigned long time, t_philo *p);
void			print_action(t_philo *p, char *str);
void			join_result(t_program *p, pthread_t monitor);
int				ft_atoi(const char *str);
int				check_init(t_program *p, int key);
int				check_single(t_philo *p);
int				check_create(t_philo *p);
int				check_all(int *all_done, t_program *p, int meals);
int				check_death(t_philo *p);
unsigned long	get_time(void);
unsigned long	r_time(unsigned long start);

#endif
