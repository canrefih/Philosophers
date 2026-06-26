/* ************************************************************************** */
/*                                                                            */
/*   By: recan <recan@student.codam.nl>                                        */
/*                                                                            */
/* ************************************************************************** */
#include "philo.h"

// Prints philosopher state in thread-safe manner
void	print_status(t_philo *philo, char *status)
{
	pthread_mutex_lock(&philo->data->print_lock);
	pthread_mutex_lock(&philo->data->dead_lock);
	if (philo->data->dead_flag && status[0] != 'd')
	{
		pthread_mutex_unlock(&philo->data->dead_lock);
		pthread_mutex_unlock(&philo->data->print_lock);
		return ;
	}
	pthread_mutex_unlock(&philo->data->dead_lock);
	printf("%lld %d %s\n", get_current_time() - philo->data->start_time,
		philo->id, status);
	pthread_mutex_unlock(&philo->data->print_lock);
}

// Returns whether simulation has finished
int	simulation_finished(t_data *data)
{
	int	res;

	pthread_mutex_lock(&data->dead_lock);
	res = data->dead_flag;
	pthread_mutex_unlock(&data->dead_lock);
	return (res);
}

// Sets the death flag
void	set_dead_flag(t_data *data)
{
	pthread_mutex_lock(&data->dead_lock);
	data->dead_flag = 1;
	pthread_mutex_unlock(&data->dead_lock);
}

// Cleans up all resources (memory and mutexes)
void	cleanup(t_data *data)
{
	int	i;

	if (!data)
		return ;
	i = -1;
	while (data->forks && ++i < data->nb_philos)
		pthread_mutex_destroy(&data->forks[i]);
	free(data->forks);
	pthread_mutex_destroy(&data->print_lock);
	pthread_mutex_destroy(&data->dead_lock);
	i = -1;
	while (data->philos && ++i < data->nb_philos)
		pthread_mutex_destroy(&data->philos[i].meal_lock);
	free(data->philos);
}
