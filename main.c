#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define DEFAULT_NB_DRONE 3
#define DEFAULT_CAPACITE 3
#define DEFAULT_D1_ORD "FCFS"
#define DEFAULT_D2_ORD "SJF"
#define DEFAULT_D3_ORD "FCFS"
#define DEFAULT_QUANTUM 1
#define MAX_ZONE 6

#define MAX_DRONES 100

typedef struct {
    int num;
} colis;

// Structure drone
typedef struct {
    int numero;
    int capacite;
    char* ordonancement;
    char* charge[DEFAULT_CAPACITE];
    int charge_actuelle;
    int nbr_drones;
} structure_drone;

typedef struct{
    char* listezone[MAX_ZONE];
    int stock_colis; 
} structure_entrepot;

typedef struct{
    int numero;
} structure_zone;

int trajet_zones[6][6] = {
                            {0, 1, 1, 1, 2, 3},
                            {1, 0, 1, 2, 1, 2},
                            {1, 1, 0, 1, 1, 2},
                            {1, 2, 1, 0, 1, 2},
                            {2, 1, 1, 1, 0, 1},
                            {3, 2, 2, 2, 1, 0},
                        };

static char* liste_zone[] = {"Z1", "Z2", "Z3", "Z4", "Z5", "Z6", "Z7", "Z8"};
static pthread_t threads[DEFAULT_NB_DRONE];
static structure_drone drone_tab[DEFAULT_NB_DRONE];
static sem_t sem[MAX_DRONES];


//Taille liste des zones
int taille_liste(){
    return sizeof(liste_zone)/sizeof(liste_zone[0]);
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
    printf("   -l, --log\n\tFait une copie des logs du programme principal dans un fichier .txt qui pourra etre consulte une fois le programme termine.\n\n");
}

// Fonction pour afficher un drone
void afficherDrone(int num){
    printf("\n     ___  \n");
    printf("(x)--\\  \\--(x)\n");
    printf(" ⊥    \\D%d\\  ⊥\n", num);
    printf("  (x)--\\  \\--(x)\n");
    printf("   ⊥    °0°   ⊥ \n\n");
}

// Round robin 
void chargement(char* liste_zone[], int quantum, int nbr_drones) {
    int zone = 0;
    int i = 0;

    while (zone < taille_liste()) {
        int cpt_quantum = 0;

        while (cpt_quantum < quantum && zone < taille_liste()) {
            if (drone_tab[i].charge_actuelle < DEFAULT_CAPACITE) {
                drone_tab[i].charge[drone_tab[i].charge_actuelle] = liste_zone[zone];
                drone_tab[i].charge_actuelle++;
                zone++;
                cpt_quantum++;
            } else {
                i++; //Drone plein on passe au suivant 
            }
        }

        i = (i + 1) % nbr_drones;
    }
}


//Fonction thread et gestion
void* gestion_drone(void* argument) {
    structure_drone* drone = (structure_drone*)argument;
    int num = drone->numero - 1;

    sem_wait(&sem[num]);

    afficherDrone(drone->numero);
    printf("DRONE D%d prêt, charge max = %d. ORD = %s\n", drone->numero, drone->capacite, drone->ordonancement);
    printf("\nok\n");
    for (int i = 0; i < drone->charge_actuelle; i++) {
        printf("| %s ", drone->charge[i]);
    }

    if(num + 1 < drone->nbr_drones){
        sem_post(&sem[num+1]);
    }

    printf("|\n");
    return NULL;
}

//Lancement dronne
void lancement(int quantum, int nbr_drones) {
    for (int i = 0; i < nbr_drones; i++) {
        drone_tab[i].numero = i + 1;
        drone_tab[i].capacite = DEFAULT_CAPACITE;
        drone_tab[i].charge_actuelle = 0;
        drone_tab[i].nbr_drones = nbr_drones;

        switch (i) {
        case 0:
            drone_tab[i].ordonancement = DEFAULT_D1_ORD;
            break;
        case 1:
            drone_tab[i].ordonancement = DEFAULT_D2_ORD;
            break;
        case 2:
            drone_tab[i].ordonancement = DEFAULT_D3_ORD;
            break;
        case 3:
            drone_tab[i].ordonancement = DEFAULT_D3_ORD;
            break;
        case 4:
            drone_tab[i].ordonancement = DEFAULT_D3_ORD;
            break;
        case 5:
            drone_tab[i].ordonancement = DEFAULT_D3_ORD;
            break;
        }
        
    }

    //Chargement des colis
    chargement(liste_zone, quantum, nbr_drones);

    // Initialisation des sémaphores
    for(int i=0; i < nbr_drones; i++){
        if(i == 0){
            sem_init(&sem[i], 0, 1);
        } else {
            sem_init(&sem[i], 0, 0);
        }
    }

    //Lancement des drones
    for (int i = 0; i < nbr_drones; i++) {
        pthread_create(&threads[i], NULL, gestion_drone, &drone_tab[i]);
    }

    //Attente fin thread
    for (int i = 0; i < nbr_drones; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destruction des sémaphores
    for(int i=0; i < nbr_drones; i++){
        sem_destroy(&sem[i]);
    }
}





int main(int argc, char *argv[]){

    int quantum = DEFAULT_QUANTUM;
    int nbr_drones = DEFAULT_NB_DRONE;

    if (argc > 1){
        for(int i=0; i<argc; i++){
            if(strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0){
                afficherAide();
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
                return 1;
            } else if(strcmp(argv[i], "-p") == 0 || strcmp(argv[i], "--package") == 0){
                return 1;
            } else if(strcmp(argv[i], "-l") == 0 || strcmp(argv[i], "--log") == 0){
                return 1;
            }
        }
    }
    

    lancement(quantum, nbr_drones);

    return 0;
}