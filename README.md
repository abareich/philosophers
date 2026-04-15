# philo - Resume du projet

**Resume**
Ce projet consiste a simuler le probleme des philosophes avec des threads POSIX et des mutex. Chaque philosophe alterne entre manger, dormir et penser, tandis qu'un thread de surveillance verifie en permanence si un philosophe meurt ou si tous ont atteint le nombre de repas demande.

**Exigences**
- Implementer une simulation multithread en C avec `pthread`.
- Proteger les fourchettes avec des `pthread_mutex_t`.
- Afficher les etats avec le bon timestamp en millisecondes.
- Arreter la simulation des qu'un philosophe meurt.
- Gerer l'argument optionnel `number_of_times_each_philosopher_must_eat`.

**Arguments du programme**
- `number_of_philosophers`
- `time_to_die`
- `time_to_eat`
- `time_to_sleep`
- `[number_of_times_each_philosopher_must_eat]`

**Structure de la simulation**
- Une structure globale `t_data` contient les parametres, le tableau des fourchettes, les mutex globaux, le temps de depart et le tableau des philosophes.
- Chaque `t_philo` contient son identifiant, son thread, ses deux fourchettes, le temps du dernier repas, le nombre de repas manges et un mutex pour proteger ses donnees de repas.
- Un thread est cree par philosophe, puis un thread supplementaire sert de moniteur.

**Strategie utilisee dans ton code**
- **Depart synchronise**: tous les philosophes attendent que `tous_commence` passe a 1 avant de commencer reellement la routine.
- **Debut decale**: `commencer_decale()` retarde legerement certains philosophes pour eviter que tout le monde se jette sur les fourchettes au meme moment.
- **Ordre fixe de prise des fourchettes**: dans `prendre_forks()`, chaque philosophe verrouille d'abord la fourchette dont l'adresse memoire est la plus petite, puis la seconde. Cette regle casse l'attente circulaire et evite le deadlock classique.
- **Cas d'un seul philosophe**: si la simulation contient un seul philosophe, il prend une fourchette puis ne peut pas prendre la seconde. Le moniteur detecte ensuite sa mort normalement.
- **Surveillance separee**: `routine_surveillance()` verifie la mort en comparant le temps courant avec `dernier_repas_temps`, et arrete aussi la simulation quand tous les repas requis sont atteints.

**Cycle d'un philosophe**
1. Attendre le signal de depart.
2. Initialiser `dernier_repas_temps`.
3. Prendre les deux fourchettes.
4. Mettre a jour l'heure du dernier repas et incrementer le compteur.
5. Manger pendant `time_to_eat`.
6. Reposer les fourchettes.
7. Dormir pendant `time_to_sleep`.
8. Penser, puis recommencer tant qu'aucune mort n'est detectee.

**Gestion de la concurrence**
- `mutex_mort` protege l'etat global de fin de simulation.
- `mutex_affichage` garantit que les messages ne se melangent pas.
- `mutex_depart` synchronise le demarrage.
- `mutex_repas` protege `dernier_repas_temps` et `repas_manges` pour chaque philosophe.

**Precision temporelle**
- `temps_ms()` recupere le temps courant en millisecondes avec `gettimeofday`.
- `dormir_precis()` utilise une boucle avec `usleep` pour obtenir un sommeil plus propre qu'un simple `usleep(ms * 1000)`.

**Resultat attendu**
- Une simulation stable, sans deadlock, avec des affichages coherents.
- Une arret propre a la mort d'un philosophe ou a la fin du quota de repas.

**Apprentissages**
- Utilisation de `pthread_create`, `pthread_join` et `pthread_mutex`.
- Synchronisation entre threads et protection des donnees partagees.
- Prevention des deadlocks avec une politique d'ordre sur les ressources.
- Mise en place d'un moniteur pour controler l'etat global d'une simulation concurrente.

**Utilisation**
- Compiler: `make`
- Lancer: `./philo 5 800 200 200`
- Avec limite de repas: `./philo 5 800 200 200 7`
