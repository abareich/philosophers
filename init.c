/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aybareic <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 02:18:05 by aybareic          #+#    #+#             */
/*   Updated: 2025/09/01 02:18:07 by aybareic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	parser_arguments(t_data *donnees, int ac, char **av)
{
	if (ac != 5 && ac != 6)
	{
		printf("Usage: ./philo nb_philos time_to_die time_to_eat ");
		printf("time_to_sleep [max_meals]\n");
		return (ERR_ARGUMENTS);
	}
	donnees->compte_philos = ft_atoi(av[1]);
	donnees->temps_mort = ft_atoi(av[2]);
	donnees->temps_manger = ft_atoi(av[3]);
	donnees->temps_dormir = ft_atoi(av[4]);
	if (ac == 6)
		donnees->nb_repas_max = ft_atoi(av[5]);
	else
		donnees->nb_repas_max = -1;
	return (valider_arguments(donnees));
}

static int	initialiser_forks(t_data *donnees)
{
	int	i;

	donnees->forks = malloc(sizeof(pthread_mutex_t) * donnees->compte_philos);
	if (!donnees->forks)
		return (ERR_ALLOCATION);
	i = 0;
	while (i < donnees->compte_philos)
	{
		if (pthread_mutex_init(&donnees->forks[i], NULL) != 0)
		{
			while (--i >= 0)
				pthread_mutex_destroy(&donnees->forks[i]);
			free(donnees->forks);
			pthread_mutex_destroy(&donnees->mutex_mort);
			pthread_mutex_destroy(&donnees->mutex_affichage);
			pthread_mutex_destroy(&donnees->mutex_depart);
			return (ERR_MUTEX);
		}
		i++;
	}
	return (SUCCES);
}

static int	initialiser_mutexes(t_data *donnees)
{
	if (pthread_mutex_init(&donnees->mutex_mort, NULL) != 0)
		return (ERR_MUTEX);
	if (pthread_mutex_init(&donnees->mutex_affichage, NULL) != 0)
	{
		pthread_mutex_destroy(&donnees->mutex_mort);
		return (ERR_MUTEX);
	}
	if (pthread_mutex_init(&donnees->mutex_depart, NULL) != 0)
	{
		pthread_mutex_destroy(&donnees->mutex_mort);
		pthread_mutex_destroy(&donnees->mutex_affichage);
		return (ERR_MUTEX);
	}
	if (initialiser_forks(donnees) != SUCCES)
		return (ERR_MUTEX);
	return (SUCCES);
}

static int	initialiser_philosophes(t_data *donnees)
{
	int	i;

	donnees->philosophes = malloc(sizeof(t_philo) * donnees->compte_philos);
	if (!donnees->philosophes)
		return (ERR_ALLOCATION);
	i = 0;
	while (i < donnees->compte_philos)
	{
		donnees->philosophes[i].identifiant = i + 1;
		donnees->philosophes[i].repas_manges = 0;
		donnees->philosophes[i].dernier_repas_temps = 0;
		donnees->philosophes[i].donnees = donnees;
		if (pthread_mutex_init(&donnees->philosophes[i].mutex_repas, NULL) != 0)
		{
			while (--i >= 0)
				pthread_mutex_destroy(&donnees->philosophes[i].mutex_repas);
			detruire_mutexes(donnees);
			return (free(donnees->philosophes), ERR_MUTEX);
		}
		set_philo_forks(&donnees->philosophes[i], donnees, i);
		i++;
	}
	return (SUCCES);
}

int	initialiser_simulation(t_data *donnees, int ac, char **av)
{
	int	status;

	donnees->quelqu_un_mort = 0;
	donnees->tous_commence = 0;
	status = parser_arguments(donnees, ac, av);
	if (status != SUCCES)
		return (status);
	status = initialiser_mutexes(donnees);
	if (status != SUCCES)
		return (status);
	status = initialiser_philosophes(donnees);
	if (status != SUCCES)
		return (status);
	return (SUCCES);
}
