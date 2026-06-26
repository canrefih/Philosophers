/* ************************************************************************** */
/*                                                                            */
/*   By: recan <recan@student.codam.nl>                                        */
/*                                                                            */
/* ************************************************************************** */
#include "philo.h"

// Creates threads and runs main loop
int	start_simulation(t_data *data)
{
	int	i;

	i = -1;
	data->start_time = get_current_time();
	while (++i < data->nb_philos)
	{
		data->philos[i].last_meal_time = data->start_time;
		if (pthread_create(&data->philos[i].thread, NULL, &philo_routine,
				&data->philos[i]))
			return (0);
	}
	while (1)
	{
		if (check_death(data) || check_full(data))
			break ;
		usleep(500);
	}
	i = -1;
	while (++i < data->nb_philos)
		pthread_join(data->philos[i].thread, NULL);
	return (1);
}

// Philosopher's eating routine: takes forks, eats, releases forks
int	eat_routine(t_philo *philo)
{
	t_data	*data;

	data = philo->data;
	if (simulation_finished(data))
		return (0);
	if (!take_forks(philo))
		return (0);
	print_status(philo, "is eating");
	pthread_mutex_lock(&philo->meal_lock);
	philo->last_meal_time = get_current_time();
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->meal_lock);
	ft_usleep(data->time_to_eat, data);
	if (philo->id % 2 == 0)
	{
		pthread_mutex_unlock(&data->forks[philo->left_fork]);
		pthread_mutex_unlock(&data->forks[philo->right_fork]);
	}
	else
	{
		pthread_mutex_unlock(&data->forks[philo->right_fork]);
		pthread_mutex_unlock(&data->forks[philo->left_fork]);
	}
	return (1);
}

// Takes forks based on philosopher id (even: right->left, odd: left->right)
int	take_forks(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		if (!lock_fork(philo, philo->right_fork))
			return (0);
		if (!lock_fork(philo, philo->left_fork))
			return (0);
	}
	else
	{
		if (!lock_fork(philo, philo->left_fork))
			return (0);
		if (!lock_fork(philo, philo->right_fork))
			return (0);
	}
	return (1);
}

// Locks a single fork and handles single philosopher case
int	lock_fork(t_philo *philo, int fork_id)
{
	t_data	*data;

	data = philo->data;
	pthread_mutex_lock(&data->forks[fork_id]);
	print_status(philo, "has taken a fork");
	if (data->nb_philos == 1)
	{
		ft_usleep(data->time_to_die, data);
		pthread_mutex_unlock(&data->forks[fork_id]);
		return (0);
	}
	return (1);
}

// Checks if any philosopher has died
int	check_death(t_data *data)
{
	int			i;
	long long	now;

	i = 0;
	while (i < data->nb_philos)
	{
		pthread_mutex_lock(&data->philos[i].meal_lock);
		now = get_current_time();
		if ((now - data->philos[i].last_meal_time) >= data->time_to_die)
		{
			print_status(&data->philos[i], "died");
			set_dead_flag(data);
			pthread_mutex_unlock(&data->philos[i].meal_lock);
			return (1);
		}
		pthread_mutex_unlock(&data->philos[i].meal_lock);
		i++;
	}
	return (0);
}
