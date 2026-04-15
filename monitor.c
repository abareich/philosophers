/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aybareic <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 02:18:24 by aybareic          #+#    #+#             */
/*   Updated: 2025/09/01 02:18:25 by aybareic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static int	verifier_tous_ont_mange(t_data *donnees)
{
	int	i;
	int	termine;

	if (donnees->nb_repas_max <= 0)
		return (0);
	termine = 0;
	i = 0;
	while (i < donnees->compte_philos)
	{
		pthread_mutex_lock(&donnees->philosophes[i].mutex_repas);
		if (donnees->philosophes[i].repas_manges >= donnees->nb_repas_max)
			termine++;
		pthread_mutex_unlock(&donnees->philosophes[i].mutex_repas);
		i++;
	}
	return (termine == donnees->compte_philos);
}

static int	verifier_mort_philosophe(t_data *donnees, int i)
{
	long long	temps_courant;
	long long	dernier_repas;
	long long	duree_depuis_repas;

	temps_courant = temps_ms();
	pthread_mutex_lock(&donnees->philosophes[i].mutex_repas);
	dernier_repas = donnees->philosophes[i].dernier_repas_temps;
	if (dernier_repas == 0)
		dernier_repas = donnees->debut_temps;
	duree_depuis_repas = temps_courant - dernier_repas;
	pthread_mutex_unlock(&donnees->philosophes[i].mutex_repas);
	if (duree_depuis_repas >= donnees->temps_mort)
	{
		definir_mort(donnees);
		afficher_etat(&donnees->philosophes[i], "died", 1);
		return (1);
	}
	return (0);
}

void	*routine_surveillance(void *arg)
{
	t_data	*donnees;
	int		i;

	donnees = (t_data *)arg;
	while (!verifier_mort(donnees))
	{
		if (verifier_tous_ont_mange(donnees))
		{
			definir_mort(donnees);
			return (NULL);
		}
		i = 0;
		while (i < donnees->compte_philos && !verifier_mort(donnees))
		{
			if (verifier_mort_philosophe(donnees, i))
				return (NULL);
			i++;
		}
		dormir_precis(1);
	}
	return (NULL);
}
