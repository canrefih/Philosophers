/* ************************************************************************** */
/*                                                                            */
/*   By: recan <recan@student.codam.nl>                                        */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>
# include <stddef.h>

typedef struct s_data	t_data;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	size_t			last_meal_time;
	int				left_fork;
	int				right_fork;
	pthread_t		thread;
	pthread_mutex_t	meal_lock;
	t_data			*data;
}	t_philo;

struct s_data
{
	int				nb_philos;
	size_t			time_to_die;
	size_t			time_to_eat;
	size_t			time_to_sleep;
	int				must_eat_count;
	int				dead_flag;
	long long		start_time;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_lock;
	pthread_mutex_t	dead_lock;
	t_philo			*philos;
};

int			ft_atoi(const char	*nptr);
int			check_args(int ac, char **av);
void		init_data(t_data *data, int ac, char **av);
int			init_simulation(t_data *data);
void		init_philos(t_data *data);
long long	get_current_time(void);
void		ft_usleep(size_t milliseconds, t_data *data);
int			start_simulation(t_data *data);
void		*philo_routine(void *pointer);
void		print_status(t_philo *philo, char *status);
int			eat_routine(t_philo *philo);
int			take_forks(t_philo *philo);
int			lock_fork(t_philo *philo, int fork_id);
int			check_death(t_data *data);
int			simulation_finished(t_data *data);
void		set_dead_flag(t_data *data);
void		cleanup(t_data *data);
int			check_full(t_data *data);

#endif