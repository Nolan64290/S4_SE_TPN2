#include "projet.h"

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

        // Annonce : colis livré
        printf("\nColis livré en zone Z%d\n", drone->destination.zone_destination);

        if (drone->charge_actuelle > 0) {
            calculer_couts(donnees->trajet_zone, drone);
            if (strcmp(drone->ordonancement, "FCFS") == 0) {
                drone->destination.zone_destination = selection_destination_fcfs(drone);
            } else if (strcmp(drone->ordonancement, "SJF") == 0) {
                drone->destination.zone_destination = selection_destination_sjf(drone);
            }
            sleep(1);
            printf("Prochaine Livraison vers zone Z%d\n", drone->destination.zone_destination);
        }
    }

    // Fin de livraison
    printf("Drone D%d : Tous les colis ont été livrés !\n", drone->numero);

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