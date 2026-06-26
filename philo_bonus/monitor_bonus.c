#include "philo_bonus.h"

void	*monitor_routine(void *pointer)
{
	t_philo	*philo;
	t_data	*data;

	philo = (t_philo *)pointer;
	data = philo->data;
	while (1)
	{
		sem_wait(data->meal_lock);
		if ((get_current_time() - philo->last_meal_time) > data->time_to_die)
		{
			// Ölüm gerçekleştiği an ekrana basıyoruz
			sem_wait(data->print_lock);
			printf("%lld %d died\n", get_current_time() - data->start_time, philo->id);
			sem_post(data->meal_lock);
			// exit(1) vererek ana prosesteki waitpid'i uyandırıyoruz
			exit(1);
		}
		sem_post(data->meal_lock);
		usleep(1000); // İşlemciyi yormamak için küçük bir bekleme
	}
	return (NULL);
}