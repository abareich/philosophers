/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aybareic <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 01:18:21 by aybareic          #+#    #+#             */
/*   Updated: 2025/09/07 02:14:16 by aybareic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	set_philo_forks(t_philo *philo, t_data *donnees, int i)
{
	int	right_index;

	philo->gauche_fourchette = &donnees->forks[i];
	right_index = (i + 1) % donnees->compte_philos;
	philo->droite_fourchette = &donnees->forks[right_index];
}

void	poser_forks(t_philo *philosophe)
{
	pthread_mutex_unlock(philosophe->gauche_fourchette);
	pthread_mutex_unlock(philosophe->droite_fourchette);
}

void	commencer_decale(t_philo *philosophe)
{
	t_data	*donnees;

	donnees = philosophe->donnees;
	if (donnees->compte_philos > 1)
	{
		if (philosophe->identifiant % 2)
			dormir_precis(1);
		else if (donnees->temps_manger > 10)
			dormir_precis(donnees->temps_manger / 10);
	}
}

int	prendre_forks(t_philo *philosophe)
{
	pthread_mutex_t	*premiere;
	pthread_mutex_t	*seconde;

	if (philosophe->gauche_fourchette > philosophe->droite_fourchette)
	{
		premiere = philosophe->droite_fourchette;
		seconde = philosophe->gauche_fourchette;
	}
	else
	{
		premiere = philosophe->gauche_fourchette;
		seconde = philosophe->droite_fourchette;
	}
	return (prendre_separe_forks(philosophe, premiere, seconde));
}

void	attendre_depart(t_data *donnees)
{
	while (!verifier_tous_commence(donnees))
		dormir_precis(1);
}
