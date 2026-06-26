#include "philo_bonus.h"

// Filozofun durumunu ekrana güvenli bir şekilde basma fonksiyonu
static void	print_status(t_philo *philo, const char *status)
{
	sem_wait(philo->data->print_lock);
	printf("%lld %d %s\n", get_current_time() - philo->data->start_time,
		philo->id, status);
	if (status[0] != 'd')
		sem_post(philo->data->print_lock);
}

// Her bir filozof çocuk prosesinin (Child Process) yaşam döngüsü
static void	philosopher_routine(t_philo *philo)
{
	t_data	*data;

	data = philo->data;
	sem_wait(data->meal_lock);
	philo->last_meal_time = data->start_time;
	sem_post(data->meal_lock);
	if (pthread_create(&philo->monitor, NULL, &monitor_routine, philo) != 0)
		exit(1);
	pthread_detach(philo->monitor);
	if (philo->id % 2 == 0)
		ft_usleep(data->time_to_eat / 2);
	while (1)
	{
		sem_wait(data->forks);
		print_status(philo, "has taken a fork");
		sem_wait(data->forks);
		print_status(philo, "has taken a fork");
		print_status(philo, "is eating");
		sem_wait(data->meal_lock);
		philo->last_meal_time = get_current_time();
		philo->meals_eaten++;
		sem_post(data->meal_lock);
		ft_usleep(data->time_to_eat);
		sem_post(data->forks);
		sem_post(data->forks);
		if (data->must_eat_count != -1 && philo->meals_eaten >= data->must_eat_count)
			exit(0);
		print_status(philo, "is sleeping");
		ft_usleep(data->time_to_sleep);
		print_status(philo, "is thinking");
	}
}

// Ana prosesin (Parent) bir ölüm veya bitiş anında tüm çocukları sonlandırma fonksiyonu
static void	kill_all_philos(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_philos)
	{
		if (data->philos[i].pid > 0)
			kill(data->philos[i].pid, SIGKILL); // Tüm çocuk proseslere ölüm sinyali gönder
		i++;
	}
}

void	start_simulation(t_data *data)
{
	int	i;
	int	status;

	data->start_time = get_current_time();
	i = 0;
	while (i < data->nb_philos)
	{
		data->philos[i].pid = fork();
		if (data->philos[i].pid < 0)
		{
			kill_all_philos(data);
			return ;
		}
		if (data->philos[i].pid == 0) // Çocuk prosesin içi
			philosopher_routine(&data->philos[i]);
		i++;
	}
	i = 0;
	while (i < data->nb_philos)
	{
		waitpid(-1, &status, 0);
		if (WIFEXITED(status) && WEXITSTATUS(status) == 1)
		{
			kill_all_philos(data);
			break ;
		}
		i++;
	}
}
