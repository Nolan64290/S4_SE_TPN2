#include "projet.h"

// Round robin 
void chargement(int entrepot[], int taille_entrepot, int quantum, int nbr_drones, structure_drone* drone_tab) {
    int index_colis = 0;

    while (index_colis < taille_entrepot) {
        int cpt = 0; // Compteur de colis chargés lors de cette boucle externe

        for (int i = 0; i < nbr_drones && index_colis < taille_entrepot; i++) {
            int qtm = 0;
            while (qtm < quantum && drone_tab[i].charge_actuelle < drone_tab[i].capacite && index_colis < taille_entrepot) {
                drone_tab[i].charge[drone_tab[i].charge_actuelle] = &entrepot[index_colis];
                drone_tab[i].charge_actuelle++;
                index_colis++;
                qtm++;
                cpt++;
            }
        }

        // Aucun colis chargé => tous les drones sont pleins => éviter boucle infinie
        if (cpt == 0) {
            printf("Tous les drones sont pleins. Colis restants dans l'entrepôt.\n");
            break;
        }
    }





/*                
    while (zone < taille_entrepot) {
        int cpt_quantum = 0;

        while (cpt_quantum < quantum && zone < taille_entrepot) {
            if (drone_tab[i].charge_actuelle < drone_tab[i].capacite) {
                drone_tab[i].charge[drone_tab[i].charge_actuelle] = &entrepot[zone];
                drone_tab[i].charge_actuelle++;
                zone++;
                cpt_quantum++;
            } else {
                i = (i + 1) % nbr_drones;
            }
        }
        i = (i + 1) % nbr_drones;
    }*/
}

void calculerCouts(int trajet_zone[6][6], structure_drone* drone) {
    for (int i = 0; i < drone->charge_actuelle; i++) {
        int* colis_zone = drone->charge[i];
        if (colis_zone) {
            int destination = *colis_zone;
            int depart = drone->destination.zone_actuelle;
            drone->cout[i] = trajet_zone[depart][destination];
        }
    }
}

int selectionDestinationFCFS(structure_drone* drone) {
    if (drone->charge_actuelle > 0 && drone->charge[0]) {
        return *drone->charge[0];
    }
    return -1;
}

int selectionDestinationSJF(structure_drone* drone) {
    int min = 9999;
    int index_min = -1;
    for (int i = 0; i < drone->charge_actuelle; i++) {
        if (drone->charge[i] && drone->cout[i] < min) {
            min = drone->cout[i];
            index_min = i;
        }
    }
    if (index_min != -1) {
        return *drone->charge[index_min];
    }


    return -1;
}

//Livraison 
void selectionLivraison(int trajet_zone[6][6], int nbr_drones, structure_drone* drone_tab, int log_active, FILE *log_file) {
    for (int i = 0; i < nbr_drones; i++) {
        calculerCouts(trajet_zone, &drone_tab[i]);

        int destination = -1;

        if (strcmp(drone_tab[i].ordonancement, "FCFS") == 0) {
            destination = selectionDestinationFCFS(&drone_tab[i]);
        } else if (strcmp(drone_tab[i].ordonancement, "SJF") == 0) {
            destination = selectionDestinationSJF(&drone_tab[i]);
        }

        if (destination != -1) {
            drone_tab[i].destination.zone_destination = destination;
            // [LOG]
            LOGF(log_active, log_file, "Drone D%d ira en zone Z%d\n", drone_tab[i].numero, destination);
            printf("Drone D%d ira en zone Z%d\n", drone_tab[i].numero, destination);
        } else {
            // [LOG]
            LOGF(log_active, log_file, "Drone D%d : erreur de destination\n", drone_tab[i].numero);
            printf("Drone D%d : erreur de destination\n", drone_tab[i].numero);
        }
    }
}

void miseAJourCharge(structure_drone* drone, int log_active, FILE *log_file) {
    int index_colis = -1;
    
    for (int i = 0; i < drone->charge_actuelle; i++) {
        if (drone->charge[i] && *drone->charge[i] == drone->destination.zone_destination){
            index_colis = i;
        }
    }
    if (index_colis != -1) {
        for (int i = index_colis; i < drone->charge_actuelle - 1; i++) {
            drone->charge[i] = drone->charge[i + 1];
            drone->cout[i] = drone->cout[i + 1];
        }
        drone->charge[drone->charge_actuelle - 1] = NULL;
        drone->cout[drone->charge_actuelle - 1] = 0;
        drone->charge_actuelle--;

    } else {
        // [LOG]
        LOGF(log_active, log_file, "Drone D%d : Erreur, colis pour Z%d non trouvé !\n", drone->numero, drone->destination.zone_destination);
        printf("Drone D%d : Erreur, colis pour Z%d non trouvé !\n", drone->numero, drone->destination.zone_destination);
    }
}

//Fonction thread et gestion
void* gestionDrone(void* argument) {
    donnees_thread_drone* donnees_actuelles = (donnees_thread_drone*)argument;
    structure_drone* drone = donnees_actuelles->drone;
    synchronisationhro_simple* synchronisation = donnees_actuelles->synchronisationhro_simple;
    int num = drone->numero - 1;
    FILE *log_file = donnees_actuelles->log_file;
    int log_active = donnees_actuelles->log_active;

    int actif = 0;
    while (!actif) {
        pthread_mutex_lock(&synchronisation->mutex);
        if (synchronisation->drone_actif == num) {
            actif = 1;
        }
        pthread_mutex_unlock(&synchronisation->mutex);
        if (!actif) {
            usleep(100);
        }
    }


    // Affichage du drone et des colis
    afficherDrone(drone->numero, log_active, log_file);
    afficherColisCote(drone, drone->charge_actuelle, log_active, log_file);
    
    // [LOG]
    LOGF(log_active, log_file, "\nDRONE D%d prêt, charge max = %d. ORD = %s\n", drone->numero, drone->capacite, drone->ordonancement);
    printf("\nDRONE D%d prêt, charge max = %d. ORD = %s\n", drone->numero, drone->capacite, drone->ordonancement);

    //entre en section critique
    pthread_mutex_lock(&synchronisation->mutex);
    synchronisation->drone_actif++;
    pthread_mutex_unlock(&synchronisation->mutex);

    return NULL;
}

//Lancement drone
void lancement(int quantum, int capacite, int nbr_drones, int* entrepot, int* taille_entrepot, structure_drone* drone_tab, char* chaine_ordonancement, int trajet_zone[6][6], int log_active, FILE *log_file){
    pthread_t threads[nbr_drones];
    synchronisationhro_simple synchronisation;
    donnees_thread_drone contexte[nbr_drones];

    synchronisation.drone_actif = 0;
    pthread_mutex_init(&synchronisation.mutex, NULL);

    // Initialisation des drones
    for (int i = 0; i < nbr_drones; i++) {
        drone_tab[i].numero = i + 1;
        drone_tab[i].capacite = capacite;
        drone_tab[i].charge_actuelle = 0;
        drone_tab[i].destination.zone_depart = 0;
        drone_tab[i].nbr_drones = nbr_drones;
        switch (chaine_ordonancement[i]) {
            case 's':   drone_tab[i].ordonancement = "SJF";
                        break;
            case 'S':   drone_tab[i].ordonancement = "SJF";
                        break;
            case 'f':   drone_tab[i].ordonancement = "FCFS";
                        break;
            case 'F':   drone_tab[i].ordonancement = "FCFS";
                        break;
            default: drone_tab[i].ordonancement = DEFAULT_ORD; break;
        }
    }

    // Affichage de l'ordonancement des drones
    for(int i=0; i<nbr_drones; i++){
        // [LOG]
        LOGF(log_active, log_file, "D%d : %s\n", drone_tab[i].numero, drone_tab[i].ordonancement);
        printf("D%d : %s\n", drone_tab[i].numero, drone_tab[i].ordonancement);
    }
    // [LOG]
    LOGF(log_active, log_file, "Colis : |");
    for(int i=0; i<*taille_entrepot; i++){
        LOGF(log_active, log_file, " Z%d |", entrepot[i]);
    }    
    LOGF(log_active, log_file, "\n");
    printf("Colis : |");
    for(int i=0; i<*taille_entrepot; i++){
        printf(" Z%d |", entrepot[i]);
    }
    printf("\n");
    // [LOG]
    LOGF(log_active, log_file, "Charge max par drone : %d\n\n", capacite);
    printf("Charge max par drone : %d\n\n", capacite);

    // Chargement des colis
    chargement(entrepot, *taille_entrepot, quantum, nbr_drones, drone_tab);
    selectionLivraison(trajet_zone, nbr_drones, drone_tab, log_active, log_file);

    for (int i = 0; i < nbr_drones; i++) {
        contexte[i].drone = &drone_tab[i];
        contexte[i].synchronisationhro_simple = &synchronisation;
        contexte[i].log_file = log_file;
        contexte[i].log_active = log_active;
        pthread_create(&threads[i], NULL, gestionDrone, &contexte[i]);
    }

    for (int i = 0; i < nbr_drones; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&synchronisation.mutex);
}

// Fonction qui gère les options et arguments du programme
void verifArguments(int argc, char *argv[], int* quantum, int* capacite, int* nbr_drones, char** chaine_ordonancement, int* entrepot, int* taille_entrepot, int *log) {
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            afficherAide();
            exit(0);
        } else if (strcmp(argv[i], "-rr") == 0 || strcmp(argv[i], "--RoundRobin") == 0) {
            if (i + 1 < argc) {
                *quantum = atoi(argv[++i]);
                if (*quantum < 1 || *quantum > MAX_QUANTUM) {
                    printf("Erreur : quantum doit être entre 1 et %d.\n", MAX_QUANTUM);
                    exit(1);
                }
            } else {
                printf("Erreur : -rr attend un argument.\n");
                exit(1);
            }
        } else if (strcmp(argv[i], "-d") == 0 || strcmp(argv[i], "--drones") == 0) {
            if (i + 1 < argc) {
                *chaine_ordonancement = argv[++i];
                *nbr_drones = strlen(*chaine_ordonancement);
                if (*nbr_drones > MAX_DRONE) {
                    printf("Erreur : trop de drones (max %d).\n", MAX_DRONE);
                    exit(1);
                }
            } else {
                printf("Erreur : -d attend une chaîne.\n");
                exit(1);
            }
        } else if (strcmp(argv[i], "-c") == 0 || strcmp(argv[i], "--capacity") == 0) {
            if (i + 1 < argc) {
                *capacite = atoi(argv[++i]);
                if (*capacite < 1 || *capacite > MAX_CAPACITE) {
                    printf("Erreur : capacité invalide (1 à %d).\n", MAX_CAPACITE);
                    exit(1);
                }
            } else {
                printf("Erreur : -c attend un nombre.\n");
                exit(1);
            }
        } else if (strcmp(argv[i], "-p") == 0 || strcmp(argv[i], "--package") == 0) {
            if (i + 1 < argc) {
                char* paquet = argv[++i];
                *taille_entrepot = strlen(paquet);
                if (*taille_entrepot > MAX_COLIS) {
                    printf("Erreur : trop de colis (max %d).\n", MAX_COLIS);
                    exit(1);
                }
                for (int j = 0; j < *taille_entrepot; j++) {
                    if (paquet[j] < '0' || paquet[j] > '5') {
                        printf("Erreur : zone invalide (une valeur doit etre entre 0 et 5).\n");
                            exit(1);
                    }
                    entrepot[j] = paquet[j] - '0';
                }
            } else {
                printf("Erreur : -p attend une chaîne de chiffres.\n");
                exit(1);
            }
        } else if (strcmp(argv[i], "-l") == 0 || strcmp(argv[i], "--log") == 0) {
            *log = 1;
        }
    }
}