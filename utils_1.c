/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aybareic <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 01:18:11 by aybareic          #+#    #+#             */
/*   Updated: 2025/09/02 01:18:12 by aybareic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	valider_arguments(t_data *donnees)
{
	if (donnees->compte_philos < 1)
		return (ERR_ARGUMENTS);
	if (donnees->temps_mort < 1 || donnees->temps_manger < 1
		|| donnees->temps_dormir < 1)
		return (ERR_ARGUMENTS);
	return (SUCCES);
}

int	valider_input(char **av)
{
	int	i;
	int	j;

	i = 1;
	while (av[i])
	{
		j = 0;
		if (av[i][j] == '+')
			j++;
		while (av[i][j])
		{
			if (av[i][j] > '9' || av[i][j] < '0')
				return (ERR_ARGUMENTS);
			j++;
		}
		i++;
	}
	return (SUCCES);
}

int	ft_atoi(const char *str)
{
	int	result;

	result = 0;
	while (*str == ' ' || (*str >= 9 && *str <= 13))
		str++;
	if (*str == '+')
		str++;
	while (*str >= '0' && *str <= '9')
	{
		result = result * 10 + (*str - '0');
		str++;
	}
	return (result);
}

long long	temps_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000LL) + (tv.tv_usec / 1000));
}

void	definir_tous_commence(t_data *donnees)
{
	pthread_mutex_lock(&donnees->mutex_depart);
	donnees->tous_commence = 1;
	pthread_mutex_unlock(&donnees->mutex_depart);
}
