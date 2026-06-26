#include "philo_bonus.h"

static void	close_and_unlink_semaphores(t_data *data)
{
	if (data->forks && data->forks != SEM_FAILED)
		sem_close(data->forks);
	if (data->print_lock && data->print_lock != SEM_FAILED)
		sem_close(data->print_lock);
	if (data->meal_lock && data->meal_lock != SEM_FAILED)
		sem_close(data->meal_lock);
	
	// Ana proses sistemden bu isimleri siler. Linux çocukların haklarını da 
	// parent üzerinden temizlemiş olur.
	sem_unlink("/philo_forks");
	sem_unlink("/philo_print");
	sem_unlink("/philo_meal");
}

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc != 5 && argc != 6)
	{
		write(2, "Error: Wrong number of arguments\n", 33);
		return (1);
	}
	memset(&data, 0, sizeof(t_data));
	if (!init_data(&data, argc, argv))
	{
		write(2, "Error: Initialization failed\n", 29);
		if (data.philos)
			free(data.philos);
		return (1);
	}
	start_simulation(&data);
	close_and_unlink_semaphores(&data);
	free(data.philos);
	return (0);
}