/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aybareic <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 02:19:29 by aybareic          #+#    #+#             */
/*   Updated: 2025/09/01 02:19:35 by aybareic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

# define SUCCES 0
# define ERR_ARGUMENTS 1
# define ERR_ALLOCATION 2
# define ERR_MUTEX 3
# define ERR_THREAD 4

/* états */
# define PENSER 0
# define MANGER 1
# define DORMIR 2
# define MORT 3
# define FOURCHETTE 4

typedef struct s_donnees
{
	int					compte_philos;
	int					temps_mort;
	int					temps_manger;
	int					temps_dormir;
	int					nb_repas_max;
	int					quelqu_un_mort;
	pthread_mutex_t		*forks;
	pthread_mutex_t		mutex_mort;
	pthread_mutex_t		mutex_affichage;
	pthread_mutex_t		mutex_depart;
	struct s_philosophe	*philosophes;
	long long			debut_temps;
	int					tous_commence;
}						t_data;

typedef struct s_philosophe
{
	int					identifiant;
	pthread_t			thread;
	pthread_mutex_t		*gauche_fourchette;
	pthread_mutex_t		*droite_fourchette;
	long long			dernier_repas_temps;
	int					repas_manges;
	pthread_mutex_t		mutex_repas;
	t_data				*donnees;
}						t_philo;

/* Prototypes */
int						initialiser_simulation(t_data *donnees,
							int compte_arguments, char **arguments);
int						parser_arguments(t_data *donnees, int compte_arguments,
							char **arguments);
void					nettoyer_simulation(t_data *donnees);
void					*routine_philosophe(void *arg);
void					*routine_surveillance(void *arg);
void					afficher_etat(t_philo *philosophe, char *etat,
							int force);
int						lancer_simulation(t_data *donnees);
long long				temps_ms(void);
void					dormir_precis(long ms);
int						verifier_mort(t_data *donnees);
void					definir_mort(t_data *donnees);
int						verifier_tous_commence(t_data *donnees);
void					definir_tous_commence(t_data *donnees);
void					attendre_depart(t_data *donnees);
void					commencer_decale(t_philo *philosophe);
int						prendre_forks(t_philo *philosophe);
void					poser_forks(t_philo *philosophe);
void					manger_routine(t_philo *philosophe);
void					dormir_et_penser(t_philo *philosophe);
int						valider_input(char **av);
int						ft_atoi(const char *str);
int						valider_arguments(t_data *donnees);
void					detruire_mutexes(t_data *donnees);
void					set_philo_forks(t_philo *philo, t_data *donnees, int i);
int						prendre_separe_forks(t_philo *philosophe,
							pthread_mutex_t *premiere,
							pthread_mutex_t *seconde);

#endif
