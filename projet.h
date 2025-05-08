#ifndef PROJET_H
#define PROJET_H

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

#define LOG_FILE "log.txt"

extern pthread_mutex_t mutex_zones[NBR_ZONES];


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
    // Argument pour gérer les logs
    FILE *log_file;
    int log_active;
} donnees_thread_drone;

typedef struct {
    char* listezone[MAX_COLIS];
    int stock_colis; 
} structure_entrepot;

typedef struct {
    FILE *log_file;
    int log_active;
} structure_file;

//=================================================================================================
// Signatures des fonctions :
//=================================================================================================

// Signatures "fonctions.c"
void chargement(int entrepot[], int taille_entrepot, int quantum, int nbr_drones, structure_drone* drone_tab);
void calculer_couts(int trajet_zone[6][6], structure_drone* drone);
int selection_destination_fcfs(structure_drone* drone);
int selection_destination_sjf(structure_drone* drone);
void selection_livraison(int trajet_zone[6][6], int nbr_drones, structure_drone* drone_tab, int log_active, FILE *log_file);
void mise_a_jour_charge(structure_drone* drone, int log_active, FILE *log_file);
void* gestion_drone(void* argument);
void lancement(int quantum, int capacite, int nbr_drones, int entrepot[], int taille_entrepot, structure_drone* drone_tab, char* chaine_ordonancement, int trajet_zone[6][6], int log_active, FILE *log_file);
void verifArguments(int argc, char *argv[], int* quantum, int* capacite, int* nbr_drones, char** chaine_ordonancement, int* entrepot, int* taille_entrepot, int *log);


// Signatures "affichage.c"
void afficherAide();
void afficherDrone(int num, int log_active, FILE *log_file);
void afficherDrone_charge(int num, int num2, int log_active, FILE *log_file);
void afficherColis(int num);
void afficherColis_Cote(structure_drone* drone, int nb_colis, int log_active, FILE *log_file);
void* affichage_livraison(void* argument);
void afficher_livraisons(int nbr_drones, structure_drone* drone_tab, int trajet_zone[6][6], int log_active, FILE *log_file);


#endif