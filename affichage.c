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
void afficherDrone(int num, int log_active, FILE *log_file){
    printf("\n\033[1;90m     ___  \n");
    printf("(\033[1;37mx\033[1;90m)--\\  \\--(\033[1;37mx\033[1;90m)\n");
    printf(" ⊥    \\\033[1;37mD%d\033[1;90m\\  ⊥\n", num);
    printf("  (\033[1;37mx\033[1;90m)--\\  \\--(\033[1;37mx\033[1;90m)\n");
    printf("   ⊥  | \033[1;31m°\033[1;90m0\033[1;31m°\033[1;90m   ⊥ \n");
    printf("      |\n");
    printf("     /|\\\n");
    printf("     \\ /\033[0m\n");
    // LOG =============================================
    if(log_active && log_file){
        fprintf(log_file, "\n     ___  \n");
        fprintf(log_file, "(x)--\\  \\--(x)\n");
        fprintf(log_file, " ⊥    \\D%d\\  ⊥\n", num);
        fprintf(log_file, "  (x)--\\  \\--(x)\n");
        fprintf(log_file, "   ⊥   | °0°   ⊥ \n");
        fprintf(log_file, "      |\n");
        fprintf(log_file, "     /|\\\n");
        fprintf(log_file, "     \\ /\n");
    }
    // LOG =============================================
}
void afficherDroneCharge(int num, int num2, int log_active, FILE *log_file){
    printf("\n\033[1;90m           ___  \n");
    printf("___   (\033[1;37mx\033[1;90m)--\\  \\--(\033[1;37mx\033[1;90m)\n");
    printf(" __ _  ⊥    \\\033[1;37m  \033[1;90m\\  ⊥\n");
    printf("        (\033[1;37mx\033[1;90m)--\\  \\--(\033[1;37mx\033[1;90m)\n");
    printf("         ⊥  / \033[1;31m°\033[1;90m0\033[1;31m°\033[1;90m   ⊥ \n");
    printf("           /\n");
    printf("         /|\\\n");
    printf("  ___ \033[1;33m |\033[1;90m\\\033[1;33mˉˉˉ\033[1;90m/\033[1;33mˉ|\n");
    printf("    \033[1;90m _\033[1;33m |  \033[1;37m   \033[1;33m |\n");
    printf("       |ˍˍˍˍˍˍ|\033[0m\n\n");
    // LOG =============================================
    if(log_active && log_file){
        fprintf(log_file, "\n           ___  \n");
        fprintf(log_file, "___   (x)--\\  \\--(x)\n");
        fprintf(log_file, " __ _  ⊥    \\  \\  ⊥\n");
        fprintf(log_file, "        (x)--\\  \\--(x)\n");
        fprintf(log_file, "            ⊥     /°0°   ⊥ \n");
        fprintf(log_file, "           /\n");
        fprintf(log_file, "         /|\\\n");
        fprintf(log_file, "  ___  |\\ˉˉˉ/ˉ|\n");
        fprintf(log_file, "     _ |      |\n");
        fprintf(log_file, "       |______|\n\n");
    }
    // LOG =============================================
}
// Fonction affichage des colis
void afficherColis(int num){
    //printf("/ˉˉˉˉˉˉ/|\n");
    printf("   \033[1;33m |ˉˉˉˉ|\n");
    printf("    | \033[1;37mZ%d\033[1;33m |\n", num);
    printf("    |ˍˍˍˍ|\033[0m\n");
}
void afficherColisCote(structure_drone* drone, int nb_colis, int log_active, FILE *log_file) {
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
    // LOG =============================================
    if(log_active && log_file){
        fprintf(log_file,"   ");
        for (int i = 0; i < nb_colis; i++) {
            fprintf(log_file,"|ˉˉˉˉˉˉ| ");
        }
        fprintf(log_file,"\n");

        fprintf(log_file,"   ");
        for (int i = 0; i < nb_colis; i++) {
            fprintf(log_file,"|  Z%d  | ", *drone->charge[i]);
        }
        fprintf(log_file,"\n");

        fprintf(log_file,"   ");
        for (int i = 0; i < nb_colis; i++) {
            fprintf(log_file,"|______| ");
        }
        fprintf(log_file,"\n");
    }
    // LOG =============================================
}

void* affichageLivraison(void* argument) {
    donnees_thread_drone* donnees = (donnees_thread_drone*)argument;    
    structure_drone* drone = donnees->drone;
    int (*trajet_zone)[6] = donnees->trajet_zone;
    FILE *log_file = donnees->log_file;
    int log_active = donnees->log_active;

    while (drone->charge_actuelle > 0) {
        int zone = drone->destination.zone_destination;
        int deja_affiche = 0;

        while (pthread_mutex_trylock(&mutex_zones[zone]) != 0) {
            if (!deja_affiche) {
                // LOG =============================================
                if(log_active && log_file){
                    fprintf(log_file, "D%d (%s) : Attend son tour Z%d [", drone->numero, drone->ordonancement, zone);
                }
                // LOG =============================================
                printf("D%d (%s) : Attend son tour Z%d [", drone->numero, drone->ordonancement, zone);
                for (int i = 0; i < drone->charge_actuelle; i++) {
                    // LOG =============================================
                    if(log_active && log_file){
                        fprintf(log_file, "%d", *drone->charge[i]);
                    }
                    // LOG =============================================
                    printf("%d", *drone->charge[i]);
                    if (i != drone->charge_actuelle - 1){
                        // LOG =============================================
                        if(log_active && log_file){
                            fprintf(log_file, "|");
                        }
                        // LOG =============================================
                        printf("|");
                    }
                }
                // LOG =============================================
                if(log_active && log_file){
                    fprintf(log_file, "]\n");
                }
                // LOG =============================================
                printf("]\n");
                deja_affiche = 1;
            }
            usleep(50000);
        }

        // Drone a accès à la zone
        // LOG =============================================
        if(log_active && log_file){
            fprintf(log_file, "D%d (%s) : Atterrissage Z%d [", drone->numero, drone->ordonancement, zone);
        }
        // LOG =============================================
        printf("D%d (%s) : Atterrissage Z%d [", drone->numero, drone->ordonancement, zone);
        for (int i = 0; i < drone->charge_actuelle; i++) {
            // LOG :
            if(log_active && log_file){
                fprintf(log_file, "Z%d", *drone->charge[i]);
            }
            printf("Z%d", *drone->charge[i]);
            if (i != drone->charge_actuelle - 1) printf("|");
        }
        // LOG =============================================
        if(log_active && log_file){
            fprintf(log_file, "]\n");
        }
        // LOG =============================================
        printf("]\n");
        sleep(2);

        // Livraison du colis
        // LOG =============================================
        if(log_active && log_file){
            fprintf(log_file, "D%d (%s) : Colis livré en Z%d\n", drone->numero, drone->ordonancement, zone);
        }
        // LOG =============================================
        printf("D%d (%s) : Colis livré en Z%d\n", drone->numero, drone->ordonancement, zone);
        miseAJourCharge(drone, log_active, log_file);

        pthread_mutex_unlock(&mutex_zones[zone]);

        // Prochaine livraison si encore des colis
        if (drone->charge_actuelle > 0) {
            calculerCouts(trajet_zone, drone);
            if (strcmp(drone->ordonancement, "FCFS") == 0) {
                drone->destination.zone_destination = selectionDestinationFCFS(drone);
            } else if (strcmp(drone->ordonancement, "SJF") == 0) {
                drone->destination.zone_destination = selectionDestinationSJF(drone);
            }
            // LOG =============================================
            if(log_active && log_file){
                fprintf(log_file, "D%d (%s) : Livraison vers Z%d [", drone->numero, drone->ordonancement, drone->destination.zone_destination);
            }
            // LOG =============================================
            printf("D%d (%s) : Livraison vers Z%d [", drone->numero, drone->ordonancement, drone->destination.zone_destination);
            for (int i = 0; i < drone->charge_actuelle; i++) {
                // LOG :
                if(log_active && log_file){
                    fprintf(log_file, "Z%d", *drone->charge[i]);
                }
                printf("Z%d", *drone->charge[i]);
                if (i != drone->charge_actuelle - 1) printf("|");
            }
            // LOG =============================================
            if(log_active && log_file){
                fprintf(log_file, "]\n");
            }
            // LOG =============================================
            printf("]\n");
        } else if (drone->charge_actuelle == 0){
            // LOG =============================================
            if(log_active && log_file){
                fprintf(log_file, "D%d (%s) : Retour à l'entrepôt []\n", drone->numero, drone->ordonancement);
            }
            // LOG =============================================
            printf("D%d (%s) : Retour à l'entrepôt []\n", drone->numero, drone->ordonancement);
        }
        sleep(1);
    }

    // LOG =============================================
    if(log_active && log_file){
        fprintf(log_file, "D%d (%s) : tous les colis ont été livrés.\n", drone->numero, drone->ordonancement);
    }
    // LOG =============================================
    printf("D%d (%s) : tous les colis ont été livrés.\n", drone->numero, drone->ordonancement);
    return NULL;
}

void afficherLivraisons(int nbr_drones, structure_drone* drone_tab, int trajet_zones[6][6], int log_active, FILE *log_file) {
    pthread_t threads[nbr_drones];
    donnees_thread_drone donnees[nbr_drones];

    // Calcule  première destination et affiche
    for (int i = 0; i < nbr_drones; i++) {
        structure_drone* d = &drone_tab[i];
        calculerCouts(trajet_zones, d);

        if (strcmp(d->ordonancement, "FCFS") == 0) {
            d->destination.zone_destination = selectionDestinationFCFS(d);
        } else if (strcmp(d->ordonancement, "SJF") == 0) {
            d->destination.zone_destination = selectionDestinationSJF(d);
        }

        int z = d->destination.zone_destination;
        // LOG =============================================
        if(log_active && log_file){
            fprintf(log_file, "D%d (%s) : Livraison vers Z%d [", d->numero, d->ordonancement, z);
        }
        // LOG =============================================
        printf("D%d (%s) : Livraison vers Z%d [", d->numero, d->ordonancement, z);
        for (int j = 0; j < d->charge_actuelle; j++) {
            // LOG :
            if(log_active && log_file){
                fprintf(log_file, "Z%d", *d->charge[j]);
            }
            printf("Z%d", *d->charge[j]);
            if (j != d->charge_actuelle - 1) printf("|");
        }
        // LOG =============================================
        if(log_active && log_file){
            fprintf(log_file, "]\n");
        }
        // LOG =============================================
        printf("]\n");
    }

    // Lance threads 
    for (int i = 0; i < nbr_drones; i++) {
        donnees[i].drone = &drone_tab[i];
        donnees[i].trajet_zone = trajet_zones;
        donnees[i].log_file = log_file;
        donnees[i].log_active = log_active;
        pthread_create(&threads[i], NULL, affichageLivraison, &donnees[i]);
    }

    for (int i = 0; i < nbr_drones; i++) {
        pthread_join(threads[i], NULL);
    }
}