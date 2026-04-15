/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aybareic <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 02:17:56 by aybareic          #+#    #+#             */
/*   Updated: 2025/09/01 02:17:59 by aybareic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	detruire_mutexes(t_data *donnees)
{
	int	i;

	if (donnees->forks)
	{
		i = 0;
		while (i < donnees->compte_philos)
		{
			pthread_mutex_destroy(&donnees->forks[i]);
			i++;
		}
		free(donnees->forks);
		donnees->forks = NULL;
	}
	pthread_mutex_destroy(&donnees->mutex_mort);
	pthread_mutex_destroy(&donnees->mutex_affichage);
	pthread_mutex_destroy(&donnees->mutex_depart);
}

void	nettoyer_simulation(t_data *donnees)
{
	int	i;

	detruire_mutexes(donnees);
	if (donnees->philosophes)
	{
		i = 0;
		while (i < donnees->compte_philos)
		{
			pthread_mutex_destroy(&donnees->philosophes[i].mutex_repas);
			i++;
		}
		free(donnees->philosophes);
	}
}
