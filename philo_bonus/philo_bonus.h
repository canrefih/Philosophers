#ifndef PHILO_BONUS_H
#define PHILO_BONUS_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <signal.h>
#include <pthread.h>
#include <semaphore.h>
#include <fcntl.h>

struct s_data;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long long		last_meal_time;
	pid_t			pid;             // Her filozofun kendi proses ID'si
	pthread_t		monitor;         // Her filozofun KENDİ ölümünü izleyen thread
	struct s_data	*data;
}	t_philo;

typedef struct s_data
{
	int				nb_philos;
	long long		time_to_die;
	long long		time_to_eat;
	long long		time_to_sleep;
	int				must_eat_count;
	long long		start_time;
	
	// Semaforlar (Mutekslerin yerini alıyor)
	sem_t			*forks;          // Ortak çatal havuzu semaforu
	sem_t			*print_lock;     // Ekrana basma sırasını koruyan semafor
	sem_t			*meal_lock;      // last_meal_time koruması (Veri yarışı engellemek için)
	
	t_philo			*philos;
}	t_data;

// --- UTILS & PARSING ---
long long	get_current_time(void);
void		ft_usleep(long long time_in_ms);
int			init_data(t_data *data, int argc, char **argv);

// --- SIMULATION ---
void		start_simulation(t_data *data);
void		*monitor_routine(void *pointer);

#endif