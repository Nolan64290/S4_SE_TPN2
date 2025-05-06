//=================================================================================================
// Includes et defines :
//=================================================================================================
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <ctype.h> 

// Defines par défaut
#define DEFAULT_ORD "fsf"
#define DEFAULT_CAPACITE 3
#define DEFAULT_QUANTUM 1

// Defines maximum
#define MAX_DRONE 10
#define MAX_CAPACITE 10
#define MAX_QUANTUM 10
#define MAX_COLIS 50
#define NBR_ZONES 6

//=================================================================================================
// Structures du programme :
//=================================================================================================
typedef struct {
    int num;
} colis;

//Structure zone
typedef struct{
    int zone_actuelle;
    int zone_depart;
    int zone_destination; 
} structure_zone;

// Structure drone
typedef struct {
    int numero;
    int capacite;
    char* ordonancement;
    int* charge[MAX_CAPACITE];
    int cout[MAX_CAPACITE];
    int charge_actuelle;
    int nbr_drones;
    structure_zone destination;
} structure_drone;

// Structures sémaphores
typedef struct {
    int drone_actif;
    pthread_mutex_t mutex;
} synchronisationhro_simple;

typedef struct {
    structure_drone* drone;
    synchronisationhro_simple* synchronisationhro_simple;
    int (*trajet_zone)[6];
} donnees_thread_drone;

typedef struct{
    char* listezone[MAX_COLIS];
    int stock_colis; 
} structure_entrepot;


//=================================================================================================
// Fonctions du programme :
//=================================================================================================

// Fonction affichage des drones
void afficherDrone(int num){
    printf("\n\033[1;90m     ___  \n");
    printf("(\033[1;37mx\033[1;90m)--\\  \\--(\033[1;37mx\033[1;90m)\n");
    printf(" ⊥    \\\033[1;37mD%d\033[1;90m\\  ⊥\n", num);
    printf("  (\033[1;37mx\033[1;90m)--\\  \\--(\033[1;37mx\033[1;90m)\n");
    printf("   ⊥  | \033[1;31m°\033[1;90m0\033[1;31m°\033[1;90m   ⊥ \n");
    printf("      |\n");
    printf("     /|\\\n");
    printf("     \\ /\033[0m\n");
}
void afficherDrone_charge(int num, int num2){
    printf("\n\033[1;90m           ___  \n");
    printf("___   (\033[1;37mx\033[1;90m)--\\  \\--(\033[1;37mx\033[1;90m)\n");
    printf(" __ _  ⊥    \\\033[1;37mD%d\033[1;90m\\  ⊥\n", num);
    printf("        (\033[1;37mx\033[1;90m)--\\  \\--(\033[1;37mx\033[1;90m)\n");
    printf("         ⊥  / \033[1;31m°\033[1;90m0\033[1;31m°\033[1;90m   ⊥ \n");
    printf("           /\n");
    printf("         /|\\\n");
    printf("  ___ \033[1;33m |\033[1;90m\\\033[1;33mˉˉˉ\033[1;90m/\033[1;33mˉ|\n");
    printf("    \033[1;90m _\033[1;33m |  \033[1;37mZ%d \033[1;33m |\n", num2);
    printf("       |ˍˍˍˍˍˍ|\033[0m\n\n");
}
// Fonction affichage des colis
void afficherColis(int num){
    //printf("/ˉˉˉˉˉˉ/|\n");
    printf("   \033[1;33m |ˉˉˉˉ|\n");
    printf("    | \033[1;37mZ%d\033[1;33m |\n", num);
    printf("    |ˍˍˍˍ|\033[0m\n");
}
void afficherColis_Cote(structure_drone* drone, int nb_colis) {
    printf("   ");
    for (int i = 0; i < nb_colis; i++) {
        printf("\033[1;33m|ˉˉˉˉˉˉ| ");
    }
    printf("\n");

    printf("   ");
    for (int i = 0; i < nb_colis; i++) {
        printf("\033[1;33m| \033[1;37m Z%d  \033[1;33m| ", *drone->charge[i]);
    }
    printf("\n");

    printf("   ");
    for (int i = 0; i < nb_colis; i++) {
        printf("|ˍˍˍˍˍˍ| ");
    }
    printf("\033[0m\n");
}

// Round robin 
void chargement(int liste_zone[], int taille_liste_zone, int quantum, int nbr_drones, structure_drone* drone_tab) {
    int zone = 0;
    int i = 0;

    while (zone < taille_liste_zone) {
        int cpt_quantum = 0;

        while (cpt_quantum < quantum && zone < taille_liste_zone) {
            if (drone_tab[i].charge_actuelle < drone_tab[i].capacite) {
                drone_tab[i].charge[drone_tab[i].charge_actuelle] = &liste_zone[zone];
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

void* affichage_livraison(void* argument) {
    donnees_thread_drone* donnees = (donnees_thread_drone*)argument;
    structure_drone* drone = donnees->drone;
    synchronisationhro_simple* synchro = donnees->synchronisationhro_simple;
    int num = drone->numero - 1;

    while (1) {
        pthread_mutex_lock(&synchro->mutex);
        if (synchro->drone_actif == num) {
            pthread_mutex_unlock(&synchro->mutex);
            break;
        }
        pthread_mutex_unlock(&synchro->mutex);
        usleep(100);
    }

    // Tant qu'il reste des colis
    while (drone->charge_actuelle > 0) {

        // Livraison en cours
        printf("\nD%d (%s) : Livraison vers Z%d\n", drone->numero, drone->ordonancement, drone->destination.zone_destination);
        afficherDrone_charge(drone->numero, drone->destination.zone_destination);
        afficherColis_Cote(drone, drone->charge_actuelle);
        mise_a_jour_charge(drone); // Supprime le colis livré

        if (drone->charge_actuelle > 0) {
            calculer_couts(donnees->trajet_zone, drone);
            if (strcmp(drone->ordonancement, "FCFS") == 0) {
                drone->destination.zone_destination = selection_destination_fcfs(drone);
            } else if (strcmp(drone->ordonancement, "SJF") == 0) {
                drone->destination.zone_destination = selection_destination_sjf(drone);
            }
            sleep(1);
        }
    }

    // Fin de livraison
    printf("\nDrone D%d : Tous les colis ont été livrés !\n", drone->numero);

    // Synchronisation : signaler que ce drone a fini
    pthread_mutex_lock(&synchro->mutex);
    synchro->drone_actif++;
    pthread_mutex_unlock(&synchro->mutex);

    return NULL;
}

void afficher_livraisons(int nbr_drones, structure_drone* drone_tab, int trajet_zone[6][6]){
    pthread_t threads[nbr_drones];
    donnees_thread_drone contextes[nbr_drones];
    synchronisationhro_simple synchro;

    synchro.drone_actif = 0;
    pthread_mutex_init(&synchro.mutex, NULL);

    for (int i = 0; i < nbr_drones; i++) {
        contextes[i].drone = &drone_tab[i];
        contextes[i].synchronisationhro_simple = &synchro;
        contextes[i].trajet_zone = trajet_zone;
        pthread_create(&threads[i], NULL, affichage_livraison, &contextes[i]);
    }

    for (int i = 0; i < nbr_drones; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&synchro.mutex);
}

//Lancement drone
void lancement(int quantum, int capacite, int nbr_drones, int liste_zone[], int taille_liste_zone, structure_drone* drone_tab, char* chaine_ordonancement, int trajet_zone[6][6]) {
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
    chargement(liste_zone, taille_liste_zone, quantum, nbr_drones, drone_tab);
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

// Fonction pour afficher l'aide
void afficherAide(){
    printf("Usage : ./drone [OPTIONS]...\n");
    printf("Gestion d'un systeme de livraison par drones autonomes.\n\n");
    printf("Options :\n");
    printf("   -h, --help\n\tAffiche cette aide et quitte.\n\n");
    printf("   -rr, --RoundRobin [quantum]\n\tModifie le quantum utilise par le Round Robin de l'entrepot. 1 par defaut.\n\n");
    printf("   -d, --drones [politique pour chaque drones]\n\tParametre le nombre de drones du programme et la politique d'ordonnancement qu'ils appliquent. Exemple : sffsf - 5 drones le premier est SJF, le deuxième est FCFS, le troisieme est FCFS, ...\n\n");
    printf("   -c, --capacity [nombre]\n\tDefinit le nombre maximal de colis qui peut-etre porte par un drone. 3 par defaut.\n\n");
    printf("   -p, --package [colis]\n\tSpecifie l'ordre des colis dans l'entrepot, leur destination. Exemple : 5023142. Le premier a etre distribue va dans la zone 2, le suivant dans la zone 4, puis zone 1, etc...\n\n");
    printf("   -l, --log\n\tFait une copie des logs du programme principal dans un fichier .txt qui pourra etre consulte une fois le programme termine.\n");
}

// Fonction qui gère les options et arguments du programme
void verifArguments(int argc, char *argv[], int* quantum, int* capacite, int* nbr_drones, char** chaine_ordonancement, int* liste_zone, int* taille_liste_zone) {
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
                *taille_liste_zone = strlen(paquet);
                if (*taille_liste_zone > MAX_COLIS) {
                    printf("Erreur : trop de colis (max %d).\n", MAX_COLIS);
                    exit(1);
                }
                for (int j = 0; j < *taille_liste_zone; j++) {
                    if (paquet[j] < '0' || paquet[j] > '5') {
                        printf("Erreur : zone invalide (une valeur doit etre entre 0 et 5).\n");
                            exit(1);
                    }
                    liste_zone[j] = paquet[j] - '0';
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

int main(int argc, char *argv[]){

    // Initialisation
    int quantum = DEFAULT_QUANTUM;
    int capacite = DEFAULT_CAPACITE;
    int nbr_drones = 3; // Valeur par défaut
    char* chaine_ordonancement = DEFAULT_ORD;
    int liste_zone[MAX_COLIS] = {0, 1, 2, 3, 4, 5};
    int taille_liste_zone = 6;
    int trajet_zones[6][6] = {
        {0, 1, 1, 1, 2, 3},
        {1, 0, 1, 2, 1, 2},
        {1, 1, 0, 1, 1, 2},
        {1, 2, 1, 0, 1, 2},
        {2, 1, 1, 1, 0, 1},
        {3, 2, 2, 2, 1, 0},
    };
    
    structure_drone* drone_tab = malloc(sizeof(structure_drone) * MAX_DRONE);

    verifArguments(argc, argv, &quantum, &capacite, &nbr_drones, &chaine_ordonancement, liste_zone, &taille_liste_zone);
    
    printf("\n\033[1;32m =================================================\n | Gestionnaire d'un systeme de drones autonomes |\n =================================================\033[0m\n\n");
    
    lancement(quantum, capacite, nbr_drones, liste_zone, taille_liste_zone, drone_tab, chaine_ordonancement, trajet_zones);
    printf("\n\n ================================================= LIVRAISON  =================================================\n\n");
    afficher_livraisons(nbr_drones, drone_tab, trajet_zones);
    free(drone_tab);

    return 0;
}