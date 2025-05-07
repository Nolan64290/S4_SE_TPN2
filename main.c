#include "projet.h"

//=================================================================================================
// Fonctions du programme :
//=================================================================================================

// Round robin 
void chargement(int entrepot[], int taille_entrepot, int quantum, int nbr_drones, structure_drone* drone_tab) {
    int zone = 0;
    int i = 0;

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
    }
}

void calculer_couts(int trajet_zone[6][6], structure_drone* drone) {
    for (int i = 0; i < drone->charge_actuelle; i++) {
        int* colis_zone = drone->charge[i];
        if (colis_zone) {
            int destination = *colis_zone;
            int depart = drone->destination.zone_actuelle;
            drone->cout[i] = trajet_zone[depart][destination];
        }
    }
}

int selection_destination_fcfs(structure_drone* drone) {
    if (drone->charge_actuelle > 0 && drone->charge[0]) {
        return *drone->charge[0];
    }
    return -1;
}

int selection_destination_sjf(structure_drone* drone) {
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
void selection_livraison(int trajet_zone[6][6], int nbr_drones, structure_drone* drone_tab) {
    for (int i = 0; i < nbr_drones; i++) {
        calculer_couts(trajet_zone, &drone_tab[i]);

        int destination = -1;

        if (strcmp(drone_tab[i].ordonancement, "FCFS") == 0) {
            destination = selection_destination_fcfs(&drone_tab[i]);
        } else if (strcmp(drone_tab[i].ordonancement, "SJF") == 0) {
            destination = selection_destination_sjf(&drone_tab[i]);
        }

        if (destination != -1) {
            drone_tab[i].destination.zone_destination = destination;
            printf("Drone D%d ira en zone Z%d\n", drone_tab[i].numero, destination);
        } else {
            printf("Drone D%d : erreur de destination\n", drone_tab[i].numero);
        }
    }
}

void mise_a_jour_charge(structure_drone* drone) {
    int index_colis = -1;
    
    for (int i = 0; i < drone->charge_actuelle; i++) {
        if (drone->charge[i] && *drone->charge[i] == drone->destination.zone_destination){
            index_colis = i;
            break;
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
        printf("Drone D%d : Erreur, colis pour Z%d non trouvé !\n", drone->numero, drone->destination.zone_destination);
    }
}

//Fonction thread et gestion
void* gestion_drone(void* argument) {
    donnees_thread_drone* donnees_actuelles = (donnees_thread_drone*)argument;
    structure_drone* drone = donnees_actuelles->drone;
    synchronisationhro_simple* synchronisation = donnees_actuelles->synchronisationhro_simple;
    int num = drone->numero - 1;

    
    while (1) {
        pthread_mutex_lock(&synchronisation->mutex);
        if (synchronisation->drone_actif == num) {
            pthread_mutex_unlock(&synchronisation->mutex);
            break;
        }
        pthread_mutex_unlock(&synchronisation->mutex);
        usleep(100);
    }

    // Affichage du drone et des colis
    afficherDrone(drone->numero);
    afficherColis_Cote(drone, drone->charge_actuelle);
    
    printf("\n");
    printf("DRONE D%d prêt, charge max = %d. ORD = %s\n", drone->numero, drone->capacite, drone->ordonancement);

    //entre en section critique
    pthread_mutex_lock(&synchronisation->mutex);
    synchronisation->drone_actif++;
    pthread_mutex_unlock(&synchronisation->mutex);

    return NULL;
}

//Lancement drone
void lancement(int quantum, int capacite, int nbr_drones, int entrepot[], int taille_entrepot, structure_drone* drone_tab, char* chaine_ordonancement, int trajet_zone[6][6]) {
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
    printf("\033[1;31m\nINITIALISATION :\n================\033[0m\n");
    for(int i=0; i<nbr_drones; i++){
        printf("D%d : %s\n", drone_tab[i].numero, drone_tab[i].ordonancement);
    }
    printf("Charge max par drone : %d\n", capacite);

    // Chargement des colis
    chargement(entrepot, taille_entrepot, quantum, nbr_drones, drone_tab);
    selection_livraison(trajet_zone, nbr_drones, drone_tab);

    for (int i = 0; i < nbr_drones; i++) {
        contexte[i].drone = &drone_tab[i];
        contexte[i].synchronisationhro_simple = &synchronisation;
        pthread_create(&threads[i], NULL, gestion_drone, &contexte[i]);
    }

    for (int i = 0; i < nbr_drones; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&synchronisation.mutex);
}


// Fonction qui gère les options et arguments du programme
void verifArguments(int argc, char *argv[], int* quantum, int* capacite, int* nbr_drones, char** chaine_ordonancement, int* entrepot, int* taille_entrepot) {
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
            printf("Gestion future \n");
        }
    }
}


//=================================================================================================
// Programme principal :
//=================================================================================================

pthread_mutex_t mutex_zones[NBR_ZONES];

int main(int argc, char *argv[]){

    // Initialisation
    int quantum = DEFAULT_QUANTUM;
    int capacite = DEFAULT_CAPACITE;
    int nbr_drones = 3; // Valeur par défaut
    char* chaine_ordonancement = DEFAULT_ORD;
    int entrepot[MAX_COLIS] = {0, 1, 2, 3, 4, 5};
    //int entrepot[MAX_COLIS] = {5, 5, 5, 4, 1, 2, 3, 2};
    int taille_entrepot = 6;
    int trajet_zones[6][6] = {
        {0, 1, 1, 1, 2, 3},
        {1, 0, 1, 2, 1, 2},
        {1, 1, 0, 1, 1, 2},
        {1, 2, 1, 0, 1, 2},
        {2, 1, 1, 1, 0, 1},
        {3, 2, 2, 2, 1, 0},
    };
    
    structure_drone* drone_tab = malloc(sizeof(structure_drone) * MAX_DRONE);

    verifArguments(argc, argv, &quantum, &capacite, &nbr_drones, &chaine_ordonancement, entrepot, &taille_entrepot);
    
    printf("\n\033[1;32m =================================================\n | Gestionnaire d'un systeme de drones autonomes |\n =================================================\033[0m\n\n");
    
    lancement(quantum, capacite, nbr_drones, entrepot, taille_entrepot, drone_tab, chaine_ordonancement, trajet_zones);
    printf("\n\n ================================================= LIVRAISON  =================================================\n\n");
    afficherDrone_charge(0, 0);
    afficher_livraisons(nbr_drones, drone_tab, trajet_zones);
    free(drone_tab);

    return 0;
}