#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define DEFAULT_NB_DRONE 3
#define DEFAULT_CAPACITE 3
#define MAX_CAPACITE 20
#define DEFAULT_D1_ORD "FCFS"
#define DEFAULT_D2_ORD "SJF"
#define DEFAULT_D3_ORD "FCFS"
#define DEFAULT_QUANTUM 1
#define MAX_ZONE 6


typedef struct {
    int num;
} colis;

// Structure drone
typedef struct {
    int numero;
    int capacite;
    char* ordonancement;
    char* charge[MAX_CAPACITE];
    int charge_actuelle;
    int nbr_drones;
} structure_drone;

typedef struct {
    int drone_actif;
    pthread_mutex_t mutex;
} synchronisationhro_simple;

typedef struct {
    structure_drone* drone;
    synchronisationhro_simple* synchronisationhro_simple;
} donnees_thread_drone;

typedef struct{
    char* listezone[MAX_ZONE];
    int stock_colis; 
} structure_entrepot;

typedef struct{
    int numero;
} structure_zone;


//Taille liste des zones
int taille_liste(char* liste_zone[]) {
    int count = 0;
    while (liste_zone[count] != NULL) {
        count++;
    }
    return count;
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

// Fonction pour afficher un drone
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

void afficherColis(char* num){
    //printf("/ˉˉˉˉˉˉ/|\n");
    printf("   \033[1;33m |ˉˉˉˉ|\n");
    printf("    | \033[1;37m%s\033[1;33m |\n", num);
    printf("    |ˍˍˍˍ|\033[0m\n");
}

// Round robin 
void chargement(char* liste_zone[], int quantum, int nbr_drones, structure_drone* drone_tab) {
    int zone = 0;
    int i = 0;

    while (zone < taille_liste(liste_zone)) {
        int cpt_quantum = 0;

        while (cpt_quantum < quantum && zone < taille_liste(liste_zone)) {
            if (drone_tab[i].charge_actuelle < drone_tab[i].capacite) {
                drone_tab[i].charge[drone_tab[i].charge_actuelle] = liste_zone[zone];
                drone_tab[i].charge_actuelle++;
                zone++;
                cpt_quantum++;
            } else {
                i++;
            }
        }
        i = (i + 1) % nbr_drones;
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
    for (int i = 0; i < drone->charge_actuelle; i++) {
        //printf("| %s ", drone->charge[i]);
        afficherColis(drone->charge[i]);
    }
    printf("\n");
    
    printf("DRONE D%d prêt, charge max = %d. ORD = %s\n", drone->numero, drone->capacite, drone->ordonancement);

    //entre en section critique
    pthread_mutex_lock(&synchronisation->mutex);
    synchronisation->drone_actif++;
    pthread_mutex_unlock(&synchronisation->mutex);

    return NULL;
}

//Lancement dronne
void lancement(int quantum, int capacite, int nbr_drones, char* liste_zone[], structure_drone* drone_tab) {
    pthread_t threads[nbr_drones];
    synchronisationhro_simple synchronisation;
    donnees_thread_drone contexte[nbr_drones];

    synchronisation.drone_actif = 0;
    pthread_mutex_init(&synchronisation.mutex, NULL);

    for (int i = 0; i < nbr_drones; i++) {
        drone_tab[i].numero = i + 1;
        drone_tab[i].capacite = capacite;
        drone_tab[i].charge_actuelle = 0;
        drone_tab[i].nbr_drones = nbr_drones;

        switch (i) {
            case 0: drone_tab[i].ordonancement = DEFAULT_D1_ORD; break;
            case 1: drone_tab[i].ordonancement = DEFAULT_D2_ORD; break;
            default: drone_tab[i].ordonancement = DEFAULT_D3_ORD; break;
        }
    }

    // Affichage de l'ordonancement des drones
    printf("\nINITIALISATION :\n================\n");
    for(int i=0; i<nbr_drones; i++){
        printf("D%d : %s\n", drone_tab[i].numero, drone_tab[i].ordonancement);
    }
    printf("Charge max par drone : %d\n", capacite);

    //Chargement des colis
    chargement(liste_zone, quantum, nbr_drones, drone_tab);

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





int main(int argc, char *argv[]){

    int quantum = DEFAULT_QUANTUM;
    int capacite = DEFAULT_CAPACITE;
    int nbr_drones = DEFAULT_NB_DRONE;
    char* liste_zone[] = {"Z1", "Z2", "Z3", "Z4", "Z5", "Z6", "Z7", "Z8", NULL};
    structure_drone* drone_tab = malloc(sizeof(structure_drone) * MAX_ZONE);

    if (argc > 1){
        for(int i=0; i<argc; i++){
            if(strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0){
                afficherAide();
                exit(0);
            } else if(strcmp(argv[i], "-rr") == 0 || strcmp(argv[i], "--RoundRobin") == 0){
                if(i+1 < argc){
                    quantum = atoi(argv[++i]);
                } else {
                    printf("Erreur : Option -rr / --RoundRobin requiert un argument numerique.\n");
                    exit(0);
                }
            } else if(strcmp(argv[i], "-d") == 0 || strcmp(argv[i], "--drones") == 0){
                if(i+1 < argc){
                    nbr_drones = atoi(argv[++i]);
                } else {
                    printf("Erreur : Option -rr / --RoundRobin requiert un argument numerique.\n");
                    exit(0);
                }
            } else if(strcmp(argv[i], "-c") == 0 || strcmp(argv[i], "--capacity") == 0){
                if(i+1 < argc){
                    capacite = atoi(argv[++i]);
                } else {
                    printf("Erreur : Option -c / --capacity requiert un argument numerique.\n");
                    exit(0);
                }
            } else if(strcmp(argv[i], "-p") == 0 || strcmp(argv[i], "--package") == 0){
                return 1;
            } else if(strcmp(argv[i], "-l") == 0 || strcmp(argv[i], "--log") == 0){
                return 1;
            }
        }
    }

    // Affichage du titre en vert
    printf("\n\033[1;32m =================================================\n | Gestionnaire d'un systeme de drones autonomes |\n =================================================\033[0m\n\n");
    
    lancement(quantum, capacite, nbr_drones, liste_zone, drone_tab);
    free(drone_tab);

    return 0;
}