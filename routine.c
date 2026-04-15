/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aybareic <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 02:18:49 by aybareic          #+#    #+#             */
/*   Updated: 2025/09/01 02:18:51 by aybareic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	lancer_simulation(t_data *donnees)
{
	pthread_t	thread_surveillance;
	int			i;

	i = 0;
	while (i < donnees->compte_philos)
	{
		pthread_create(&donnees->philosophes[i].thread, NULL,
			routine_philosophe, &donnees->philosophes[i]);
		i++;
	}
	donnees->debut_temps = temps_ms();
	definir_tous_commence(donnees);
	pthread_create(&thread_surveillance, NULL, routine_surveillance, donnees);
	i = 0;
	while (i < donnees->compte_philos)
	{
		pthread_join(donnees->philosophes[i].thread, NULL);
		i++;
	}
	pthread_join(thread_surveillance, NULL);
	return (0);
}
