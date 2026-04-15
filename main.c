/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aybareic <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 02:18:15 by aybareic          #+#    #+#             */
/*   Updated: 2025/09/01 02:18:17 by aybareic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	main(int ac, char **av)
{
	t_data	donnees;
	int		status;

	if (valider_input(av))
	{
		printf("Invalid arguments\n");
		return (ERR_ARGUMENTS);
	}
	status = initialiser_simulation(&donnees, ac, av);
	if (status != SUCCES)
		return (status);
	status = lancer_simulation(&donnees);
	if (status != SUCCES)
		return (status);
	nettoyer_simulation(&donnees);
	return (0);
}
