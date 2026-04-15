/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aybareic <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 02:18:56 by aybareic          #+#    #+#             */
/*   Updated: 2025/09/07 02:27:17 by aybareic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	prendre_separe_forks(t_philo *philosophe, pthread_mutex_t *premiere,
		pthread_mutex_t *seconde)
{
	pthread_mutex_lock(premiere);
	if (verifier_mort(philosophe->donnees))
	{
		pthread_mutex_unlock(premiere);
		return (0);
	}
	afficher_etat(philosophe, "has taken a fork", 0);
	if (philosophe->donnees->compte_philos == 1)
	{
		pthread_mutex_unlock(premiere);
		return (0);
	}
	pthread_mutex_lock(seconde);
	if (verifier_mort(philosophe->donnees))
	{
		pthread_mutex_unlock(seconde);
		pthread_mutex_unlock(premiere);
		return (0);
	}
	afficher_etat(philosophe, "has taken a fork", 0);
	return (1);
}

void	manger_routine(t_philo *philosophe)
{
	long long	temps_courant;

	temps_courant = temps_ms();
	pthread_mutex_lock(&philosophe->mutex_repas);
	philosophe->dernier_repas_temps = temps_courant;
	philosophe->repas_manges++;
	pthread_mutex_unlock(&philosophe->mutex_repas);
	afficher_etat(philosophe, "is eating", 0);
	dormir_precis(philosophe->donnees->temps_manger);
}

static int	verifier_fin_repas(t_philo *philosophe)
{
	int	repas;

	if (philosophe->donnees->nb_repas_max <= 0)
		return (0);
	pthread_mutex_lock(&philosophe->mutex_repas);
	repas = philosophe->repas_manges;
	pthread_mutex_unlock(&philosophe->mutex_repas);
	return (repas >= philosophe->donnees->nb_repas_max);
}

void	dormir_et_penser(t_philo *philosophe)
{
	long	tem_mang;
	long	tem_dorm;

	tem_mang = philosophe->donnees->temps_manger;
	tem_dorm = philosophe->donnees->temps_dormir;
	afficher_etat(philosophe, "is sleeping", 0);
	dormir_precis(philosophe->donnees->temps_dormir);
	if (!verifier_mort(philosophe->donnees))
	{
		afficher_etat(philosophe, "is thinking", 0);
		if (philosophe->donnees->compte_philos % 2 && tem_mang >= tem_dorm)
			dormir_precis(tem_mang);
	}
}

void	*routine_philosophe(void *arg)
{
	t_philo	*philosophe;

	philosophe = (t_philo *)arg;
	attendre_depart(philosophe->donnees);
	pthread_mutex_lock(&philosophe->mutex_repas);
	philosophe->dernier_repas_temps = philosophe->donnees->debut_temps;
	pthread_mutex_unlock(&philosophe->mutex_repas);
	commencer_decale(philosophe);
	while (!verifier_mort(philosophe->donnees))
	{
		if (!prendre_forks(philosophe))
			break ;
		manger_routine(philosophe);
		poser_forks(philosophe);
		if (verifier_mort(philosophe->donnees)
			|| verifier_fin_repas(philosophe))
			break ;
		dormir_et_penser(philosophe);
	}
	return (NULL);
}
