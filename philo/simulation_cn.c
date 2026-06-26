/* ************************************************************************** */
/*                                                                            */
/*   By: recan <recan@student.codam.nl>                                        */
/*                                                                            */
/* ************************************************************************** */
#include "philo.h"

// Checks if all philosophers have eaten enough
int	check_full(t_data *data)
{
	int	i;
	int	full_philos;

	if (data->must_eat_count == -1)
		return (0);
	i = 0;
	full_philos = 0;
	while (i < data->nb_philos)
	{
		pthread_mutex_lock(&data->philos[i].meal_lock);
		if (data->philos[i].meals_eaten >= data->must_eat_count)
			full_philos++;
		pthread_mutex_unlock(&data->philos[i].meal_lock);
		i++;
	}
	if (full_philos == data->nb_philos)
	{
		set_dead_flag(data);
		return (1);
	}
	return (0);
}

// Philosopher's main thread routine
void	*philo_routine(void *pointer)
{
	t_philo	*philo;

	philo = (t_philo *)pointer;
	if (philo->id % 2 != 0)
		usleep(1000);
	while (!simulation_finished(philo->data))
	{
		eat_routine(philo);
		if (simulation_finished(philo->data))
			break ;
		print_status(philo, "is sleeping");
		ft_usleep(philo->data->time_to_sleep, philo->data);
		if (simulation_finished(philo->data))
			break ;
		print_status(philo, "is thinking");
		usleep(500);
	}
	return (NULL);
}
