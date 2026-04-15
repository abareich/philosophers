/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aybareic <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 02:19:04 by aybareic          #+#    #+#             */
/*   Updated: 2025/09/01 02:19:06 by aybareic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	dormir_precis(long ms)
{
	long long	debut;
	long long	epasse;
	long long	restant;

	debut = temps_ms();
	while (1)
	{
		epasse = temps_ms() - debut;
		restant = ms - epasse;
		if (restant <= 0)
			break ;
		if (restant > 10)
			usleep(1000);
		else
			usleep(restant * 1000);
	}
}

void	afficher_etat(t_philo *philosophe, char *etat, int force)
{
	pthread_mutex_lock(&philosophe->donnees->mutex_affichage);
	if (!verifier_mort(philosophe->donnees) || force)
		printf("%lld %d %s\n", temps_ms() - philosophe->donnees->debut_temps,
			philosophe->identifiant, etat);
	pthread_mutex_unlock(&philosophe->donnees->mutex_affichage);
}

int	verifier_mort(t_data *donnees)
{
	int	est_mort;

	pthread_mutex_lock(&donnees->mutex_mort);
	est_mort = donnees->quelqu_un_mort;
	pthread_mutex_unlock(&donnees->mutex_mort);
	return (est_mort);
}

void	definir_mort(t_data *donnees)
{
	pthread_mutex_lock(&donnees->mutex_mort);
	donnees->quelqu_un_mort = 1;
	pthread_mutex_unlock(&donnees->mutex_mort);
}

int	verifier_tous_commence(t_data *donnees)
{
	int	commence;

	pthread_mutex_lock(&donnees->mutex_depart);
	commence = donnees->tous_commence;
	pthread_mutex_unlock(&donnees->mutex_depart);
	return (commence);
}
