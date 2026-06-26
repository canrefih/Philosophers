/* ************************************************************************** */
/*                                                                            */
/*   By: recan <recan@student.codam.nl>                                        */
/*                                                                            */
/* ************************************************************************** */
#include "philo.h"

// Validates arguments: count and content
int	check_args(int ac, char **av)
{
	int	i;
	int	j;

	if (ac < 5 || ac > 6)
		return (printf("Error: Wrong number of arguments!\n"), 0);
	i = 1;
	while (i < ac)
	{
		j = 0;
		if (av[i][j] == '+')
			j++;
		if (!av[i][j])
			return (printf("Error: Invalid digit format!\n"), 0);
		while (av[i][j])
		{
			if (av[i][j] < '0' || av[i][j] > '9')
				return (printf("Error: Only positive digits allowed!\n"), 0);
			j++;
		}
		i++;
	}
	return (1);
}

int	check_args_cn(int ac, char **av)
{
	if (ft_atoi(av[1]) <= 0 || ft_atoi(av[1]) > 200)
		return (printf("Error: Philosopher count must be between 1 and 200\n"),
			0);
	if (ft_atoi(av[2]) <= 0 || ft_atoi(av[3]) <= 0 || ft_atoi(av[4]) <= 0)
		return (printf("Error: Time values must be greater than 0!\n"), 0);
	if (ac == 6 && ft_atoi(av[5]) <= 0)
		return (printf("Error: Must eat count must be greater than 0!\n"), 0);
	return (1);
}

int	main(int ac, char **av)
{
	t_data	data;

	if (!check_args(ac, av))
		return (1);
	if (!check_args_cn(ac, av))
		return (1);
	init_data(&data, ac, av);
	if (!init_simulation(&data))
		return (printf("Error: Memory allocation failed!\n"), 1);
	if (!start_simulation(&data))
	{
		cleanup(&data);
		return (1);
	}
	cleanup(&data);
	return (0);
}
