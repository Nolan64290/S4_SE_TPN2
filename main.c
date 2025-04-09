#include <stdio.h>
#include <string.h>


typedef struct {
    int num;
} colis;

typedef struct {
    char* nom;
    int nbr_colis_max;
    colis* colis;
} drone;
/*


<-|=|->
<-|-|->

<-|=|->
 _| |_



     __  
(x)--\ \--(x)
 '    \ \  '
  (x)--\O\--(x)
   '         ' 


     __
(x)--\ \--(x)
 '    \ \  '
  (x)--\ \--(x)
   '    °0     ' 

*/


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

int main(int argc, char *argv[]){

    printf("     ___  \n");
    printf("(x)--\\  \\--(x)\n");
    printf(" ⊥    \\D1\\  ⊥\n");
    printf("  (x)--\\  \\--(x)\n");
    printf("   ⊥    °0°   ⊥ \n\n");


    for(int i=0; i<argc; i++){
        if(strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0){
            afficherAide();
        } else if(strcmp(argv[i], "-rr") == 0 || strcmp(argv[i], "--RoundRobin") == 0){
            return 1;
        } else if(strcmp(argv[i], "-d") == 0 || strcmp(argv[i], "--drones") == 0){
            return 1;
        } else if(strcmp(argv[i], "-c") == 0 || strcmp(argv[i], "--capacity") == 0){
            return 1;
        } else if(strcmp(argv[i], "-p") == 0 || strcmp(argv[i], "--package") == 0){
            return 1;
        } else if(strcmp(argv[i], "-l") == 0 || strcmp(argv[i], "--log") == 0){
            return 1;
        }
    }

    return 0;
}