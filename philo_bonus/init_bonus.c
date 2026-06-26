#include "philo_bonus.h"

// Basit atoi ve doğrulama fonksiyonları (Zorunlu kısımdaki mantığın aynısı)
static int	ft_atoi_check(const char *str)
{
	long long	res;
	int			i;

	res = 0;
	i = 0;
	if (str[i] == '+')
		i++;
	if (!str[i])
		return (-1);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (-1);
		res = res * 10 + (str[i] - '0');
		if (res > 2147483647)
			return (-1);
		i++;
	}
	return ((int)res);
}

static void	clean_semaphores(void)
{
	// Eski çökmelerden kalan semaforları işletim sisteminden temizliyoruz
	sem_unlink("/philo_forks");
	sem_unlink("/philo_print");
	sem_unlink("/philo_meal");
}

int	init_data(t_data *data, int argc, char **argv)
{
	int	i;

	data->nb_philos = ft_atoi_check(argv[1]);
	data->time_to_die = ft_atoi_check(argv[2]);
	data->time_to_eat = ft_atoi_check(argv[3]);
	data->time_to_sleep = ft_atoi_check(argv[4]);
	data->must_eat_count = -1;
	if (argc == 6)
	{
		data->must_eat_count = ft_atoi_check(argv[5]);
		if (data->must_eat_count <= 0)
			return (0);
	}
	if (data->nb_philos <= 0 || data->time_to_die <= 0 
		|| data->time_to_eat <= 0 || data->time_to_sleep <= 0)
		return (0);

	data->philos = malloc(sizeof(t_philo) * data->nb_philos);
	if (!data->philos)
		return (0);

	// Adlandırılmış semaforları (Named Semaphores) oluşturuyoruz
	// O_CREAT: Yoksa yarat, 0644: Okuma/Yazma izinleri
	data->forks = sem_open("/philo_forks", O_CREAT, 0644, data->nb_philos); // Çatal sayısı kadar counter
	data->print_lock = sem_open("/philo_print", O_CREAT, 0644, 1);          // Binary semafor (Muteks gibi)
	data->meal_lock = sem_open("/philo_meal", O_CREAT, 0644, 1);           // Binary semafor

	if (data->forks == SEM_FAILED || data->print_lock == SEM_FAILED || data->meal_lock == SEM_FAILED)
		return (0);

	clean_semaphores();

	i = 0;
	while (i < data->nb_philos)
	{
		data->philos[i].id = i + 1;
		data->philos[i].meals_eaten = 0;
		data->philos[i].last_meal_time = 0;
		data->philos[i].data = data;
		i++;
	}
	return (1);
}