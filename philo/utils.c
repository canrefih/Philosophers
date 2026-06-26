/* ************************************************************************** */
/*                                                                            */
/*   By: recan <recan@student.codam.nl>                                        */
/*                                                                            */
/* ************************************************************************** */
#include "philo.h"

int	ft_atoi(const char	*nptr)
{
	int	i;
	int	result;
	int	sign;

	i = 0;
	result = 0;
	sign = 1;
	while (nptr[i] == ' ' || nptr[i] == '\t' || nptr[i] == '\n'
		|| nptr[i] == '\r' || nptr[i] == '\v' || nptr[i] == '\f')
	{
		i++;
	}
	if (nptr[i] == '+' || nptr[i] == '-')
	{
		if (nptr[i] == '-')
			sign *= -1;
		i++;
	}
	while (nptr[i] && nptr[i] >= '0' && nptr[i] <= '9')
	{
		result = result * 10 + (nptr[i] - '0');
		i++;
	}
	return (result * sign);
}

// Returns current time in milliseconds
long long	get_current_time(void)
{
	struct timeval	time;

	if (gettimeofday(&time, NULL) == -1)
		write(2, "gettimeofday() error\n", 21);
	return ((time.tv_sec * 1000) + (time.tv_usec / 1000));
}

// Waits for given duration, exits early if simulation ends
void	ft_usleep(size_t milliseconds, t_data *data)
{
	long long	start_time;

	start_time = get_current_time();
	while ((get_current_time() - start_time) < (long long)milliseconds)
	{
		if (simulation_finished(data))
			break ;
		usleep(500);
	}
}
