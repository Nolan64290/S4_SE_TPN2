#include "projet.h"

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
    //int entrepot[MAX_COLIS] = {0, 1, 2, 3, 4, 5};
    int entrepot[MAX_COLIS] = {5, 5, 5, 4, 1, 2, 3, 2};
    int taille_entrepot = 6;
    int trajet_zones[6][6] = {
        {0, 1, 1, 1, 2, 3},
        {1, 0, 1, 2, 1, 2},
        {1, 1, 0, 1, 1, 2},
        {1, 2, 1, 0, 1, 2},
        {2, 1, 1, 1, 0, 1},
        {3, 2, 2, 2, 1, 0},
    };
    FILE *log_file = NULL;
    int log_active = 0;
    structure_drone* drone_tab = malloc(sizeof(structure_drone) * MAX_DRONE);
    
    verifArguments(argc, argv, &quantum, &capacite, &nbr_drones, &chaine_ordonancement, entrepot, &taille_entrepot, &log_active);
    
    if(log_active == 1){
        log_file = fopen("log.txt", "w");
    }

    printf("\n\033[1;32m =================================================\n | Gestionnaire d'un systeme de drones autonomes |\n =================================================\033[0m\n\n");
    
    // LOG =============================================
    if(log_active && log_file){
        fprintf(log_file, "\n=================================================\n INITIALISATION :\n=================================================\n");
    }
    // LOG =============================================
    printf("\033[1;31m\n=================================================\n\033[1;37m INITIALISATION :\033[1;31m\n=================================================\033[0m\n");
    
    lancement(quantum, capacite, nbr_drones, entrepot, taille_entrepot, drone_tab, chaine_ordonancement, trajet_zones, log_active, log_file);
    
    // LOG =============================================
    if(log_active && log_file){
        fprintf(log_file, "\n\n=================================================\n LIVRAISON :\n=================================================");
    }
    // LOG =============================================
    printf("\033[1;31m\n\n=================================================\n\033[1;37m LIVRAISON :\033[1;31m\n=================================================\033[0m");
    afficherDroneCharge(0, 0, log_active, log_file);
    afficherLivraisons(nbr_drones, drone_tab, trajet_zones, log_active, log_file);

    if(log_active == 1){
        fclose(log_file);
        printf("\033[1;32m\n Les logs ont été écrits dans \"log.txt\"\n\n\033[0m");
    }
    free(drone_tab);

    return 0;
}