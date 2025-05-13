# Gestionnaire d'un système de drones autonomes
---




## Description

Ce projet est une implémentation d'un système de gestion de drones autonomes en C utilisant les threads et les sémaphores.

## Compilation et exécution
### **1. Compilation**
Utilisez `make` pour compiler le projet :
```
make
```

### **2. Exécution**
Pour exécuter le programme, utilisez `./drone [liste des options]`
Pour afficher la liste des options :
```
./drone -h
ou
./drone --help
```

**Liste des options :**
- Afficher l'aide
- Modifier le quantum utilisé par le Round Robin
- Déterminer la politique d'ordonnancement des drones et ainsi leur nombre
- Définir le nombre maximal de colis que peut transporter un drone
- Spécifier l'odre des colis dans l'entrepot
- Faire un copie des logs du programme dans le fichier `log.txt` qui est réecrit à chaque nouvel appel avec l'option et qui est effacé par un `make clean`.

**Valeurs par défaut et maximum :**
|                     | DEFAUT      | MAXIMUM  |
|---------------------|-------------|----------|
| **Drone**           | 3           | 10       | 
| **Ordonnancement**  | fsf         | /        | 
| **Colis**           | 9 (012345)  | 50       | 
| **Capacité**        | 3           | 10       | 
| **Quantum**         | 1           | 10       |


## **Principe du système**
Une fois le programme lancé, il va afficher l'ordonnancement de chaque drone, la liste des colis et la charge maximal par drone.  
Ensuite il indiquera la destination de chacun des drones avant des les afficher avec les colis qui leur sont attribués.  

Ensuite c'est la partie livraison où l'on voit l'avancement de la livraison des drones jusqu'à que tous les colis soient livrés.

Si l'option `-l` ou `--log` est présente lors de l'exécution, alors un message s'affichera pour indiquer que les logs ont bien été écrit.

## **Description du code**
### **1. Les fichiers**

### **2. Fichier `main.c`**

### **2. Fichier `affichage.c`**

### **2. Fichier `fonction.c`**

## **Auteurs**
Ce projet a été réalisé par :
>- **CAZENAVE Victor**
>- **CASTERAN Nolan**
  
---